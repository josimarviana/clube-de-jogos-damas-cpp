// torneio.cpp: as funções do torneio do clube. O contrato está em contracts/torneio.h.
#include "torneio.h"

int fora_de_ordem(const std::vector<std::string>& nomes) {
    // cap. 27: escreva aqui (compare cada nome com o anterior)
    (void)nomes;
    return -1;
}

int buscar_inscrito(const std::vector<std::string>& nomes_em_ordem, const std::string& nome) {
    // cap. 27: escreva aqui (busca binária)
    (void)nomes_em_ordem; (void)nome;
    return -1;
}

bool inscrever(std::vector<std::string>& nomes_em_ordem, const std::string& nome) {
    // cap. 27: escreva aqui (ache o lugar e use insert)
    (void)nomes_em_ordem; (void)nome;
    return false;
}

int mesa_de(const std::vector<std::string>& nomes_em_ordem, const std::string& nome) {
    // cap. 27: escreva aqui (a buscar_inscrito já dá a posição)
    (void)nomes_em_ordem; (void)nome;
    return NAO_INSCRITO;
}

bool vem_antes(const Inscrito& a, const Inscrito& b) {
    // cap. 28: escreva aqui (um critério por vez; o seguinte só decide se o anterior empatou)
    (void)a; (void)b;
    return false;
}

void ordenar_por_selecao(std::vector<Inscrito>& lista) {
    // cap. 28: escreva aqui (ache o primeiro dos que sobraram e use std::swap)
    (void)lista;
}

void ordenar_por_insercao(std::vector<Inscrito>& lista) {
    // cap. 28: escreva aqui (guarde a pessoa, empurre quem vem depois dela, ponha no buraco)
    (void)lista;
}

std::vector<Inscrito> tabela(const std::vector<Inscrito>& inscritos) {
    // cap. 28: escreva aqui (copie, ordene a cópia com std::sort e vem_antes, devolva a cópia)
    return inscritos;
}

int partidas_eliminatorio(int inscritos) {
    // cap. 29: escreva aqui (recursão: as partidas desta rodada mais as do torneio que sobra)
    (void)inscritos;
    return -1;
}

int rodadas_eliminatorio(int inscritos) {
    // cap. 29: escreva aqui (o mesmo desenho: o que esta rodada acrescenta?)
    (void)inscritos;
    return -1;
}

int folgas_eliminatorio(int inscritos) {
    // cap. 29: escreva aqui (n % 2 diz se alguém folga nesta rodada)
    (void)inscritos;
    return -1;
}
