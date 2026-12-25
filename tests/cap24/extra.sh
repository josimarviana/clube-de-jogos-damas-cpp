# extra.sh: testa os SEUS testes, os de student-engine/programas/cap24-testes.cpp. Quem chama é o confere.sh.
# 1. Compila os seus testes com o seu motor: eles têm de passar.
# 2. Compila de novo com oito motores errados (defeitos.cpp): os seus testes têm de reprovar cada um.
MEUS="${MEUS:-$RAIZ/student-engine/programas/cap24-testes.cpp}"
OPC="-std=c++20 -I $RAIZ/contracts -I $TESTS"
obra="$(mktemp -d)"
nomes=("" "a regra ainda não existe" "entre duas capturas, só a última vale" "só a peça que captura fica presa à regra"
  "sem captura, ninguém joga" "só as brancas são obrigadas" "a captura para trás não obriga"
  "a captura do adversário também obriga você" "a lista recusa, e a jogar aceita")
if "$CXX" $OPC -Wall -c "$MEUS" -o "$obra/meus.o" && "$CXX" $OPC "$obra/meus.o" "$MOTOR"/*.cpp -o "$obra/certo" &&
   "$CXX" $OPC -c "$DIR/defeitos.cpp" -o "$obra/defeitos.o" &&
   "$CXX" $OPC -Dlances_legais=lances_legais_do_aluno -Deh_legal=eh_legal_do_aluno -Djogar=jogar_do_aluno \
     "$MOTOR"/*.cpp "$obra/meus.o" "$obra/defeitos.o" -o "$obra/errado"; then
  if saida="$( (timeout 20 "$obra/certo"; exit $?) 2>&1)"; then passou=1; else passou=0; fi
  pegos=0; linhas=""
  for d in 1 2 3 4 5 6 7 8; do
    if [ $passou -eq 1 ] && ! (DEFEITO=$d timeout 20 "$obra/errado"; exit $?) >/dev/null 2>&1; then
      pegos=$((pegos+1)); linhas="$linhas"$'\n'"ok     seus testes pegaram: ${nomes[$d]}"
    elif [ $passou -eq 1 ]; then linhas="$linhas"$'\n'"FALHOU seus testes não perceberam: ${nomes[$d]}"
    else linhas="$linhas"$'\n'"FALHOU sem resposta, porque o seu motor não passa nos seus testes: ${nomes[$d]}"; fi
  done
  if [ $passou -eq 0 ]; then echo "FALHOU seus testes reprovam o seu motor:"; echo "$saida" | tail -3 | sed 's/^/       /'; falhas=$((falhas+1))
  elif [ $pegos -eq 0 ]; then echo "FALHOU seus testes ainda não conferem nada da regra"; falhas=$((falhas+1))
  else echo "ok     o seu motor passa nos seus testes"; acertos=$((acertos+1)); fi
  echo "${linhas:1}"
  acertos=$((acertos+pegos)); falhas=$((falhas+8-pegos))
else falhas=$((falhas+1)); echo "FALHOU cap24-testes.cpp não compilou"; fi
rm -f "$obra/certo" "$obra/errado" "$obra/meus.o" "$obra/defeitos.o"
rmdir "$obra"
