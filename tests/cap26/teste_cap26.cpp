// Testes do cap. 26: salvar e carregar uma partida. Rode da pasta tests/.
#include "confere.h"
#include "posicao.h"
int main() {
    Partida p = nova_partida();
    jogar(p, lance("22-18"));
    jogar(p, lance("11-15"));
    jogar(p, lance("18x11"));
    confere(salvar_partida(p, "cap26/salva.txt"), "normal: salvar");
    Partida q;
    confere(carregar_posicao("cap26/salva.txt", q), "normal: carregar o que foi salvo");
    confere(q.tabuleiro == p.tabuleiro && vez(q) == vez(p) && q.historico.size() == 3, "normal: mesma posição, mesma vez, mesmos lances");
    confere(desfazer(q) && desfazer(q) && desfazer(q) && q.tabuleiro == nova_partida().tabuleiro, "normal: o histórico volta junto");
    Partida vazia = nova_partida();
    Partida r;
    confere(salvar_partida(vazia, "cap26/vazia.txt") && carregar_posicao("cap26/vazia.txt", r) && r.historico.empty(), "limite: partida sem lances");
    confere(!carregar_posicao("cap26/nao-existe.txt", r), "inválido: arquivo que não existe");
    return resumo();
}
