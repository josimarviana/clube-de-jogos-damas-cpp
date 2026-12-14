// Testes do cap. 17: damas 0.5, do começo ao fim.
#include "confere.h"
#include "posicao.h"
int main() {
    // normal: a partida acaba quando um lado perde todas as peças
    Partida p = posicao(BRANCAS, {{22, PEAO_BRANCO}, {18, PEAO_PRETO}});
    confere(situacao(p) == EM_ANDAMENTO, "normal: a partida está em andamento");
    confere(jogar(p, lance("22x15")), "normal: as brancas tomam a última peça preta");
    confere(situacao(p) == VITORIA_BRANCAS, "normal: sem peças, as pretas perdem");
    // limite: quem joga não tem lance (peão preto em 28 bloqueado pela dama em 32)
    Partida q = posicao(PRETAS, {{28, PEAO_PRETO}, {32, DAMA_BRANCA}});
    confere(lances_legais(q).empty(), "limite: o peão de 28 não tem lance");
    confere(situacao(q) == VITORIA_BRANCAS, "limite: sem lance também é derrota");
    // inválido: entradas ruins no meio da partida não mudam nada
    Partida r = nova_partida();
    Lance x;
    confere(!de_texto("abc", x), "inválido: abc não é lance");
    confere(!jogar(r, lance("22-15")), "inválido: 22-15 é recusado");
    confere(vez(r) == BRANCAS && r.historico.empty(), "inválido: a vez e o histórico continuam iguais");
    return resumo();
}
