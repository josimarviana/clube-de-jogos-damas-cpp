// cap32-xadrez.cpp: o tabuleiro de xadrez dentro do seu motor de damas. Compila sem aviso nenhum.
// Rode com: make xadrez && ./xadrez
#include "integridade.h"
#include "motor.h"
#include <iostream>
using namespace std;

int main() {
    Partida p = nova_partida();
    p.tabuleiro = {"tcbdrbct", "pppppppp", "........", "........",      // pretas: minúsculas
                   "........", "........", "PPPPPPPP", "TCBDRBCT"};     // brancas: MAIÚSCULAS
    for (char lado : {BRANCAS, PRETAS}) {
        p.vez = lado;
        cout << (lado == BRANCAS ? "brancas:" : "pretas:");
        int mostrados = 0;
        for (const Lance& lance : lances_legais(p)) {
            if (mostrados < 8) {
                cout << " " << para_texto(lance);
            }
            mostrados++;
        }
        cout << "  (" << mostrados << " lances)\n";
    }
    cout << "conferir_partida: " << explicar_defeito(conferir_partida(p)) << "\n";
}
