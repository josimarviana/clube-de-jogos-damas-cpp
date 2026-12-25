// comandos.cpp: as suas quatro funções de texto, escritas uma vez para todos os programas.
// Cap. 22: traga para cá as do seu programas/cap21-comandos.cpp. A struct Comando e a lista
// SEM_ARGUMENTO não vêm: elas já estão em contracts/comandos.h.
#include "comandos.h"
using namespace std;

vector<string> palavras(const string& linha) {
    // cap. 22: traga a sua do cap. 21
    (void)linha;
    return {};
}

string minusculas(string texto) {
    // cap. 22: traga a sua do cap. 21
    return texto;
}

bool ler_numero(const string& texto, int& numero) {
    // cap. 22: traga a sua do cap. 21
    (void)texto; (void)numero;
    return false;
}

Comando interpretar(const string& linha) {
    // cap. 22: traga a sua do cap. 21
    (void)linha;
    return Comando();
}
