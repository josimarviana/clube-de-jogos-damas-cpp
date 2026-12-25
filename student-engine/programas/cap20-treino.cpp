// cap20-treino.cpp: você de brancas, o computador de pretas, com o SEU motor.
// Este programa vem pronto. Para compilar, na raiz do repositório:
//   g++ -std=c++20 -Wall -I contracts student-engine/programas/cap20-treino.cpp student-engine/motor.cpp -o treino
//   ./treino
// Primeiro digite a semente do sorteio (um número). A mesma semente repete os sorteios.
// Depois, um lance (22-18), quais, ver, desistir ou fim.
#include "motor.h"
#include <iostream>
using namespace std;

// O tabuleiro, com o número da primeira e da última casa de cada linha.
void desenhar(const Partida& p) {
    for (int linha = 0; linha < (int)p.tabuleiro.size(); linha++) {
        cout << p.tabuleiro[linha] << "  " << 4 * linha + 1 << " a " << 4 * linha + 4 << "\n";
    }
}

void mostrar_lances(const vector<Lance>& lista) {
    cout << "valem " << lista.size() << ":";
    for (const Lance& lance : lista) {
        cout << " " << para_texto(lance);
    }
    cout << "\n";
}

// O seu lance. Devolve false se ele foi recusado.
bool tentar_lance(Partida& p, const string& texto) {
    Lance lance;
    if (!de_texto(texto, lance)) {
        cout << texto << ": não é um lance\n";
        return false;
    }
    if (!jogar(p, lance)) {
        cout << texto << ": não vale (digite quais para ver a lista)\n";
        return false;
    }
    return true;
}

void vez_do_computador(Partida& p) {
    Lance lance = lance_do_computador(p, 0);
    if (jogar(p, lance)) {
        cout << "computador: " << para_texto(lance) << "\n";
    } else {
        cout << "o computador escolheu um lance que não vale\n";
    }
}

void anunciar(Situacao resultado) {
    switch (resultado) {
        case EM_ANDAMENTO:
            cout << "partida interrompida\n";
            break;
        case VITORIA_BRANCAS:
            cout << "vitória das brancas\n";
            break;
        case VITORIA_PRETAS:
            cout << "vitória das pretas\n";
            break;
        case EMPATE:
            cout << "empate\n";
            break;
    }
}

int main() {
    unsigned semente = 0;
    cout << "semente do sorteio: ";
    cin >> semente;
    semear(semente);
    Partida p = nova_partida();
    Situacao resultado = situacao(p);
    string texto;
    while (resultado == EM_ANDAMENTO && cin >> texto && texto != "fim") {
        if (texto == "ver") {
            desenhar(p);
        } else if (texto == "quais") {
            mostrar_lances(lances_legais(p));
        } else if (texto == "desistir") {
            resultado = VITORIA_PRETAS;
        } else if (tentar_lance(p, texto)) {
            resultado = situacao(p);
            if (resultado == EM_ANDAMENTO) {
                vez_do_computador(p);
                resultado = situacao(p);
            }
        }
    }
    anunciar(resultado);
    desenhar(p);
    return 0;
}
