// cap31-testes.cpp: os seus testes do computador que escolhe (cap. 31).
// Escreva cada um ANTES da função que ele confere, e veja-o falhar primeiro.
//   make testes31
#include "avaliar.h"
#include "confere.h"
#include "posicao.h"

int main() {
    // Um peão para cada lado: ninguém está na frente.
    Partida igual = posicao(BRANCAS, {{22, PEAO_BRANCO}, {9, PEAO_PRETO}});
    confere(vantagem(igual, BRANCAS) == 0, "um peão de cada: vantagem zero");

    // Uma dama a mais.
    Partida dama = posicao(BRANCAS, {{22, PEAO_BRANCO}, {31, DAMA_BRANCA}, {9, PEAO_PRETO}});
    confere(vantagem(dama, BRANCAS) == VALE_DAMA, "uma dama a mais para as brancas");

    // Os seus: a mesma posição vista pelas pretas; um lance que entrega uma peça;
    // um lance que vence; um lance que perde a partida.

    return resumo();
}
