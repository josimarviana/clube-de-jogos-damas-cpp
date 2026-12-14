// Testes do cap. 20: gerar os lances e o computador que sorteia.
#include "confere.h"
#include "posicao.h"
int main() {
    Partida p = nova_partida();
    std::vector<std::string> esperado = {"21-17", "22-17", "22-18", "23-18", "23-19", "24-19", "24-20"};
    confere(legais_em_texto(p) == esperado, "normal: 7 lances na abertura");
    Partida vazio = posicao(BRANCAS, {{1, PEAO_PRETO}});
    confere(lances_legais(vazio).empty(), "limite: sem peças brancas, nenhum lance");
    semear(2026);
    Lance a = lance_do_computador(p, 0);
    semear(2026);
    Lance b = lance_do_computador(p, 0);
    confere(eh_legal(p, a), "inválido nunca: o sorteio só devolve lance legal");
    confere(para_texto(a) == para_texto(b), "limite: mesma semente, mesmo lance");
    Partida q = p;
    lance_do_computador(q, 0);
    confere(q.tabuleiro == p.tabuleiro && q.historico.empty(), "o computador não mexe na partida");
    return resumo();
}
