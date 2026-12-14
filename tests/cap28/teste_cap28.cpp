// Testes do cap. 28: a tabela do torneio.
#include "confere.h"
#include "torneio.h"
Inscrito ins(std::string nome, int pontos, int vitorias, int partidas) {
    Inscrito i;
    i.nome = nome; i.pontos = pontos; i.vitorias = vitorias; i.partidas = partidas;
    return i;
}
int main() {
    std::vector<Inscrito> v = {ins("Davi", 4, 2, 3), ins("Ana", 6, 3, 3), ins("Carla", 4, 1, 3), ins("Bruno", 4, 2, 3)};
    std::vector<Inscrito> t = tabela(v);
    confere(t.size() == 4 && t[0].nome == "Ana", "normal: mais pontos fica em primeiro");
    confere(t[1].nome == "Bruno" && t[2].nome == "Davi", "limite: pontos e vitórias iguais, vale a ordem alfabética");
    confere(t[3].nome == "Carla", "normal: mesmos pontos, menos vitórias fica atrás");
    confere(v[0].nome == "Davi", "a lista original não muda");
    confere(tabela({}).empty(), "limite: torneio sem inscritos");
    confere(!vem_antes(v[0], v[0]), "inválido: ninguém vem antes de si mesmo");
    return resumo();
}
