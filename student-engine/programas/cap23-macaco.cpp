// cap23-macaco.cpp: digita linhas ao acaso, como quem encosta a mão no teclado. Vem pronto.
// Na raiz do repositório:
//   make macaco treino23
//   echo "9 1000" | ./macaco > linhas.txt
//   ./treino23 < linhas.txt
// Leia a semente e a quantidade de linhas. A mesma semente escreve as mesmas linhas.
#include <iostream>
#include <random>
#include <string>
using namespace std;

// As teclas do macaco. Experimente "0123456789-x".
const string TECLAS = "abcdefghijklmnopqrstuvwxyz0123456789-,.; ";

int main() {
    unsigned semente = 0;
    int quantas = 0;
    if (!(cin >> semente >> quantas)) {
        cerr << "digite a semente e a quantidade de linhas\n";
        return 1;
    }
    mt19937 gerador(semente);
    cout << semente << "\n";                           // a primeira linha é a semente do treino
    for (int i = 0; i < quantas; i++) {
        int tamanho = gerador() % 8 + 1;
        string linha = "";
        for (int j = 0; j < tamanho; j++) {
            linha += TECLAS[gerador() % TECLAS.size()];
        }
        cout << linha << "\n";
    }
    return 0;
}
