// Testes do cap. 19: as structs Lance e Partida.
#include "confere.h"
#include "posicao.h"
int main() {
    Partida p = nova_partida();
    confere(p.tabuleiro.size() == 8 && p.tabuleiro[0].size() == 8, "normal: tabuleiro 8 por 8");
    confere(contar(p, PEAO_BRANCO) == 12 && contar(p, PEAO_PRETO) == 12, "normal: 12 peões de cada lado");
    confere(na_casa(p, 1) == PEAO_PRETO && na_casa(p, 32) == PEAO_BRANCO, "normal: pretas em 1 a 12, brancas em 21 a 32");
    confere(na_casa(p, 13) == VAZIA && na_casa(p, 20) == VAZIA, "normal: 13 a 20 vazias");
    Lance x;
    confere(x.origem == 0 && x.paradas.empty() && x.capturadas.empty(), "limite: um Lance novo é vazio");
    int l = 0, c = 0;
    confere(!casa_para_linha_coluna(0, l, c), "inválido: a casa 0 não existe");
    confere(linha_coluna_para_casa(0, 0) == 0, "inválido: a casa (0, 0), a8, é clara");
    return resumo();
}
