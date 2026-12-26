// Testes do cap. 29: o torneio eliminatório (recursão).
#include "confere.h"
#include "torneio.h"
#include <climits>
#include <string>
#include <vector>

struct Conta {
    int partidas = 0;
    int rodadas = 0;
    int folgas = 0;
};

// Joga o torneio de verdade, com uma lista de pessoas: em cada rodada, quem está nas posições ímpares sai.
Conta jogar_torneio(int inscritos) {
    std::vector<int> pessoas(inscritos);
    Conta c;
    while (pessoas.size() > 1) {
        std::vector<int> ficam;
        c.rodadas++;
        for (int i = 0; i < (int)pessoas.size(); i += 2) {
            ficam.push_back(pessoas[i]);
            if (i + 1 < (int)pessoas.size()) {
                c.partidas++;
            } else {
                c.folgas++;
            }
        }
        pessoas = ficam;
    }
    return c;
}

int main() {
    confere(partidas_eliminatorio(8) == 7, "partidas, normal: 8 inscritos, 7 partidas");
    confere(partidas_eliminatorio(7) == 6, "partidas, normal: 7 inscritos, 6 partidas (3 + 2 + 1)");
    confere(partidas_eliminatorio(5) == 4, "partidas, normal: 5 inscritos, 4 partidas; quem folga continua no torneio");
    confere(partidas_eliminatorio(40) == 39, "partidas, normal: 40 inscritos, 39 partidas");
    confere(partidas_eliminatorio(2) == 1, "partidas, limite: dois inscritos, só a final");
    confere(partidas_eliminatorio(1) == 0, "partidas, limite: um inscrito já é o campeão");
    confere(partidas_eliminatorio(0) == -1 && partidas_eliminatorio(-3) == -1 && partidas_eliminatorio(INT_MIN) == -1,
            "partidas, inválido: sem inscritos");

    confere(rodadas_eliminatorio(8) == 3, "rodadas, normal: 8 inscritos, 3 rodadas");
    confere(rodadas_eliminatorio(9) == 4, "rodadas, normal: 9 inscritos, 4 rodadas; um a mais, uma rodada a mais");
    confere(rodadas_eliminatorio(7) == 3, "rodadas, normal: 7 inscritos, 3 rodadas");
    confere(rodadas_eliminatorio(2) == 1, "rodadas, limite: dois inscritos, uma rodada");
    confere(rodadas_eliminatorio(1) == 0, "rodadas, limite: um inscrito, nenhuma rodada");
    confere(rodadas_eliminatorio(0) == -1 && rodadas_eliminatorio(-3) == -1 && rodadas_eliminatorio(INT_MIN) == -1,
            "rodadas, inválido: sem inscritos");

    confere(folgas_eliminatorio(7) == 1, "folgas, normal: 7 inscritos, 1 folga");
    confere(folgas_eliminatorio(5) == 2, "folgas, normal: 5 inscritos, 2 folgas (na de 5 e na de 3)");
    confere(folgas_eliminatorio(40) == 2, "folgas, normal: 40 inscritos, 2 folgas, e nenhuma na primeira rodada");
    confere(folgas_eliminatorio(16) == 0, "folgas, limite: 16 inscritos, ninguém folga");
    confere(folgas_eliminatorio(1) == 0, "folgas, limite: um inscrito não folga, já é o campeão");
    confere(folgas_eliminatorio(0) == -1 && folgas_eliminatorio(-3) == -1 && folgas_eliminatorio(INT_MIN) == -1,
            "folgas, inválido: sem inscritos");

    int partidas_certas = 0;
    int rodadas_certas = 0;
    int folgas_certas = 0;
    const int ATE = 2000;
    for (int n = 1; n <= ATE; n++) {
        Conta c = jogar_torneio(n);
        partidas_certas += partidas_eliminatorio(n) == c.partidas;
        rodadas_certas += rodadas_eliminatorio(n) == c.rodadas;
        folgas_certas += folgas_eliminatorio(n) == c.folgas;
    }
    confere(partidas_certas == ATE, "partidas: igual ao torneio jogado, de 1 a 2000 inscritos");
    confere(rodadas_certas == ATE, "rodadas: igual ao torneio jogado, de 1 a 2000 inscritos");
    confere(folgas_certas == ATE, "folgas: igual ao torneio jogado, de 1 a 2000 inscritos");

    // o maior int: quem tira uma pessoa por chamada enche a pilha, e quem soma antes de dividir passa do limite
    confere(partidas_eliminatorio(INT_MAX) == INT_MAX - 1, "partidas, limite: o maior int");
    confere(rodadas_eliminatorio(INT_MAX) == 31, "rodadas, limite: o maior int, 31 rodadas");
    confere(folgas_eliminatorio(INT_MAX) == 1, "folgas, limite: o maior int, 1 folga");
    return resumo();
}
