// Testes do cap. 22: o contrato motor.h inteiro.
#include "confere.h"
#include "posicao.h"
int main() {
    Partida p = nova_partida();
    Partida copia = p;
    jogar(copia, lance("22-18"));
    confere(na_casa(p, 22) == PEAO_BRANCO, "normal: jogar na cópia não muda o original");
    confere(peca_em(p, -1, 0) == FORA && peca_em(p, 0, 8) == FORA, "limite: fora do tabuleiro é FORA");
    Partida fim = posicao(PRETAS, {{22, PEAO_BRANCO}});
    confere(situacao(fim) == VITORIA_BRANCAS, "limite: as pretas jogam e não têm peças, as brancas venceram");
    confere(!jogar(fim, lance("22-18")) && fim.historico.empty(), "inválido: partida terminada não aceita lance");
    confere(combinar_empate(p) && situacao(p) == EMPATE, "normal: empate combinado");
    confere(!combinar_empate(p), "inválido: não se combina empate duas vezes");
    return resumo();
}
