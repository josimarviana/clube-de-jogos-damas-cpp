// avaliar.h: quanto vale uma posição, e o que um lance pode custar (cap. 31).
// Aqui só há declarações. As funções estão escritas uma vez, em student-engine/avaliar.cpp.
#ifndef AVALIAR_H
#define AVALIAR_H

#include "motor.h"

const int VALE_PEAO = 1;
const int VALE_DAMA = 3;
const int VALE_A_PARTIDA = 100;        // mais que todas as peças do tabuleiro juntas

// Quanto as peças de lado (BRANCAS ou PRETAS) valem a mais que as do outro.
// Negativo: valem a menos. Não olha de quem é a vez e não muda a partida.
int vantagem(const Partida& p, char lado);

// O que sobra para quem joga este lance, depois da resposta que mais o prejudica:
//   VALE_A_PARTIDA     o outro fica sem resposta: a partida acabou, e quem jogou venceu
//   -VALE_A_PARTIDA    o outro tem uma resposta que acaba com a partida
//   nos outros casos   a menor vantagem de quem jogou, entre todas as respostas
// O lance tem de estar na lances_legais(p). Não muda a partida.
int pior_caso(const Partida& p, const Lance& lance);

#endif
