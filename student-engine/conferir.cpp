// conferir.cpp: por que um lance foi recusado, e como pedir de novo (cap. 23).
// O que cada função promete está em contracts/conferir.h.
#include "conferir.h"
#include "comandos.h"
#include <cctype>
#include <iostream>
using namespace std;

Recusa conferir_lance(const Partida& p, const string& texto, Lance& lance) {
    // cap. 23: escreva aqui
    (void)p; (void)texto; (void)lance;
    return NAO_E_LANCE;
}

string explicar(Recusa recusa) {
    // cap. 23: escreva aqui (um switch, com uma frase para cada recusa)
    (void)recusa;
    return "";
}

bool pedir_numero(istream& entrada, const string& pergunta, int& numero) {
    // cap. 23: escreva aqui
    (void)entrada; (void)pergunta; (void)numero;
    return false;
}
