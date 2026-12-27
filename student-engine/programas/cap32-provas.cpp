// cap32-provas.cpp: uma prova para cada problema da lista. Rode com: make provas && ./provas
// Um problema só entra na lista com uma prova que qualquer pessoa consiga repetir.
#include "integridade.h"
#include "motor.h"
#include <iostream>
#include <string>
using namespace std;

void mostrar(const string& titulo, const Partida& p) {
    Achado achado = conferir_partida(p);
    cout << titulo << "\n";
    if (achado.defeito == SEM_DEFEITO) {
        cout << "   nenhum defeito\n";
    } else {
        cout << "   " << explicar_defeito(achado) << "\n";
    }
}

int main() {
    Lance abertura;
    de_texto("22-18", abertura);

    Partida certa = nova_partida();
    if (certa.tabuleiro.size() != 8) {
        cout << "A nova_partida ainda não monta o tabuleiro: escreva o motor primeiro.\n";
        return 0;
    }
    jogar(certa, abertura);
    mostrar("0. a partida como deve ser", certa);

    Partida some = certa;
    some.tabuleiro[0][1] = '.';                 // a peça da casa 1, sem lance nenhum
    mostrar("1. uma linha qualquer some com uma peça", some);

    Partida vazia;                              // ninguém chamou a nova_partida
    mostrar("2. uma partida que nasce sem tabuleiro", vazia);

    // As suas provas entram aqui: uma partida, uma linha que a estraga, um mostrar.
}
