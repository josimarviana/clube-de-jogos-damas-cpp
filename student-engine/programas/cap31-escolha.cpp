// cap31-escolha.cpp: o pior caso de cada lance de uma posição (cap. 31).
// Está pronto. Usa a SUA pior_caso. Rode na raiz do repositório:
//   make escolha
//   ./escolha                                    a mesa do Davi
//   ./escolha examples/posicoes/problema02.txt   qualquer posição em arquivo
#include "avaliar.h"
#include "motor.h"
#include "posicoes.h"
#include <iostream>
#include <string>
using namespace std;

int main(int quantos, char* argumentos[]) {
    string arquivo = quantos > 1 ? argumentos[1] : "examples/posicoes/mesa-do-davi.txt";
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
    cout << "vantagem de quem joga: " << vantagem(p, vez(p)) << "\n";
    for (const Lance& lance : lances_legais(p)) {
        cout << para_texto(lance) << "  pior caso " << pior_caso(p, lance) << "\n";
    }
}
