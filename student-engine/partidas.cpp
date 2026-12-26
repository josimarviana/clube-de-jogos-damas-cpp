// partidas.cpp: guardar uma partida em texto e trazê-la de volta (cap. 26).
// O formato e o que cada função promete estão em contracts/partidas.h.
#include "partidas.h"
#include <fstream>
using namespace std;

bool escrever_partida(const Partida& p, ostream& saida) {
    // cap. 26: escreva aqui (desfaça uma cópia até o começo)
    (void)p; (void)saida;
    return false;
}

LeituraDePartida ler_partida(istream& entrada, Partida& p) {
    // cap. 26: escreva aqui (a parte de cima é da ler_posicao)
    (void)entrada; (void)p;
    LeituraDePartida leitura;
    leitura.erro = POSICAO_ERRADA;
    return leitura;
}

LeituraDePartida abrir_partida(const string& arquivo, Partida& p) {
    // cap. 26: escreva aqui (um ifstream, a pergunta se abriu e a ler_partida)
    (void)arquivo; (void)p;
    LeituraDePartida leitura;
    leitura.erro = PARTIDA_NAO_ABRIU;
    return leitura;
}

string explicar_partida(const LeituraDePartida& leitura) {
    // cap. 26: escreva aqui (um switch, com uma frase para cada erro)
    (void)leitura;
    return "";
}
