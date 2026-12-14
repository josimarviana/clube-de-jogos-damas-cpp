// posicao.h: monta posições de teste a partir das casas (1 a 32). Só usa o contrato.
#ifndef POSICAO_H
#define POSICAO_H

#include "motor.h"
#include <algorithm>
#include <string>
#include <vector>

struct Colocar {
    int casa;
    char peca;
};

inline Partida posicao(char quem_joga, const std::vector<Colocar>& pecas) {
    Partida p;
    p.tabuleiro = std::vector<std::string>(TAMANHO, std::string(TAMANHO, VAZIA));
    for (int i = 0; i < (int)pecas.size(); i++) {
        int l = 0, c = 0;
        casa_para_linha_coluna(pecas[i].casa, l, c);
        p.tabuleiro[l][c] = pecas[i].peca;
    }
    p.vez = quem_joga;
    return p;
}

inline Lance lance(const std::string& texto) {
    Lance x;
    de_texto(texto, x);
    return x;
}

inline char na_casa(const Partida& p, int casa) {
    int l = 0, c = 0;
    if (!casa_para_linha_coluna(casa, l, c)) return FORA;
    return peca_em(p, l, c);
}

// Os lances legais em texto, em ordem, para comparar com uma lista esperada.
inline std::vector<std::string> legais_em_texto(const Partida& p) {
    std::vector<Lance> v = lances_legais(p);
    std::vector<std::string> t;
    for (int i = 0; i < (int)v.size(); i++) t.push_back(para_texto(v[i]));
    std::sort(t.begin(), t.end());
    return t;
}

inline int contar(const Partida& p, char peca) {
    int n = 0;
    for (int l = 0; l < TAMANHO; l++)
        for (int c = 0; c < TAMANHO; c++)
            if (peca_em(p, l, c) == peca) n++;
    return n;
}

#endif
