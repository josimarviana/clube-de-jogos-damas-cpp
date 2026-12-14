// Testes do cap. 16: mover, captura simples e promoção.
#include "confere.h"
#include "posicao.h"
int main() {
    // normal: lance simples muda o tabuleiro e a vez
    Partida p = nova_partida();
    confere(jogar(p, lance("22-18")), "normal: jogar 22-18");
    confere(na_casa(p, 22) == VAZIA && na_casa(p, 18) == PEAO_BRANCO, "normal: o peão saiu de 22 e está em 18");
    confere(vez(p) == PRETAS, "normal: depois do lance, as pretas jogam");
    // normal: captura simples
    Partida q = posicao(BRANCAS, {{22, PEAO_BRANCO}, {18, PEAO_PRETO}, {1, PEAO_PRETO}});
    confere(jogar(q, lance("22x15")), "normal: 22x15 toma a peça de 18");
    confere(na_casa(q, 18) == VAZIA && na_casa(q, 15) == PEAO_BRANCO, "normal: a peça de 18 saiu e o peão pousou em 15");
    // limite: promoção na última linha
    Partida r = posicao(BRANCAS, {{5, PEAO_BRANCO}, {12, PEAO_PRETO}});
    confere(jogar(r, lance("5-1")), "limite: 5-1 chega à última linha");
    confere(na_casa(r, 1) == DAMA_BRANCA, "limite: o peão que chega em 1 vira dama");
    // inválido: captura sem peça no meio
    Partida s = posicao(BRANCAS, {{22, PEAO_BRANCO}, {1, PEAO_PRETO}});
    Partida antes = s;
    confere(!jogar(s, lance("22x15")), "inválido: 22x15 sem peça em 18 é recusado");
    confere(s.tabuleiro == antes.tabuleiro && vez(s) == BRANCAS, "inválido: nada mudou");
    return resumo();
}
