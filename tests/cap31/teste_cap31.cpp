// Testes do cap. 31: o computador que escolhe (nível 1).
#include "confere.h"
#include "posicao.h"
int main() {
    Partida p = posicao(BRANCAS, {{5, PEAO_BRANCO}, {22, PEAO_BRANCO}, {12, PEAO_PRETO}});
    confere(para_texto(lance_do_computador(p, 1)) == "5-1", "normal: o nível 1 prefere promover");
    Partida q = posicao(BRANCAS, {{22, PEAO_BRANCO}, {18, PEAO_PRETO}});
    confere(para_texto(lance_do_computador(q, 1)) == "22x15", "normal: a captura que ganha a partida");
    Partida a = nova_partida();
    semear(42);
    Lance x = lance_do_computador(a, 1);
    semear(42);
    Lance y = lance_do_computador(a, 1);
    confere(para_texto(x) == para_texto(y) && eh_legal(a, x), "limite: no empate entre lances, a semente decide");
    Partida fim = posicao(PRETAS, {{22, PEAO_BRANCO}});
    confere(lance_do_computador(fim, 1).origem == 0, "inválido: partida terminada devolve um lance vazio");
    return resumo();
}
