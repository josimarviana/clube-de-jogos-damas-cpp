// Testes do cap. 29: partidas de um torneio eliminatório (recursão).
#include "confere.h"
#include "torneio.h"
int main() {
    confere(partidas_eliminatorio(8) == 7, "normal: 8 inscritos, 7 partidas");
    confere(partidas_eliminatorio(5) == 4, "normal: 5 inscritos (com folga), 4 partidas");
    confere(partidas_eliminatorio(1) == 0, "limite: um inscrito já é o campeão");
    confere(partidas_eliminatorio(2) == 1, "limite: dois inscritos, a final");
    confere(partidas_eliminatorio(0) == -1 && partidas_eliminatorio(-3) == -1, "inválido: sem inscritos");
    return resumo();
}
