// posicoes.h: ler uma posição escrita em texto, e dizer em que linha está o erro (cap. 25).
// Aqui só há declarações. As funções estão escritas uma vez, em student-engine/posicoes.cpp.
//
// O formato combinado, uma informação por linha:
//   # problema 02: as brancas jogam e ganham     comentário: começa com #, e o programa pula
//   vez brancas                                  de quem é a vez: "vez brancas" ou "vez pretas"
//   ........                                     8 linhas de 8 letras, da linha das casas 1 a 4
//   ...                                          até a das casas 29 a 32: . b p B P
// Linhas em branco também são puladas. Espaços no fim da linha não contam.
#ifndef POSICOES_H
#define POSICOES_H

#include "motor.h"
#include <istream>
#include <string>

// O resultado da leitura. POSICAO_LIDA é o zero, como o ACEITO do conferir.h.
enum ErroDePosicao {
    POSICAO_LIDA,
    NAO_ABRIU,            // o arquivo não existe, ou o nome está errado
    VEZ_ERRADA,           // a primeira linha que conta não é "vez brancas" nem "vez pretas"
    TAMANHO_ERRADO,       // a linha do tabuleiro não tem 8 letras
    LETRA_ESTRANHA,       // uma letra que não é . b p B P
    CASA_CLARA,           // uma peça numa casa que não se usa
    PEAO_NO_FIM,          // um peão na última linha dele: já seria dama
    FALTA_LINHA,          // o texto acabou antes da oitava linha do tabuleiro
    SOBRA_LINHA           // há mais alguma coisa depois da oitava
};

// Lê uma posição de qualquer entrada: um arquivo, um texto ou o teclado.
// POSICAO_LIDA: p recebe a posição, com o histórico vazio.
// Qualquer outro resultado: diz o primeiro erro achado, e p não muda.
// linha: a última linha lida, contando todas, do jeito que o editor de texto conta. A primeira é a 1.
ErroDePosicao ler_posicao(std::istream& entrada, Partida& p, int& linha);

// Abre o arquivo e lê a posição. NAO_ABRIU deixa linha em 0 e não muda p.
ErroDePosicao abrir_posicao(const std::string& arquivo, Partida& p, int& linha);

// Uma frase para quem escreveu o arquivo: o que está errado e o que se espera. Vazia para POSICAO_LIDA.
std::string explicar_posicao(ErroDePosicao erro);

#endif
