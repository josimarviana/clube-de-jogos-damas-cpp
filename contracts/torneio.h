// torneio.h: as funções do torneio do clube (caps. 27 a 29 do livro 1).
#ifndef TORNEIO_H
#define TORNEIO_H

#include <string>
#include <vector>

struct Inscrito {
    std::string nome;
    int pontos = 0;     // vitória 2, empate 1, derrota 0
    int vitorias = 0;
    int partidas = 0;
};

// Cap. 27: busca binária numa lista de nomes em ordem alfabética. Devolve a posição ou -1.
int buscar_inscrito(const std::vector<std::string>& nomes_em_ordem, const std::string& nome);

// Cap. 28: critério da tabela: mais pontos; no empate, mais vitórias; depois, ordem alfabética.
bool vem_antes(const Inscrito& a, const Inscrito& b);
std::vector<Inscrito> tabela(const std::vector<Inscrito>& inscritos);   // devolve uma cópia ordenada

// Cap. 29: quantas partidas tem um torneio eliminatório com n inscritos (recursão). -1 se n < 1.
int partidas_eliminatorio(int inscritos);

#endif
