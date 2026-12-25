// cap18-casos.cpp: o caderno de casos do torneio, com o SEU motor.
// Diz o que ele já cumpre das regras completas e o que falta. Rode de novo a cada capítulo:
//   g++ -std=c++20 -Wall -I contracts student-engine/programas/cap18-casos.cpp student-engine/motor.cpp -o casos
//   ./casos
// Para somar um caso, escreva na mesma posição das quatro listas.
#include "motor.h"
#include <iostream>
using namespace std;

// Monta a partida de um texto como "b27 p23 p14": a peça e a casa. As brancas jogam.
Partida montar(const string& pecas) {
    Partida p;
    p.tabuleiro = vector<string>(TAMANHO, string(TAMANHO, VAZIA));
    p.vez = BRANCAS;
    int i = 0;
    while (i < (int)pecas.size()) {
        char peca = pecas[i];
        i++;
        int casa = 0;
        while (i < (int)pecas.size() && pecas[i] != ' ') {
            casa = casa * 10 + (pecas[i] - '0');
            i++;
        }
        i++;                                           // pula o espaço
        int linha = 0;
        int coluna = 0;
        if (casa_para_linha_coluna(casa, linha, coluna)) {
            p.tabuleiro[linha][coluna] = peca;
        }
    }
    return p;
}

int main() {
    vector<string> regra = {
        "um passo", "captura para trás", "captura obrigatória",
        "cadeia", "cadeia até o fim", "lei da maioria",
        "a dama voa", "a dama não pula a sua peça", "a dama captura de longe"};
    vector<string> pecas = {
        "b22 p11", "b14 p18 p2", "b18 b21 p15",
        "b27 p23 p14", "b27 p23 p14", "b22 p17 p18 p11",
        "B29 p4", "B29 b22 p4", "B29 p18"};
    vector<string> lances = {
        "22-18", "14x23", "21-17",
        "27x18x9", "27x18", "22x13",
        "29-15", "29-15", "29x11"};
    vector<string> no_torneio = {
        "vale", "vale", "não vale",
        "vale", "não vale", "não vale",
        "vale", "não vale", "vale"};

    int faltam = 0;
    for (int i = 0; i < (int)regra.size(); i++) {
        Lance lance;
        string no_programa = "não vale";
        if (de_texto(lances[i], lance) && eh_legal(montar(pecas[i]), lance)) {
            no_programa = "vale";
        }
        if (no_programa == no_torneio[i]) {
            cout << "ok     ";
        } else {
            cout << "FALTA  ";
            faltam++;
        }
        cout << lances[i] << " " << no_torneio[i] << ": " << regra[i] << "\n";
    }
    cout << "faltam " << faltam << " de " << regra.size() << "\n";
    return 0;
}
