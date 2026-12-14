// Testes do cap. 32: partidas inteiras sorteadas, conferindo as regras a cada lance.
#include "confere.h"
#include "posicao.h"
int pecas(const Partida& p) {
    return contar(p, PEAO_BRANCO) + contar(p, PEAO_PRETO) + contar(p, DAMA_BRANCA) + contar(p, DAMA_PRETA);
}
int main() {
    int terminadas = 0;
    bool sempre_legal = true, nunca_cresce = true, volta_ao_comeco = true;
    for (unsigned semente = 1; semente <= 50; semente++) {
        semear(semente);
        Partida p = nova_partida();
        int lances = 0;
        while (situacao(p) == EM_ANDAMENTO && lances < 300) {
            Lance x = lance_do_computador(p, semente % 2);
            int antes = pecas(p);
            if (!eh_legal(p, x) || !jogar(p, x)) { sempre_legal = false; break; }
            if (pecas(p) > antes || pecas(p) != antes - (int)x.capturadas.size()) nunca_cresce = false;
            lances++;
        }
        if (situacao(p) != EM_ANDAMENTO) terminadas++;
        while (desfazer(p)) {}
        if (p.tabuleiro != nova_partida().tabuleiro || vez(p) != BRANCAS) volta_ao_comeco = false;
    }
    confere(sempre_legal, "normal: o computador só joga lances legais");
    confere(nunca_cresce, "normal: cada lance tira exatamente as peças capturadas");
    confere(volta_ao_comeco, "limite: desfazer tudo volta à posição inicial");
    confere(terminadas > 0, "normal: as partidas terminam");
    return resumo();
}
