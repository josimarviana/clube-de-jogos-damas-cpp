// conferir.h: por que um lance foi recusado, e como pedir de novo (cap. 23).
// Aqui só há declarações. As funções estão escritas uma vez, em student-engine/conferir.cpp.
#ifndef CONFERIR_H
#define CONFERIR_H

#include "motor.h"
#include <istream>
#include <string>

// O resultado da conferência. ACEITO é o zero, como o return 0 da main.
enum Recusa {
    ACEITO,
    NAO_E_LANCE,          // 22-x, 22, 22-18x9: não tem a forma de um lance
    CASA_NAO_EXISTE,      // 99-1: tem a forma, mas as casas vão de 1 a 32
    CASA_VAZIA,           // não há peça na casa de origem
    PECA_DO_OUTRO,        // a peça da origem é de quem não tem a vez
    SINAL_TROCADO,        // 22x18: o lance vale, mas se escreve com o outro sinal
    NAO_VALE              // o resto: a peça é sua, e o lance não está na lista dos legais
};

// Confere o texto de um lance, nesta ordem: forma, casas, origem, sinal e regra.
// ACEITO: lance recebe o lance legal da lista, pronto para a jogar.
// Qualquer outro resultado: diz o primeiro problema achado, e lance não muda.
// Nunca muda a partida, nunca escreve na tela e nunca derruba o programa.
Recusa conferir_lance(const Partida& p, const std::string& texto, Lance& lance);

// Uma frase para quem jogou: o que está errado e o que se espera. Vazia para ACEITO.
std::string explicar(Recusa recusa);

// Pergunta na tela e lê uma linha de entrada, até receber só um número de 0 a 9999.
// Devolve false, sem mudar numero, se a entrada acabar antes disso.
bool pedir_numero(std::istream& entrada, const std::string& pergunta, int& numero);

#endif
