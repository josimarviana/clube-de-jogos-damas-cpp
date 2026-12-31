#!/usr/bin/env bash
# Confere o programa de um capítulo com os casos de tests/capNN/.
# Uso: tests/confere.sh NN ./programa      (capítulos com programa: 3 a 14)
#      tests/confere.sh NN                  (capítulos com teste_capNN.cpp: 15 a 32)
#   NN.entrada + NN.saida   a saída tem de ser igual, linha por linha
#   NN.entrada + NN.contem  cada linha de .contem tem de aparecer na saída
#   NN.nao-compila.cpp      um programa que o compilador tem de recusar (o erro é de propósito)
#   extra.sh                uma conferência a mais (no cap. 24, a dos seus testes)
#   teste_capNN.cpp         compilado com todos os .cpp da pasta MOTOR (padrão: student-engine) e rodado de tests/
#                           (os programas com main ficam em programas/, fora dessa conta)
set -u
CAP="$1"; PROG="${2:-}"
DIR="$(cd "$(dirname "$0")" && pwd)/cap$CAP"
[ -d "$DIR" ] || { echo "não achei $DIR"; exit 2; }
CXX="${CXX:-g++}"
acertos=0; falhas=0
for ent in "$DIR"/*.entrada; do
  [ -e "$ent" ] || continue
  [ -n "$PROG" ] || { echo "uso: $0 NN ./programa"; exit 2; }
  base="${ent%.entrada}"; nome="$(basename "$base")"
  obtido="$(timeout 5 "$PROG" < "$ent" 2>&1 | head -c 100000)"   # um laço que não para é cortado em 100 kB
  if [ -e "$base.saida" ]; then
    if [ "$obtido" == "$(cat "$base.saida")" ]; then acertos=$((acertos+1)); echo "ok     $nome"
    else falhas=$((falhas+1)); echo "FALHOU $nome"; diff <(cat "$base.saida") <(echo "$obtido") | head -20 | sed 's/^/       /'; fi
  else
    faltou=0
    while IFS= read -r linha; do
      grep -qxF -- "$linha" <<< "$obtido" || { faltou=1; echo "       faltou a linha: $linha"; }
    done < "$base.contem"
    if [ $faltou -eq 0 ]; then acertos=$((acertos+1)); echo "ok     $nome"; else falhas=$((falhas+1)); echo "FALHOU $nome"; fi
  fi
done
for src in "$DIR"/*.nao-compila.cpp; do
  [ -e "$src" ] || continue
  nome="$(basename "${src%.nao-compila.cpp}")"
  if "$CXX" -std=c++20 -fsyntax-only "$src" 2>/dev/null; then falhas=$((falhas+1)); echo "FALHOU $nome (compilou, mas devia dar erro)"
  else acertos=$((acertos+1)); echo "ok     $nome (o compilador recusou, como devia)"; fi
done
TESTS="$(cd "$(dirname "$0")" && pwd)"; RAIZ="$(dirname "$TESTS")"
MOTOR="${MOTOR:-$RAIZ/student-engine}"
for src in "$DIR"/teste_cap*.cpp; do
  [ -e "$src" ] || continue
  bin="$(mktemp)"
  if "$CXX" -std=c++20 -Wall -Wextra -pedantic -I "$RAIZ/contracts" -I "$TESTS" "$src" "$MOTOR"/*.cpp -o "$bin"; then
    saida="$(cd "$TESTS" && timeout 180 "$bin")"; codigo=$?
    echo "$saida"
    a=$(grep -c '^ok' <<< "$saida"); f=$(grep -c '^FALHOU' <<< "$saida")
    acertos=$((acertos+a)); falhas=$((falhas+f))
    [ $codigo -eq 0 ] || [ $f -gt 0 ] || { falhas=$((falhas+1)); echo "FALHOU o teste parou no meio (código $codigo)"; }
  else falhas=$((falhas+1)); echo "FALHOU $(basename "$src") não compilou"; fi
  rm -f "$bin"
done
[ -e "$DIR/extra.sh" ] && . "$DIR/extra.sh"   # cap. 24: os seus testes também são testados
echo "cap. $CAP: $acertos ok, $falhas falharam"
[ $falhas -eq 0 ]
