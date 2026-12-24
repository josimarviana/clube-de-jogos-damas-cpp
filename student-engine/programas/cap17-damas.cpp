// cap17-damas.cpp: damas 0.5 no terminal, com o SEU motor.
// Este programa vem pronto: é a main do capítulo, ligada ao contrato. Para compilar, na raiz do repositório:
//   g++ -std=c++20 -Wall -I contracts student-engine/programas/cap17-damas.cpp student-engine/motor.cpp -o damas
//   ./damas
// Digite um lance (22-18), ver, desistir ou fim. Para jogar uma partida gravada:
//   ./damas < examples/partidas/mesa-1.txt
#include "motor.h"
#include <iostream>
using namespace std;

// O tabuleiro, com o número da primeira e da última casa de cada linha.
void desenhar(const Partida& p) {
    for (int linha = 0; linha < (int)p.tabuleiro.size(); linha++) {
        cout << p.tabuleiro[linha] << "  " << 4 * linha + 1 << " a " << 4 * linha + 4 << "\n";
    }
}

string nome_do_lado(char lado) {
    if (lado == BRANCAS) {
        return "brancas";
    }
    return "pretas";
}

void tentar_lance(Partida& p, const string& texto) {
    string lado = nome_do_lado(vez(p));                // antes de a vez passar
    Lance lance;
    if (!de_texto(texto, lance)) {
        cout << texto << ": não é um lance\n";
    } else if (!lance.paradas.empty()) {
        cout << texto << ": captura em cadeia ainda não\n";
    } else if (!jogar(p, lance)) {
        cout << texto << ": não vale\n";
    } else {
        cout << lado << ": " << texto << "\n";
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
    Partida p = nova_partida();
    Situacao resultado = EM_ANDAMENTO;
    string texto;
    while (resultado == EM_ANDAMENTO && cin >> texto && texto != "fim") {
        if (texto == "ver") {
            desenhar(p);
        } else if (texto == "desistir") {
            if (vez(p) == BRANCAS) {
                resultado = VITORIA_PRETAS;
            } else {
                resultado = VITORIA_BRANCAS;
            }
        } else {
            tentar_lance(p, texto);
            resultado = situacao(p);
        }
    }
    anunciar(resultado);
    desenhar(p);
    return 0;
}
