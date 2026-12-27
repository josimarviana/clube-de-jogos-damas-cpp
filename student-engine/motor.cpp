// motor.cpp: o SEU motor de damas. Cada função começa vazia e você a escreve no capítulo indicado.
// O contrato (o que cada função promete) está em contracts/motor.h. Não mude o contrato.
// Para conferir: bash tests/confere.sh NN   (ou bash tests/confere-tudo.sh)
// No cap. 22 você divide este arquivo por assunto. Os testes compilam todos os .cpp desta pasta.
#include "motor.h"
#include <random>
using namespace std;

const int CASAS_POR_LINHA = 4;

// ---------- As suas funções do cap. 15 ----------
// Só usam o que você já conhece: int, char, string e vector, sempre por valor.
// As funções do contrato, mais abaixo, chamam estas.

// Existe uma casa com esse número?
bool casa_existe(int casa) {
    // cap. 15: escreva aqui
    (void)casa;
    return false;
}

// Linha (0 a 7) de uma casa que existe.
int linha_da_casa(int casa) {
    // cap. 15: escreva aqui (a conta é a do cap. 6)
    (void)casa;
    return 0;
}

// Coluna (0 a 7) de uma casa que existe.
int coluna_da_casa(int casa) {
    // cap. 15: escreva aqui
    (void)casa;
    return 0;
}

// O tabuleiro do começo da partida: 8 textos de 8 caracteres, linha 0 do lado das pretas.
vector<string> tabuleiro_inicial() {
    // cap. 15: escreva aqui
    return {};
}

// O caractere da casa, ou FORA se a linha ou a coluna não existe.
char conteudo(vector<string> t, int linha, int coluna) {
    // cap. 15: escreva aqui (a conferência é a do cap. 13)
    (void)t; (void)linha; (void)coluna;
    return FORA;
}

// BRANCAS para b e B, PRETAS para p e P, VAZIA para uma casa vazia.
char cor_da_peca(char peca) {
    // cap. 15: escreva aqui
    return peca;
}

// As casas de um lance como 22-18 ou 27x18x9; vetor vazio se o texto não é um lance.
vector<int> ler_jogada(string texto) {
    // cap. 15: escreva aqui (a leitura é a do cap. 14)
    (void)texto;
    return {};
}

// O lance simples de origem para destino vale para quem tem a vez? Aceita qualquer número de casa.
bool jogada_valida(vector<string> t, char vez, int origem, int destino) {
    // cap. 15: escreva aqui
    (void)t; (void)vez; (void)origem; (void)destino;
    return false;
}

// ---------- As suas funções do cap. 16 ----------
// O & no parâmetro diz que a função mexe no original. Com const &, ela só olha, e não copia.

// A captura de uma peça só, de origem para destino, vale para quem tem a vez?
// Aceita qualquer número de casa. Não muda nada.
bool captura_valida(const vector<string>& t, char vez, int origem, int destino) {
    // cap. 16: escreva aqui
    (void)t; (void)vez; (void)origem; (void)destino;
    return false;
}

// Leva a peça de origem para destino, e a origem fica vazia. Só para casas que existem.
void mover(vector<string>& t, int origem, int destino) {
    // cap. 16: escreva aqui
    (void)t; (void)origem; (void)destino;
}

// O peão que está na última linha do seu caminho vira dama. Nos outros casos, nada muda.
void promover(vector<string>& t, int casa) {
    // cap. 16: escreva aqui
    (void)t; (void)casa;
}

// Troca BRANCAS por PRETAS, e PRETAS por BRANCAS.
void passar_a_vez(char& vez) {
    // cap. 16: escreva aqui
    (void)vez;
}

// Joga um lance simples ou a captura de uma peça: move, tira a peça tomada, promove e passa a vez.
// Se o lance não vale, devolve false e nada muda.
bool fazer_jogada(vector<string>& t, char& vez, int origem, int destino) {
    // cap. 16: escreva aqui
    (void)t; (void)vez; (void)origem; (void)destino;
    return false;
}

// ---------- As suas funções do cap. 17 ----------
// Situacao está em contracts/motor.h: EM_ANDAMENTO, VITORIA_BRANCAS, VITORIA_PRETAS ou EMPATE.

// Quem tem a vez consegue jogar? Experimenta todos os pares de casas.
bool tem_lance(const vector<string>& t, char vez) {
    // cap. 17: escreva aqui
    (void)t; (void)vez;
    return true;
}

// O resultado quando esse lado perde.
Situacao derrota_de(char lado) {
    // cap. 17: escreva aqui
    (void)lado;
    return EM_ANDAMENTO;
}

// Quem tem a vez e não tem lance perde: sem peças ou com todas presas.
Situacao situacao_da_partida(const vector<string>& t, char vez) {
    // cap. 17: escreva aqui
    (void)t; (void)vez;
    return EM_ANDAMENTO;
}

// ---------- As suas funções do cap. 19 ----------
// Daqui em diante as funções recebem a ficha inteira: Partida e Lance estão em contracts/motor.h.

// As casas das peças que o lance toma nesta partida; vetor vazio se ele não captura.
// Olha a posição de antes do lance. Não muda nada.
vector<int> pecas_tomadas(const Partida& p, const Lance& lance) {
    // cap. 19: escreva aqui (uma captura toma uma peça; a cadeia é do cap. 30)
    (void)p; (void)lance;
    return {};
}

// ---------- As suas funções do cap. 20 ----------

// O gerador do computador (pronto). É a única variável global do motor: a semear e a
// lance_do_computador são chamadas em momentos diferentes e precisam do mesmo gerador.
mt19937 gerador;

// Em que posição da lista está este lance? Compara origem, paradas e destino. -1 se não está.
int posicao_do_lance(const vector<Lance>& lista, const Lance& procurado) {
    // cap. 20: escreva aqui
    (void)lista; (void)procurado;
    return -1;
}

// ---------- O contrato ----------
// As funções marcadas com "pronta" só ligam o contrato às suas. O & é do cap. 16.
// As structs Partida e Lance são do cap. 19: até lá, basta saber que p.tabuleiro é o tabuleiro da partida.

// ---------- Estado ----------
Partida nova_partida() {
    // pronta: usa a sua tabuleiro_inicial
    Partida p;
    p.tabuleiro = tabuleiro_inicial();
    p.vez = BRANCAS;
    return p;
}

char peca_em(const Partida& p, int linha, int coluna) {
    // pronta: usa a sua conteudo
    return conteudo(p.tabuleiro, linha, coluna);
}

char vez(const Partida& p) {
    // pronta
    return p.vez;
}

// ---------- Casas e coordenadas ----------
bool casa_para_linha_coluna(int casa, int& linha, int& coluna) {
    // pronta: usa as suas casa_existe, linha_da_casa e coluna_da_casa
    if (!casa_existe(casa)) {
        return false;
    }
    linha = linha_da_casa(casa);
    coluna = coluna_da_casa(casa);
    return true;
}

int linha_coluna_para_casa(int linha, int coluna) {
    // cap. 15: escreva aqui (0 se a casa é clara ou está fora)
    (void)linha; (void)coluna;
    return 0;
}

// ---------- Jogadas ----------
std::vector<Lance> lances_legais(const Partida& p) {
    // cap. 20: escreva aqui (um passo e a captura de uma peça, cada lance com as suas capturadas).
    // Cap. 24: captura obrigatória; antes, escreva os seus testes em programas/cap24-testes.cpp.
    // Cap. 30: a cadeia, a maioria e a dama voadora.
    (void)p;
    return {};
}

bool eh_legal(const Partida& p, const Lance& lance) {
    // pronta: usa as suas jogada_valida e captura_valida.
    // Cap. 20: troque por uma procura em lances_legais, com a sua posicao_do_lance.
    if (!lance.paradas.empty()) {
        return false;                                  // captura em cadeia: cap. 30
    }
    return jogada_valida(p.tabuleiro, p.vez, lance.origem, lance.destino)
        || captura_valida(p.tabuleiro, p.vez, lance.origem, lance.destino);
}

bool jogar(Partida& p, const Lance& lance) {
    // pronta até o cap. 18: usa a sua fazer_jogada.
    // Cap. 19: guarde o lance em p.historico, com as capturadas, e o tabuleiro de antes em p.antes.
    if (!lance.paradas.empty()) {
        return false;                                  // captura em cadeia: cap. 30
    }
    return fazer_jogada(p.tabuleiro, p.vez, lance.origem, lance.destino);
}

// ---------- Cópia e histórico ----------
bool desfazer(Partida& p) {
    // cap. 21: escreva aqui: o tabuleiro volta a ser o último de p.antes, os dois vetores encolhem,
    // a vez volta e o empate combinado (cap. 22) deixa de valer
    (void)p;
    return false;
}

// ---------- Resultado ----------
Situacao situacao(const Partida& p) {
    // pronta: usa a sua situacao_da_partida. Cap. 22: o empate combinado.
    return situacao_da_partida(p.tabuleiro, p.vez);
}

bool combinar_empate(Partida& p) {
    // cap. 22: escreva aqui. Com o empate combinado, a situacao diz EMPATE, nenhum lance é legal
    // e a jogar recusa tudo.
    (void)p;
    return false;
}

// ---------- Adaptador (notação das damas) ----------
std::string para_texto(const Lance& lance) {
    // cap. 20: escreva aqui. Com capturadas, o separador é x; as paradas entram no meio.
    (void)lance;
    return "";
}

bool de_texto(const std::string& texto, Lance& lance) {
    // pronta: usa a sua ler_jogada. Cap. 23: recuse todas as formas erradas.
    lance = Lance();
    vector<int> casas = ler_jogada(texto);
    if (casas.empty()) {
        return false;
    }
    lance.origem = casas[0];
    lance.destino = casas.back();
    for (int i = 1; i < (int)casas.size() - 1; i++) {
        lance.paradas.push_back(casas[i]);
    }
    return true;
}

// ---------- Arquivos ----------
bool carregar_posicao(const std::string& arquivo, Partida& p) {
    // cap. 25: escreva aqui (inclua "posicoes.h" e chame a abrir_posicao)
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
    // cap. 20: escreva aqui (gerador.seed põe o gerador no começo da sequência dessa semente)
    (void)semente;
}

Lance lance_do_computador(const Partida& p, int nivel) {
    // cap. 20: escreva aqui o nível 0: sorteie com o gerador e %, nunca com uniform_int_distribution.
    // Cap. 31: o nível 1. Antes do sorteio, deixe na lista só os lances de maior pior_caso (avaliar.h).
    (void)p; (void)nivel;
    return Lance();
}
