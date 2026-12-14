// torneio.cpp: as funções do torneio do clube. O contrato está em contracts/torneio.h.
#include "torneio.h"

int buscar_inscrito(const std::vector<std::string>& nomes_em_ordem, const std::string& nome) {
    // cap. 27: escreva aqui (busca binária)
    (void)nomes_em_ordem; (void)nome;
    return -1;
}

bool vem_antes(const Inscrito& a, const Inscrito& b) {
    // cap. 28: escreva aqui
    (void)a; (void)b;
    return false;
}

std::vector<Inscrito> tabela(const std::vector<Inscrito>& inscritos) {
    // cap. 28: escreva aqui (copie, ordene com std::sort e vem_antes, devolva a cópia)
    return inscritos;
}

int partidas_eliminatorio(int inscritos) {
    // cap. 29: escreva aqui (recursão)
    (void)inscritos;
    return -1;
}
