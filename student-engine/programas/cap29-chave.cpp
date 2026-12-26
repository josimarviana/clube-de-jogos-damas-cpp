// cap29-chave.cpp: quanto tempo leva a fase final em que quem perde sai (cap. 29).
// Está pronto. Mostra as rodadas e confere os totais com as suas três funções.
// Rode na raiz do repositório: make chave, ./chave (os inscritos do clube) ou ./chave 40
#include "torneio.h"
#include <fstream>
#include <iostream>
#include <string>
using namespace std;

const string INSCRITOS = "examples/torneio/inscritos.txt";

// Quantos nomes há no arquivo. -1 se ele não abriu.
int contar_inscritos() {
    ifstream entrada(INSCRITOS);
    if (!entrada) {
        return -1;
    }
    int quantos = 0;
    string texto;
    while (getline(entrada, texto)) {
        size_t inicio = texto.find_first_not_of(" \t\r");
        if (inicio != string::npos && texto[inicio] != '#') {
            quantos++;
        }
    }
    return quantos;
}

// O número escrito no texto. -1 se não é um número inteiro de 1 a 999999.
int ler_quantos(const string& texto) {
    if (texto.empty() || texto.size() > 6 || texto.find_first_not_of("0123456789") != string::npos) {
        return -1;
    }
    int n = stoi(texto);
    return n < 1 ? -1 : n;
}

// Uma linha por rodada. Também é recursiva: mostra esta rodada e pede a chave do torneio que sobra.
void mostrar_rodadas(int rodada, int pessoas) {
    if (pessoas == 1) {
        return;
    }
    cout << rodada << "\t" << pessoas << "\t" << pessoas / 2 << "\t" << pessoas % 2 << "\n";
    mostrar_rodadas(rodada + 1, pessoas - pessoas / 2);
}

int main(int quantos, char* argumentos[]) {
    int pessoas = quantos > 1 ? ler_quantos(argumentos[1]) : contar_inscritos();
    if (pessoas < 1) {
        cout << "uso: ./chave, na raiz do repositório, ou ./chave 40 (de 1 a 999999)\n";
        return 1;
    }
    cout << "rodada\tjogam\tpartid.\tfolga\n";
    mostrar_rodadas(1, pessoas);
    cout << "partidas: " << partidas_eliminatorio(pessoas) << "\n";
    cout << "rodadas:  " << rodadas_eliminatorio(pessoas) << "\n";
    cout << "folgas:   " << folgas_eliminatorio(pessoas) << "\n";
}
