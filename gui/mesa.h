// mesa.h: o que um clique quer dizer. Não desenha nada e não conhece o raylib.
// Também não conhece as regras das damas: pergunta ao motor, pelo contrato de contracts/motor.h.
#ifndef MESA_H
#define MESA_H

#include "motor.h"
#include <string>
#include <vector>

// O seu motor pode ter uma função com o mesmo nome de uma daqui. No espaço de nomes tela, as duas
// convivem, como a string e a std::string.
namespace tela {

const int PESSOA = -1;                 // no lugar do nível, quando quem joga é gente
const double PAUSA = 0.7;              // segundos que o computador espera antes de jogar

struct Mesa {
    Partida partida;
    std::vector<int> caminho;          // as casas já clicadas: a da peça e as da cadeia, em ordem
    int nivel_das_pretas = PESSOA;     // PESSOA, 0 (sorteia) ou 1 (escolhe)
    double hora_de_jogar = -1;         // quando o computador joga; -1 se não é a vez dele
    std::string recado;                // uma frase para quem está jogando
};

Mesa nova_mesa(int nivel_das_pretas);

// A casa (1 a 32) no ponto x, y do tabuleiro, medido em pixels a partir do canto de cima à esquerda.
// lado: o tamanho de uma casa. virado: as pretas estão embaixo. 0 se é casa clara ou fora.
int casa_no_ponto(int x, int y, int lado, bool virado);

// Escolhe a peça, continua a cadeia ou joga. Fora de hora, não muda nada.
void clicar(Mesa& mesa, int casa);

bool contem(const std::vector<int>& casas, int casa);
std::vector<int> casas_do_lance(const Lance& lance);        // origem, paradas e destino, em ordem
std::vector<int> proximas_casas(const Mesa& mesa);          // aonde a peça escolhida pode ir agora
std::vector<int> pecas_que_tomam(const Mesa& mesa);         // vazio se não há captura
bool vez_do_computador(const Mesa& mesa);

// Chamada em todo quadro, com a hora em segundos. O computador joga quando a pausa acaba.
void passar_o_tempo(Mesa& mesa, double agora);

void voltar(Mesa& mesa);               // desfaz até a vez voltar a ser de uma pessoa
void pedir_empate(Mesa& mesa);         // o computador só aceita se não estiver na frente

}  // namespace tela

#endif
