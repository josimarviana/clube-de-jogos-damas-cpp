// cap19-casos.cpp: o caderno de casos do cap. 18, agora com uma ficha por caso. Usa o SEU motor.
// Diz o que ele já cumpre das regras completas e o que falta. Rode de novo a cada capítulo:
//   g++ -std=c++20 -Wall -I contracts student-engine/programas/cap19-casos.cpp student-engine/motor.cpp -o casos
//   ./casos
// Para somar um caso, escreva uma ficha na lista. As brancas jogam.
#include "motor.h"
#include <iostream>
using namespace std;

struct Peca {
    char cor = BRANCAS;
    bool dama = false;
    int casa = 0;
};

struct Caso {
    string regra;
    vector<Peca> pecas;
    string lance;
    bool vale = false;                 // no torneio
};

// A letra do tabuleiro para esta peça.
char letra_da_peca(const Peca& peca) {
    if (peca.cor == BRANCAS) {
        if (peca.dama) {
            return DAMA_BRANCA;
        }
        return PEAO_BRANCO;
    }
    if (peca.dama) {
        return DAMA_PRETA;
    }
    return PEAO_PRETO;
}

// Põe as peças num tabuleiro vazio, com a vez das brancas.
Partida montar(const vector<Peca>& pecas) {
    Partida p;
    p.tabuleiro = vector<string>(TAMANHO, string(TAMANHO, VAZIA));
    for (const Peca& peca : pecas) {
        int linha = 0;
        int coluna = 0;
        if (casa_para_linha_coluna(peca.casa, linha, coluna)) {
            p.tabuleiro[linha][coluna] = letra_da_peca(peca);
        }
    }
    return p;
}

// O motor dá a mesma resposta que o torneio?
bool confere_caso(const Caso& caso) {
    Lance lance;
    bool aceito = de_texto(caso.lance, lance) && eh_legal(montar(caso.pecas), lance);
    return aceito == caso.vale;
}

int main() {
    const char b = BRANCAS;
    const char p = PRETAS;
    vector<Caso> casos = {
        {"um passo", {{b, false, 22}, {p, false, 11}}, "22-18", true},
        {"captura para trás", {{b, false, 14}, {p, false, 18}, {p, false, 2}}, "14x23", true},
        {"captura obrigatória", {{b, false, 18}, {b, false, 21}, {p, false, 15}}, "21-17", false},
        {"cadeia", {{b, false, 27}, {p, false, 23}, {p, false, 14}}, "27x18x9", true},
        {"cadeia até o fim", {{b, false, 27}, {p, false, 23}, {p, false, 14}}, "27x18", false},
        {"o peão que só passa", {{b, false, 9}, {p, false, 6}, {p, false, 7}}, "9x2x11", true},
        {"lei da maioria", {{b, false, 22}, {p, false, 17}, {p, false, 18}, {p, false, 11}}, "22x13", false},
        {"a dama voa", {{b, true, 29}, {p, false, 4}}, "29-15", true},
        {"a dama não pula a sua peça", {{b, true, 29}, {b, false, 22}, {p, false, 4}}, "29-15", false},
        {"a dama captura de longe", {{b, true, 29}, {p, false, 18}}, "29x11", true}};

    int faltam = 0;
    for (const Caso& caso : casos) {
        if (confere_caso(caso)) {
            cout << "ok     ";
        } else {
            cout << "FALTA  ";
            faltam++;
        }
        cout << caso.lance;
        if (!caso.vale) {
            cout << " não";
        }
        cout << " vale: " << caso.regra << "\n";
    }
    cout << "faltam " << faltam << " de " << casos.size() << "\n";
    return 0;
}
