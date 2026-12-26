// partidas.h: guardar uma partida em texto e trazê-la de volta (cap. 26).
// Aqui só há declarações. As funções estão escritas uma vez, em student-engine/partidas.cpp.
//
// O formato: a posição do começo, como no posicoes.h, e depois os lances.
//   # partida salva pelo Clube de Jogos do Córrego Rico
//   vez brancas                    quem jogou o primeiro lance
//   .p.p.p.p                       as 8 linhas do tabuleiro ANTES do primeiro lance
//   ...
//   lances 22-18 11-15 18x11       todos, em ordem, numa linha só; sem nenhum lance, só a palavra
//   empate                         só se os dois combinaram o empate
// Linhas em branco e comentários são pulados. Um arquivo que só tem a posição também vale: zero lances.
#ifndef PARTIDAS_H
#define PARTIDAS_H

#include "motor.h"
#include "posicoes.h"
#include <istream>
#include <ostream>
#include <string>

// O resultado da leitura. PARTIDA_LIDA é o zero.
enum ErroDePartida {
    PARTIDA_LIDA,
    PARTIDA_NAO_ABRIU,    // o arquivo não existe, ou o nome está errado
    POSICAO_ERRADA,       // o erro está na parte da posição: o campo posicao diz qual
    LANCE_ILEGIVEL,       // um texto que não é lance, como 22-x
    LANCE_IMPOSSIVEL,     // é um lance, mas não vale naquele ponto da partida
    SOBRA_NO_FIM          // há mais alguma coisa depois dos lances
};

// O que a leitura achou.
struct LeituraDePartida {
    ErroDePartida erro = PARTIDA_LIDA;
    ErroDePosicao posicao = POSICAO_LIDA;    // só na POSICAO_ERRADA
    int linha = 0;                           // a última linha lida, contada como no editor
    std::string lance;                       // o texto do lance, em LANCE_ILEGIVEL e LANCE_IMPOSSIVEL
    int numero = 0;                          // e qual é ele: 1 é o primeiro
};

// Escreve a partida no formato de cima, em qualquer saída: um arquivo, um texto ou a tela.
// Devolve false se a saída falhou.
bool escrever_partida(const Partida& p, std::ostream& saida);

// Lê a posição do começo e joga os lances, um por um. Se der tudo certo, p recebe a partida,
// com o histórico, e a desfazer volta até o começo. Se algo estiver errado, p não muda.
LeituraDePartida ler_partida(std::istream& entrada, Partida& p);

// Abre o arquivo e lê a partida. PARTIDA_NAO_ABRIU deixa a linha em 0 e não muda p.
LeituraDePartida abrir_partida(const std::string& arquivo, Partida& p);

// Uma frase para quem abriu o arquivo. Vazia para PARTIDA_LIDA.
// Na POSICAO_ERRADA, é a frase da explicar_posicao. Nos dois erros de lance, traz o número e o texto dele.
std::string explicar_partida(const LeituraDePartida& leitura);

// A salvar_partida, do motor.h, promete mais uma coisa: o arquivo antigo só some quando o novo está
// inteiro. Ela escreve em arquivo + ".novo", fecha, confere e só então troca o nome.
// Se algo falhar, devolve false, o antigo continua lá e nenhum ".novo" fica para trás.

#endif
