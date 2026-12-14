// motor.cpp: o SEU motor de damas. Cada função começa vazia e você a escreve no capítulo indicado.
// O contrato (o que cada função promete) está em contracts/motor.h. Não mude o contrato.
// Para conferir: bash tests/confere.sh NN   (ou bash tests/confere-tudo.sh)
#include "motor.h"

// ---------- Estado ----------
Partida nova_partida() {
    // cap. 15: escreva aqui (a posição inicial). No cap. 19 ela passa a usar a struct Partida.
    return Partida();
}

char peca_em(const Partida& p, int linha, int coluna) {
    // cap. 15: escreva aqui
    (void)p; (void)linha; (void)coluna;
    return FORA;
}

char vez(const Partida& p) {
    // cap. 15: escreva aqui
    return p.vez;
}

// ---------- Casas e coordenadas ----------
bool casa_para_linha_coluna(int casa, int& linha, int& coluna) {
    // cap. 14: escreva aqui (você já fez a conta no cap. 6)
    (void)casa; linha = 0; coluna = 0;
    return false;
}

int linha_coluna_para_casa(int linha, int coluna) {
    // cap. 14: escreva aqui
    (void)linha; (void)coluna;
    return 0;
}

// ---------- Jogadas ----------
std::vector<Lance> lances_legais(const Partida& p) {
    // cap. 20: escreva aqui (lances simples). Cap. 24: captura obrigatória. Cap. 30: maioria e dama voadora.
    (void)p;
    return {};
}

bool eh_legal(const Partida& p, const Lance& lance) {
    // cap. 15: escreva aqui (lance simples). Cap. 20: passe a comparar com lances_legais.
    (void)p; (void)lance;
    return false;
}

bool jogar(Partida& p, const Lance& lance) {
    // cap. 16: escreva aqui
    (void)p; (void)lance;
    return false;
}

// ---------- Cópia e histórico ----------
bool desfazer(Partida& p) {
    // cap. 21: escreva aqui
    (void)p;
    return false;
}

// ---------- Resultado ----------
Situacao situacao(const Partida& p) {
    // cap. 17: escreva aqui
    (void)p;
    return EM_ANDAMENTO;
}

bool combinar_empate(Partida& p) {
    // cap. 22: escreva aqui
    (void)p;
    return false;
}

// ---------- Adaptador (notação das damas) ----------
std::string para_texto(const Lance& lance) {
    // cap. 14: escreva aqui
    (void)lance;
    return "";
}

bool de_texto(const std::string& texto, Lance& lance) {
    // cap. 15: escreva aqui. Cap. 23: recuse todas as formas erradas.
    (void)texto; lance = Lance();
    return false;
}

// ---------- Arquivos ----------
bool carregar_posicao(const std::string& arquivo, Partida& p) {
    // cap. 25: escreva aqui
    (void)arquivo; (void)p;
    return false;
}

bool salvar_partida(const Partida& p, const std::string& arquivo) {
    // cap. 26: escreva aqui
    (void)p; (void)arquivo;
    return false;
}

// ---------- Jogador ----------
void semear(unsigned semente) {
    // cap. 20: escreva aqui (use std::mt19937 e a saída crua com %, nunca uniform_int_distribution)
    (void)semente;
}

Lance lance_do_computador(const Partida& p, int nivel) {
    // cap. 20: escreva aqui o nível 0. Cap. 31: o nível 1.
    (void)p; (void)nivel;
    return Lance();
}
