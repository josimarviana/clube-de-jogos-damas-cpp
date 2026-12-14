// Testes do cap. 21: comandos jogar, desfazer e salvar (o desfazer).
#include "confere.h"
#include "posicao.h"
int main() {
    Partida p = nova_partida();
    jogar(p, lance("22-18"));
    Partida depois_do_primeiro = p;
    jogar(p, lance("11-15"));
    confere(desfazer(p), "normal: desfazer o último lance");
    confere(p.tabuleiro == depois_do_primeiro.tabuleiro && vez(p) == PRETAS, "normal: voltou para depois de 22-18");
    confere(p.historico.size() == 1, "normal: o histórico encolheu");
    Partida nova = nova_partida();
    confere(!desfazer(nova), "limite: sem lances, não há o que desfazer");
    confere(desfazer(p) && !desfazer(p), "inválido: desfazer mais vezes que os lances para no começo");
    return resumo();
}
