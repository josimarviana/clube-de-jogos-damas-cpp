// cap31-duelo.cpp: dois níveis do computador, um contra o outro, muitas vezes (cap. 31).
// Está pronto. Usa a SUA lance_do_computador. Rode na raiz do repositório:
//   make duelo
//   ./duelo              nível 1 contra nível 0, 1000 partidas
//   ./duelo 1 1 200      os dois níveis e quantas partidas
#include "motor.h"
#include <cstdlib>
#include <iostream>
#include <string>
using namespace std;

const int LIMITE = 200;                    // lances de uma partida que não acaba

int main(int quantos, char* argumentos[]) {
    int numeros[3] = {1, 0, 1000};
    for (int i = 1; i < quantos && i <= 3; i++) {
        numeros[i - 1] = atoi(argumentos[i]);
    }
    int primeiro = numeros[0], segundo = numeros[1], partidas = numeros[2];
    int venceu = 0, perdeu = 0, sem_fim = 0;
    semear(1);
    for (int i = 0; i < partidas; i++) {
        char cor_do_primeiro = i % 2 == 0 ? BRANCAS : PRETAS;      // cada um começa metade
        Partida p = nova_partida();
        while (situacao(p) == EM_ANDAMENTO && (int)p.historico.size() < LIMITE) {
            int nivel = vez(p) == cor_do_primeiro ? primeiro : segundo;
            if (!jogar(p, lance_do_computador(p, nivel))) {
                cout << "o computador escolheu um lance que não vale\n";
                return 1;
            }
        }
        if (situacao(p) == EM_ANDAMENTO) {
            sem_fim++;
        } else if ((situacao(p) == VITORIA_BRANCAS) == (cor_do_primeiro == BRANCAS)) {
            venceu++;
        } else {
            perdeu++;
        }
    }
    cout << "nível " << primeiro << " contra nível " << segundo << ", " << partidas << " partidas\n";
    cout << "o primeiro venceu: " << venceu << "\n";
    cout << "o segundo venceu:  " << perdeu << "\n";
    cout << "sem fim em " << LIMITE << " lances: " << sem_fim << "\n";
}
