// motor.h: o contrato do motor de damas (livro 1, Clube de Jogos do Córrego Rico).
// C++ estruturado: structs só com dados, funções livres, enum simples e códigos de retorno.
// Sem class, sem exceções, sem ponteiros.
#ifndef MOTOR_H
#define MOTOR_H

#include <string>
#include <vector>

const int TAMANHO = 8;        // 8 linhas e 8 colunas
const int CASAS = 32;         // casas escuras, numeradas de 1 a 32

// Conteúdo de uma casa do tabuleiro.
const char VAZIA = '.';
const char PEAO_BRANCO = 'b';
const char PEAO_PRETO = 'p';
const char DAMA_BRANCA = 'B';
const char DAMA_PRETA = 'P';
const char FORA = '?';        // devolvido por peca_em para coordenadas fora do tabuleiro

// Cor de quem joga: a mesma letra do peão.
const char BRANCAS = 'b';
const char PRETAS = 'p';

enum Situacao { EM_ANDAMENTO, VITORIA_BRANCAS, VITORIA_PRETAS, EMPATE };

// Um lance completo. Casas de 1 a 32.
//   lance simples "22-18": origem 22, destino 18, paradas e capturadas vazias.
//   captura "27x18x9": origem 27, paradas {18}, destino 9, capturadas com as casas tomadas.
struct Lance {
    int origem = 0;
    int destino = 0;
    std::vector<int> paradas;     // casas onde a peça pousa no meio de uma cadeia, em ordem
    std::vector<int> capturadas;  // casas das peças tomadas, em ordem; vazio num lance simples
};

// A partida inteira. Pode ser copiada por valor: a cópia é uma partida independente.
struct Partida {
    std::vector<std::string> tabuleiro;            // 8 strings de 8 chars; linha 0 = lado das pretas
    char vez = BRANCAS;                            // BRANCAS ou PRETAS
    std::vector<Lance> historico;                  // lances jogados, do primeiro ao último
    std::vector<std::vector<std::string>> antes;   // tabuleiro antes de cada lance (para desfazer)
    bool empate_combinado = false;                 // os dois aceitaram o empate
};

// ---------- Estado ----------
Partida nova_partida();                                       // posição inicial, brancas jogam
char peca_em(const Partida& p, int linha, int coluna);        // VAZIA, b, p, B, P ou FORA
char vez(const Partida& p);                                   // BRANCAS ou PRETAS

// ---------- Casas e coordenadas (caps. 6 e 14) ----------
bool casa_para_linha_coluna(int casa, int& linha, int& coluna); // false se casa fora de 1..32
int linha_coluna_para_casa(int linha, int coluna);              // 0 se a casa é clara ou fora

// ---------- Jogadas ----------
std::vector<Lance> lances_legais(const Partida& p);   // já com captura obrigatória e lei da maioria
bool eh_legal(const Partida& p, const Lance& lance);   // compara origem, paradas e destino
bool jogar(Partida& p, const Lance& lance);            // false e nada muda se o lance for ilegal

// ---------- Cópia e histórico ----------
bool desfazer(Partida& p);                             // false se o histórico estiver vazio

// ---------- Resultado ----------
Situacao situacao(const Partida& p);
bool combinar_empate(Partida& p);                      // false se a partida já terminou

// ---------- Adaptador (notação das damas) ----------
std::string para_texto(const Lance& lance);              // "22-18" ou "27x18x9"
bool de_texto(const std::string& texto, Lance& lance);   // false se o texto for malformado;
                                                         // preenche origem, paradas e destino

// ---------- Arquivos (caps. 25 e 26) ----------
bool carregar_posicao(const std::string& arquivo, Partida& p);  // false se não abrir ou for inválido
bool salvar_partida(const Partida& p, const std::string& arquivo);

// ---------- Jogador ----------
// nivel 0: sorteia um lance legal (cap. 20). nivel 1: fica com os lances de maior pior_caso
// (contracts/avaliar.h) e sorteia entre eles (cap. 31).
// Nunca muda a partida. Se não houver lance legal, devolve um Lance com origem 0.
void semear(unsigned semente);                         // semente fixa nos testes
Lance lance_do_computador(const Partida& p, int nivel);

#endif
