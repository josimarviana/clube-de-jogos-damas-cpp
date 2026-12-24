// Testes do cap. 15: as casas, o tabuleiro, a leitura e o juiz do lance simples.
#include "confere.h"
#include "posicao.h"

// O juiz aceita esse lance simples nessa posição?
bool vale(const Partida& p, int origem, int destino) {
    Lance x;
    x.origem = origem;
    x.destino = destino;
    return eh_legal(p, x);
}

bool le(const std::string& texto) {
    Lance x;
    return de_texto(texto, x);
}

// Todas as casas, de 1 a 32: ida e volta.
bool ida_e_volta() {
    for (int casa = 1; casa <= CASAS; casa++) {
        int l = -1, c = -1;
        if (!casa_para_linha_coluna(casa, l, c)) return false;
        if (linha_coluna_para_casa(l, c) != casa) return false;
    }
    return true;
}

bool na_posicao(int casa, int linha, int coluna) {
    int l = -1, c = -1;
    return casa_para_linha_coluna(casa, l, c) && l == linha && c == coluna;
}

int main() {
    Partida p = nova_partida();
    Lance x;

    // casas
    confere(na_posicao(22, 5, 2), "normal: a casa 22 está na linha 5, coluna 2");
    confere(na_posicao(1, 0, 1) && na_posicao(4, 0, 7) && na_posicao(29, 7, 0) && na_posicao(32, 7, 6),
            "limite: as casas 1, 4, 29 e 32, nos cantos");
    confere(ida_e_volta(), "normal: da casa para a linha e a coluna, e de volta, nas 32 casas");
    int l = 0, c = 0;
    confere(!casa_para_linha_coluna(0, l, c) && !casa_para_linha_coluna(33, l, c), "inválido: não existem as casas 0 e 33");
    confere(linha_coluna_para_casa(0, 0) == 0 && linha_coluna_para_casa(8, 1) == 0 && linha_coluna_para_casa(2, -1) == 0,
            "inválido: casa clara ou fora do tabuleiro não tem número");

    // tabuleiro
    confere(contar(p, PEAO_PRETO) == 12 && contar(p, PEAO_BRANCO) == 12, "normal: 12 peças de cada lado");
    confere(na_casa(p, 12) == PEAO_PRETO && na_casa(p, 13) == VAZIA && na_casa(p, 20) == VAZIA && na_casa(p, 21) == PEAO_BRANCO,
            "limite: pretas até a casa 12, brancas a partir da 21");
    confere(peca_em(p, -1, 0) == FORA && peca_em(p, 8, 1) == FORA && peca_em(p, 0, 8) == FORA && peca_em(p, 7, -1) == FORA,
            "inválido: um passo fora do tabuleiro");

    // ler
    confere(de_texto("22-18", x) && x.origem == 22 && x.destino == 18, "normal: ler 22-18");
    confere(de_texto("27x18x9", x) && x.origem == 27 && x.destino == 9 && x.paradas.size() == 1 && x.paradas[0] == 18,
            "normal: ler 27x18x9, com a parada na 18");
    confere(de_texto("5-1", x) && x.origem == 5 && x.destino == 1, "limite: ler 5-1, casas de um algarismo");
    confere(!le("") && !le("22") && !le("22-") && !le("abc") && !le("22--18"), "inválido: textos que não são lances");
    confere(!le("40-36") && !le("0-5") && !le("22-18x9") && !le("22-18-14"), "inválido: casa que não existe, mistura e cadeia com traço");

    // julgar: lances que valem
    confere(eh_legal(p, lance("22-18")), "normal: 22-18 é legal na abertura");
    confere(eh_legal(p, lance("21-17")), "limite: 21-17, peão da coluna a, é legal");
    Partida pretas = nova_partida();
    pretas.vez = PRETAS;
    confere(vale(pretas, 11, 15) && vale(pretas, 12, 16), "normal: 11-15 e 12-16 valem quando as pretas jogam");
    Partida damas = posicao(BRANCAS, {{18, DAMA_BRANCA}, {1, PEAO_PRETO}});
    confere(vale(damas, 18, 14) && vale(damas, 18, 23), "normal: a dama anda para a frente e para trás");
    Partida ponta = posicao(BRANCAS, {{5, PEAO_BRANCO}, {32, DAMA_BRANCA}, {12, PEAO_PRETO}});
    confere(vale(ponta, 5, 1) && vale(ponta, 32, 28), "limite: um lance que chega à casa 1 e um que sai da 32");

    // julgar: lances que não valem
    confere(!eh_legal(p, lance("21-18")), "limite: 21-18 não é diagonal, não vale");
    confere(!eh_legal(p, lance("11-15")), "inválido: 11-15 é peça das pretas, e as brancas jogam");
    Partida aberta = posicao(BRANCAS, {{18, PEAO_BRANCO}, {1, PEAO_PRETO}});
    confere(vale(aberta, 18, 15) && !vale(aberta, 18, 22), "inválido: o peão não anda para trás");
    confere(!vale(p, 26, 22), "inválido: 26-22, a casa 22 está ocupada");
    confere(!vale(p, 18, 14), "inválido: 18-14, não há peça na casa 18");
    confere(!vale(p, 22, 15) && !vale(aberta, 18, 10), "inválido: dois passos, na diagonal ou em frente");
    confere(!vale(p, 0, 1) && !vale(p, 33, 28) && !vale(p, 29, 33) && !vale(p, 22, 0), "inválido: casas que não existem");
    confere(contar(p, PEAO_BRANCO) == 12 && na_casa(p, 22) == PEAO_BRANCO && vez(p) == BRANCAS, "normal: julgar não mexe no tabuleiro");
    return resumo();
}
