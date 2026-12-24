// Testes do cap. 16: mover, captura simples, promoção e a vez.
#include "confere.h"
#include "posicao.h"

// Quantas casas ficaram diferentes?
int mudancas(const Partida& antes, const Partida& depois) {
    int n = 0;
    for (int casa = 1; casa <= CASAS; casa++) {
        if (na_casa(antes, casa) != na_casa(depois, casa)) n++;
    }
    return n;
}

// O lance é recusado, e nem o tabuleiro nem a vez mudam?
bool recusa(Partida p, int origem, int destino) {
    Partida antes = p;
    Lance x;
    x.origem = origem;
    x.destino = destino;
    return !jogar(p, x) && p.tabuleiro == antes.tabuleiro && vez(p) == vez(antes);
}

int main() {
    // lance simples
    Partida p = nova_partida();
    confere(jogar(p, lance("22-18")), "normal: jogar 22-18");
    confere(na_casa(p, 22) == VAZIA && na_casa(p, 18) == PEAO_BRANCO, "normal: o peão saiu de 22 e está em 18");
    confere(mudancas(nova_partida(), p) == 2, "normal: só as casas 22 e 18 mudaram");
    confere(vez(p) == PRETAS, "normal: depois do lance, as pretas jogam");
    confere(jogar(p, lance("12-16")) && na_casa(p, 16) == PEAO_PRETO && vez(p) == BRANCAS,
            "normal: 12-16, e a vez volta às brancas");

    // captura simples
    Partida q = posicao(BRANCAS, {{22, PEAO_BRANCO}, {18, PEAO_PRETO}, {1, PEAO_PRETO}});
    confere(jogar(q, lance("22x15")), "normal: 22x15 toma a peça de 18");
    confere(na_casa(q, 18) == VAZIA && na_casa(q, 15) == PEAO_BRANCO, "normal: a peça de 18 saiu e o peão pousou em 15");
    confere(na_casa(q, 22) == VAZIA && vez(q) == PRETAS, "normal: a casa 22 ficou vazia, e as pretas jogam");
    Partida pretas = posicao(PRETAS, {{11, PEAO_PRETO}, {15, PEAO_BRANCO}, {32, PEAO_BRANCO}});
    confere(jogar(pretas, lance("11x18")) && na_casa(pretas, 15) == VAZIA && na_casa(pretas, 18) == PEAO_PRETO,
            "normal: as pretas também tomam, 11x18");
    Partida tras = posicao(BRANCAS, {{15, PEAO_BRANCO}, {18, PEAO_PRETO}, {1, PEAO_PRETO}});
    confere(jogar(tras, lance("15x22")) && na_casa(tras, 18) == VAZIA && na_casa(tras, 22) == PEAO_BRANCO,
            "normal: o peão toma também para trás, 15x22");
    Partida dama = posicao(BRANCAS, {{22, DAMA_BRANCA}, {18, DAMA_PRETA}, {1, PEAO_PRETO}});
    confere(jogar(dama, lance("22x15")) && na_casa(dama, 18) == VAZIA && na_casa(dama, 15) == DAMA_BRANCA,
            "normal: a dama toma uma dama e continua dama");

    // promoção
    Partida r = posicao(BRANCAS, {{5, PEAO_BRANCO}, {12, PEAO_PRETO}});
    confere(jogar(r, lance("5-1")), "limite: 5-1 chega à última linha");
    confere(na_casa(r, 1) == DAMA_BRANCA, "limite: o peão que chega em 1 vira dama");
    Partida embaixo = posicao(PRETAS, {{28, PEAO_PRETO}, {21, PEAO_BRANCO}});
    confere(jogar(embaixo, lance("28-32")) && na_casa(embaixo, 32) == DAMA_PRETA, "limite: o peão preto vira dama em 32");
    Partida salto = posicao(BRANCAS, {{10, PEAO_BRANCO}, {6, PEAO_PRETO}, {28, PEAO_PRETO}});
    confere(jogar(salto, lance("10x1")) && na_casa(salto, 1) == DAMA_BRANCA && na_casa(salto, 6) == VAZIA,
            "limite: 10x1 toma e promove no mesmo lance");
    Partida quase = posicao(BRANCAS, {{9, PEAO_BRANCO}, {12, PEAO_PRETO}});
    confere(jogar(quase, lance("9-5")) && na_casa(quase, 5) == PEAO_BRANCO, "limite: a uma linha do fim, ainda é peão");
    Partida casa_dele = posicao(PRETAS, {{9, PEAO_PRETO}, {6, PEAO_BRANCO}, {32, PEAO_BRANCO}});
    confere(jogar(casa_dele, lance("9x2")) && na_casa(casa_dele, 2) == PEAO_PRETO,
            "limite: o peão preto que volta à linha dele continua peão");

    // recusas: nada muda
    Partida s = posicao(BRANCAS, {{22, PEAO_BRANCO}, {1, PEAO_PRETO}});
    Partida antes = s;
    confere(!jogar(s, lance("22x15")), "inválido: 22x15 sem peça em 18 é recusado");
    confere(s.tabuleiro == antes.tabuleiro && vez(s) == BRANCAS, "inválido: nada mudou");
    Partida propria = posicao(BRANCAS, {{22, PEAO_BRANCO}, {18, PEAO_BRANCO}, {1, PEAO_PRETO}});
    confere(recusa(propria, 22, 15), "inválido: não se toma a própria peça");
    Partida cheia = posicao(BRANCAS, {{22, PEAO_BRANCO}, {18, PEAO_PRETO}, {15, PEAO_PRETO}});
    confere(recusa(cheia, 22, 15), "inválido: a casa depois da peça está ocupada");
    Partida alheia = posicao(PRETAS, {{22, PEAO_BRANCO}, {18, PEAO_PRETO}, {1, PEAO_PRETO}});
    confere(recusa(alheia, 22, 15), "inválido: as brancas não tomam na vez das pretas");
    Partida sem_peca = posicao(BRANCAS, {{18, PEAO_PRETO}, {32, PEAO_BRANCO}});
    Partida das_brancas = posicao(PRETAS, {{22, PEAO_BRANCO}, {18, PEAO_BRANCO}, {1, PEAO_PRETO}});
    confere(recusa(sem_peca, 22, 15) && recusa(das_brancas, 22, 15), "inválido: a origem da captura está vazia ou é do adversário");
    confere(recusa(nova_partida(), 11, 15) && recusa(nova_partida(), 26, 22) && recusa(nova_partida(), 22, 15),
            "inválido: adversário, casa ocupada e dois passos na abertura");
    confere(recusa(nova_partida(), 0, 1) && recusa(nova_partida(), 22, 33) && recusa(nova_partida(), 40, 36),
            "inválido: casas que não existem");
    Partida depois = nova_partida();
    jogar(depois, lance("22-15"));
    confere(jogar(depois, lance("22-18")), "normal: depois de uma recusa, as brancas ainda jogam");
    return resumo();
}
