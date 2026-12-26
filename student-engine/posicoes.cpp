// posicoes.cpp: ler uma posição escrita em texto (cap. 25).
// O formato e o que cada função promete estão em contracts/posicoes.h.
#include "posicoes.h"
#include <fstream>
using namespace std;

ErroDePosicao ler_posicao(istream& entrada, Partida& p, int& linha) {
    // cap. 25: escreva aqui
    (void)entrada; (void)p; (void)linha;
    return VEZ_ERRADA;
}

ErroDePosicao abrir_posicao(const string& arquivo, Partida& p, int& linha) {
    // cap. 25: escreva aqui (um ifstream, a pergunta se abriu e a ler_posicao)
    (void)arquivo; (void)p; (void)linha;
    return NAO_ABRIU;
}

string explicar_posicao(ErroDePosicao erro) {
    // cap. 25: escreva aqui (um switch, com uma frase para cada erro)
    (void)erro;
    return "";
}
