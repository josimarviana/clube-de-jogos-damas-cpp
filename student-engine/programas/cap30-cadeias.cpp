// cap30-cadeias.cpp: o que a regra deixa jogar numa posição, e quais peças cada lance toma (cap. 30).
// Está pronto. Usa a SUA lances_legais. Rode na raiz do repositório:
//   make cadeias
//   ./cadeias                                    a mesa da Elisa
//   ./cadeias examples/posicoes/problema03.txt   qualquer posição em arquivo
#include "motor.h"
#include "posicoes.h"
#include <iostream>
#include <string>
using namespace std;

int main(int quantos, char* argumentos[]) {
    string arquivo = quantos > 1 ? argumentos[1] : "examples/posicoes/mesa-da-elisa.txt";
    Partida p;
    int linha = 0;
    ErroDePosicao erro = abrir_posicao(arquivo, p, linha);
    if (erro != POSICAO_LIDA) {
        cout << arquivo << ", linha " << linha << ": " << explicar_posicao(erro) << "\n";
        return 1;
    }
    for (int i = 0; i < (int)p.tabuleiro.size(); i++) {
        cout << p.tabuleiro[i] << "  " << 4 * i + 1 << " a " << 4 * i + 4 << "\n";
    }
    vector<Lance> lista = lances_legais(p);
    for (const Lance& lance : lista) {
        cout << para_texto(lance);
        for (int i = 0; i < (int)lance.capturadas.size(); i++) {
            cout << (i == 0 ? "  toma " : ", ") << lance.capturadas[i];
        }
        cout << "\n";
    }
    cout << "lances: " << lista.size() << "\n";
}
