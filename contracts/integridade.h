// integridade.h: a partida ainda faz sentido? (cap. 32)
// O struct Partida deixa qualquer linha do programa mudar qualquer campo. Estas funções não impedem
// isso: elas descobrem depois. Quem quiser saber tem de se lembrar de perguntar.
#ifndef INTEGRIDADE_H
#define INTEGRIDADE_H

#include "motor.h"
#include <string>

enum Defeito {
    SEM_DEFEITO,
    TABULEIRO_TORTO,      // não são 8 linhas de 8 colunas
    PECA_DESCONHECIDA,    // uma letra que não é '.', 'b', 'p', 'B' nem 'P'
    PECA_NA_CASA_CLARA,   // nas damas, todas as peças moram nas casas escuras
    VEZ_DESCONHECIDA,     // a vez não é BRANCAS nem PRETAS
    HISTORICO_NAO_BATE    // jogar o histórico de novo, desde o começo, não chega a esta partida
};

// O que a conferência achou. A linha e a coluna, contadas do zero, só valem
// na PECA_DESCONHECIDA e na PECA_NA_CASA_CLARA; nos outros, ficam em -1.
struct Achado {
    Defeito defeito = SEM_DEFEITO;
    int linha = -1;
    int coluna = -1;
};

// Confere na ordem do enum e para no primeiro defeito. Dentro do tabuleiro, da linha 0 para a 7 e
// da coluna 0 para a 7; em cada casa, primeiro a letra e depois a cor da casa.
// O histórico: volta ao primeiro tabuleiro guardado em antes (sem lances, é o próprio tabuleiro) e
// joga tudo outra vez. O tabuleiro, a vez e os tabuleiros de antes têm de sair iguais.
// O empate combinado não entra na conta. Nunca muda a partida.
Achado conferir_partida(const Partida& p);

// Uma frase para quem vai consertar. Vazia para SEM_DEFEITO.
std::string explicar_defeito(const Achado& achado);

#endif
