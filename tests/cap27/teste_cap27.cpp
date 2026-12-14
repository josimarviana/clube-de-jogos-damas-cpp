// Testes do cap. 27: buscar um inscrito pelo nome (busca binária).
#include "confere.h"
#include "torneio.h"
int main() {
    std::vector<std::string> nomes = {"Ana", "Bruno", "Carla", "Davi", "Elisa"};
    confere(buscar_inscrito(nomes, "Carla") == 2, "normal: Carla está na posição 2");
    confere(buscar_inscrito(nomes, "Ana") == 0 && buscar_inscrito(nomes, "Elisa") == 4, "limite: o primeiro e o último");
    confere(buscar_inscrito(nomes, "Zeca") == -1 && buscar_inscrito(nomes, "Aaron") == -1, "inválido: nomes que não estão na lista");
    confere(buscar_inscrito({}, "Ana") == -1, "limite: lista vazia");
    confere(buscar_inscrito({"Ana"}, "Ana") == 0, "limite: lista com um nome só");
    return resumo();
}
