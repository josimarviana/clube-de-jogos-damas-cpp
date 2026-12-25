// cap24-testes.cpp: os SEUS testes da captura obrigatória. Escreva-os ANTES de mudar a lances_legais.
// Para rodar, na raiz do repositório:
//   make testes24
// Para saber se eles são bons (o confere.sh dá a eles oito motores errados):
//   bash tests/confere.sh 24
//
// De tests/posicao.h você pode usar:
//   posicao(BRANCAS, {{18, PEAO_BRANCO}, {15, PEAO_PRETO}})   uma partida com essas peças e essa vez
//   lance("18x11")                                            o texto vira a ficha
//   legais_em_texto(p)                                        a lista dos lances, em texto e em ordem
//   na_casa(p, 18)                                            a peça da casa
// Não use posições com segunda captura: a cadeia só entra no cap. 30, e o seu teste teria de mudar.
#include "motor.h"
#include "posicao.h"
#include <cassert>
#include <iostream>
using namespace std;

// Uma função por pergunta, com um nome que diz o que devia acontecer. Por exemplo:
//
// void captura_obriga() {
//     Partida p = posicao(BRANCAS, { ... });
//     assert( ... );
// }

int main() {
    // cap. 24: chame aqui os seus testes, um por linha
    cout << "os seus testes passaram\n";
    return 0;
}
