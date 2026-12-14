#!/usr/bin/env bash
# Confere vários capítulos de uma vez.
# Uso: bash tests/confere-tudo.sh [NN NN ... | todos]
#   Sem números, confere os capítulos listados em capitulos-feitos.txt (um por linha).
#   Com RELATORIO=1, falha só se algo não compilar ou travar (é o que a CI faz com todos os capítulos).
#   Os programas dos caps. 3 a 14 vêm de PROGRAMAS (padrão: student-engine/programas/capNN-*.cpp).
#   O motor dos caps. 15 a 32 vem de MOTOR (padrão: student-engine).
set -u
TESTS="$(cd "$(dirname "$0")" && pwd)"; RAIZ="$(dirname "$TESTS")"
PROGRAMAS="${PROGRAMAS:-$RAIZ/student-engine/programas}"
CXX="${CXX:-g++}"
if [ "${1:-}" == "todos" ]; then caps="$(ls -d "$TESTS"/cap[0-9]* | grep -Eo '[0-9]+$')"
elif [ $# -gt 0 ]; then caps="$*"
else caps="$(grep -Eo '^[0-9]+' "$RAIZ/capitulos-feitos.txt" 2>/dev/null)"; fi
[ -n "$caps" ] || { echo "Nenhum capítulo marcado como feito em capitulos-feitos.txt."; exit 0; }
ruins=0; quebrados=0
for n in $caps; do
  NN=$(printf '%02d' "$((10#$n))")
  [ -d "$TESTS/cap$NN" ] || { echo "cap. $NN: não há testes"; continue; }
  prog=""
  if ls "$TESTS/cap$NN"/*.entrada >/dev/null 2>&1; then
    src=$(ls "$PROGRAMAS"/cap$NN-*.cpp 2>/dev/null | head -1)
    if [ -z "$src" ]; then echo "cap. $NN: não achei o programa em $PROGRAMAS"; ruins=$((ruins+1)); continue; fi
    prog="$(mktemp)"
    "$CXX" -std=c++20 -Wall -Wextra -pedantic "$src" -o "$prog" || { echo "cap. $NN: o programa não compilou"; ruins=$((ruins+1)); quebrados=$((quebrados+1)); continue; }
  fi
  saida="$(bash "$TESTS/confere.sh" "$NN" $prog 2>&1)" || ruins=$((ruins+1))
  echo "$saida"
  grep -qE 'não compilou|parou no meio' <<< "$saida" && quebrados=$((quebrados+1))
  [ -n "$prog" ] && rm -f "$prog"
  echo
done
[ $ruins -eq 0 ] && echo "Tudo certo." || echo "$ruins capítulo(s) com falha."
[ $quebrados -eq 0 ] || echo "$quebrados capítulo(s) não compilaram ou travaram."
if [ "${RELATORIO:-0}" == "1" ]; then [ $quebrados -eq 0 ]; else [ $ruins -eq 0 ]; fi
