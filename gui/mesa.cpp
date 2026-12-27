// mesa.cpp: as decisões da tela, sem a tela. Os testes estão em gui/testes/.
#include "mesa.h"
#include "avaliar.h"
#include <algorithm>
using namespace std;

namespace tela {

bool contem(const vector<int>& casas, int casa) {
    return find(casas.begin(), casas.end(), casa) != casas.end();
}

// As primeiras casas do lance são as do caminho?
bool comeca_com(const vector<int>& casas, const vector<int>& caminho) {
    if (caminho.size() > casas.size()) {
        return false;
    }
    for (int i = 0; i < (int)caminho.size(); i++) {
        if (casas[i] != caminho[i]) {
            return false;
        }
    }
    return true;
}

string nome_da_cor(char cor) {
    return cor == BRANCAS ? "brancas" : "pretas";
}

Mesa nova_mesa(int nivel_das_pretas) {
    Mesa mesa;
    mesa.partida = nova_partida();
    mesa.nivel_das_pretas = nivel_das_pretas;
    return mesa;
}

int casa_no_ponto(int x, int y, int lado, bool virado) {
    if (x < 0 || y < 0) {
        return 0;                              // -20 / 76 dá 0, e não -1: sem isto, seria a coluna 0
    }
    int linha = y / lado;
    int coluna = x / lado;
    if (virado) {
        linha = TAMANHO - 1 - linha;
        coluna = TAMANHO - 1 - coluna;
    }
    return linha_coluna_para_casa(linha, coluna);
}

vector<int> casas_do_lance(const Lance& lance) {
    vector<int> casas = {lance.origem};
    for (int parada : lance.paradas) {
        casas.push_back(parada);
    }
    casas.push_back(lance.destino);
    return casas;
}

vector<int> proximas_casas(const Mesa& mesa) {
    vector<int> proximas;
    if (mesa.caminho.empty()) {
        return proximas;
    }
    for (const Lance& lance : lances_legais(mesa.partida)) {
        vector<int> casas = casas_do_lance(lance);
        if (casas.size() > mesa.caminho.size() && comeca_com(casas, mesa.caminho)) {
            int casa = casas[mesa.caminho.size()];
            if (!contem(proximas, casa)) {
                proximas.push_back(casa);
            }
        }
    }
    return proximas;
}

vector<int> pecas_que_tomam(const Mesa& mesa) {
    vector<int> pecas;
    for (const Lance& lance : lances_legais(mesa.partida)) {
        if (!lance.capturadas.empty() && !contem(pecas, lance.origem)) {
            pecas.push_back(lance.origem);
        }
    }
    return pecas;
}

bool vez_do_computador(const Mesa& mesa) {
    return mesa.nivel_das_pretas != PESSOA && vez(mesa.partida) == PRETAS
        && situacao(mesa.partida) == EM_ANDAMENTO;
}

// Tenta pôr a peça desta casa no começo do caminho. Se não dá, explica.
void escolher(Mesa& mesa, int casa) {
    const Partida& p = mesa.partida;
    mesa.caminho.clear();
    mesa.recado = "";
    int linha = 0;
    int coluna = 0;
    if (!casa_para_linha_coluna(casa, linha, coluna) || peca_em(p, linha, coluna) == VAZIA) {
        return;
    }
    for (const Lance& lance : lances_legais(p)) {
        if (lance.origem == casa) {
            mesa.caminho = {casa};
            return;
        }
    }
    char peca = peca_em(p, linha, coluna);
    bool da_vez = vez(p) == BRANCAS ? peca == PEAO_BRANCO || peca == DAMA_BRANCA
                                    : peca == PEAO_PRETO || peca == DAMA_PRETA;
    if (!da_vez) {
        mesa.recado = "a vez é das " + nome_da_cor(vez(p));
    } else if (!pecas_que_tomam(mesa).empty()) {
        mesa.recado = "outra peça tem de capturar";
    } else {
        mesa.recado = "a " + to_string(casa) + " não tem para onde ir";
    }
}

void clicar(Mesa& mesa, int casa) {
    if (situacao(mesa.partida) != EM_ANDAMENTO || vez_do_computador(mesa)) {
        return;
    }
    if (!mesa.caminho.empty() && casa == mesa.caminho[0] && !contem(proximas_casas(mesa), casa)) {
        mesa.caminho.clear();                  // clicou de novo na peça: solta
        return;
    }
    if (!contem(proximas_casas(mesa), casa)) {
        escolher(mesa, casa);
        return;
    }
    mesa.caminho.push_back(casa);
    mesa.recado = "continue a captura";
    for (const Lance& lance : lances_legais(mesa.partida)) {
        if (casas_do_lance(lance) == mesa.caminho) {
            jogar(mesa.partida, lance);
            mesa.caminho.clear();
            mesa.recado = "";
            return;
        }
    }
}

void passar_o_tempo(Mesa& mesa, double agora) {
    if (!vez_do_computador(mesa)) {
        mesa.hora_de_jogar = -1;
    } else if (mesa.hora_de_jogar < 0) {
        mesa.hora_de_jogar = agora + PAUSA;    // a vez acabou de chegar: marca a hora e sai
    } else if (agora >= mesa.hora_de_jogar) {
        mesa.hora_de_jogar = -1;
        Lance lance = lance_do_computador(mesa.partida, mesa.nivel_das_pretas);
        if (!jogar(mesa.partida, lance)) {
            mesa.nivel_das_pretas = PESSOA;    // sem isto, ele tentaria para sempre
            mesa.recado = "o computador ainda não sabe jogar";
        }
    }
}

void voltar(Mesa& mesa) {
    mesa.caminho.clear();
    mesa.hora_de_jogar = -1;
    mesa.recado = "";
    if (!desfazer(mesa.partida)) {
        mesa.recado = "não há lance para desfazer";
    }
    if (vez_do_computador(mesa)) {
        desfazer(mesa.partida);
    }
}

void pedir_empate(Mesa& mesa) {
    if (vez_do_computador(mesa)) {
        return;
    }
    mesa.caminho.clear();
    if (mesa.nivel_das_pretas != PESSOA && vantagem(mesa.partida, PRETAS) > 0) {
        mesa.recado = "o computador não aceita: está na frente";
    } else if (!combinar_empate(mesa.partida)) {
        mesa.recado = "não dá para combinar o empate";
    }
}

}  // namespace tela
