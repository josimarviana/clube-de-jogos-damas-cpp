// integridade.cpp: a partida ainda faz sentido? (cap. 32). O que cada função promete está no integridade.h.
// Nenhuma regra das damas entra aqui: a jogar já sabe todas.
#include "integridade.h"
using namespace std;

Achado conferir_partida(const Partida& p) {
    // cap. 32: escreva aqui. Confira na ordem do enum Defeito e pare no primeiro
    (void)p;
    return Achado{};
}

string explicar_defeito(const Achado& achado) {
    // cap. 32: escreva aqui. Um switch sem default: assim o -Wall avisa se faltar um defeito
    (void)achado;
    return "";
}
