// Testes do cap. 28: a ordem da tabela, a seleção, a inserção e a tabela do torneio.
#include "confere.h"
#include "torneio.h"
#include <algorithm>
#include <chrono>
using Lista = std::vector<Inscrito>;

Inscrito ins(std::string nome, int pontos, int vitorias, int partidas) {
    Inscrito i;
    i.nome = nome; i.pontos = pontos; i.vitorias = vitorias; i.partidas = partidas;
    return i;
}

bool iguais(const Lista& a, const Lista& b) {
    if (a.size() != b.size()) return false;
    for (int i = 0; i < (int)a.size(); i++) {
        if (a[i].nome != b[i].nome || a[i].pontos != b[i].pontos || a[i].vitorias != b[i].vitorias
            || a[i].partidas != b[i].partidas) return false;
    }
    return true;
}

// n pessoas já na ordem da tabela, com empates de pontos e de vitórias pelo caminho.
Lista em_ordem(int n) {
    Lista lista;
    for (int i = 0; i < n; i++) {
        int faixa = (n - 1 - i) / 6;                 // seis pessoas com os mesmos pontos
        lista.push_back(ins(std::to_string(1000000 + i), 4 * faixa, 1 - (i % 6 >= 3 ? 1 : 0), 3));
    }
    std::sort(lista.begin(), lista.end(), [](const Inscrito& a, const Inscrito& b) {
        if (a.pontos != b.pontos) return a.pontos > b.pontos;
        if (a.vitorias != b.vitorias) return a.vitorias > b.vitorias;
        return a.nome < b.nome;
    });
    return lista;
}

Lista embaralhada(const Lista& lista) {              // sempre do mesmo jeito
    Lista outra = lista;
    unsigned x = 28;
    for (int i = (int)outra.size() - 1; i > 0; i--) {
        x = x * 1103515245u + 12345u;
        std::swap(outra[i], outra[(x >> 16) % (i + 1)]);
    }
    return outra;
}

using Funcao = void (*)(Lista&);

void conferir_ordenacao(const std::string& nome, Funcao ordenar) {
    std::cout << nome << "\n";
    const Lista certa = {ins("Carla", 4, 2, 2), ins("Elisa", 2, 1, 2), ins("Fernanda", 2, 1, 1), ins("Ana", 2, 0, 2),
                         ins("Bruno", 1, 0, 2)};
    std::vector<int> posicoes = {0, 1, 2, 3, 4};
    bool todas = true;
    do {
        Lista lista;
        for (int p : posicoes) lista.push_back(certa[p]);
        ordenar(lista);
        todas = todas && iguais(lista, certa);
    } while (std::next_permutation(posicoes.begin(), posicoes.end()));
    confere(todas, "cinco pessoas, nas 120 ordens de chegada");

    bool tamanhos = true;
    for (int n = 0; n <= 40; n++) {
        Lista lista = embaralhada(em_ordem(n));
        ordenar(lista);
        tamanhos = tamanhos && iguais(lista, em_ordem(n));
    }
    confere(tamanhos, "listas de 0 a 40 pessoas, com empates");

    Lista ao_contrario = em_ordem(25);
    std::reverse(ao_contrario.begin(), ao_contrario.end());
    ordenar(ao_contrario);
    confere(iguais(ao_contrario, em_ordem(25)), "a lista que chega ao contrário");

    Lista repetida(5, ins("Ana", 2, 1, 1));
    ordenar(repetida);
    confere(iguais(repetida, Lista(5, ins("Ana", 2, 1, 1))), "cinco linhas iguais continuam cinco");
}

double segundos_desde(std::chrono::steady_clock::time_point inicio) {
    return std::chrono::duration<double>(std::chrono::steady_clock::now() - inicio).count();
}

int main() {
    std::cout << "quem vem antes\n";
    confere(vem_antes(ins("Zeca", 3, 0, 3), ins("Ana", 2, 1, 3)), "mais pontos vem antes, mesmo com menos vitórias");
    confere(!vem_antes(ins("Ana", 2, 1, 3), ins("Zeca", 3, 0, 3)), "e o contrário é falso");
    confere(vem_antes(ins("Zeca", 2, 1, 2), ins("Ana", 2, 0, 2)), "mesmos pontos: mais vitórias vem antes");
    confere(!vem_antes(ins("Ana", 2, 0, 2), ins("Zeca", 2, 1, 2)), "e o contrário é falso");
    confere(vem_antes(ins("Carla", 2, 1, 1), ins("Elisa", 2, 1, 1)) && !vem_antes(ins("Elisa", 2, 1, 1), ins("Carla", 2, 1, 1)),
            "pontos e vitórias iguais: vale a ordem alfabética");
    confere(!vem_antes(ins("Fernanda", 0, 0, 0), ins("Dani", 0, 0, 1)) && vem_antes(ins("Dani", 0, 0, 1), ins("Fernanda", 0, 0, 0)),
            "o número de partidas não conta");
    confere(!vem_antes(ins("Ana", 2, 1, 1), ins("Ana", 2, 1, 1)), "inválido: ninguém vem antes de si mesmo");
    Lista grupo;
    for (int p = 0; p < 4; p++)
        for (int v = 0; v < 3; v++)
            for (std::string nome : {"Ana", "Davi", "Zeca"}) grupo.push_back(ins(nome, p, v, 3));
    bool um_so = true;
    for (int i = 0; i < (int)grupo.size(); i++)
        for (int j = 0; j < (int)grupo.size(); j++)
            if (i != j) um_so = um_so && vem_antes(grupo[i], grupo[j]) != vem_antes(grupo[j], grupo[i]);
    confere(um_so, "de duas pessoas diferentes, sempre uma só vem antes (36 pessoas, todos os pares)");

    conferir_ordenacao("por seleção", ordenar_por_selecao);
    conferir_ordenacao("por inserção", ordenar_por_insercao);
    Lista grande = em_ordem(30000);
    auto inicio = std::chrono::steady_clock::now();
    ordenar_por_insercao(grande);
    confere(iguais(grande, em_ordem(30000)) && segundos_desde(inicio) < 1.5, "30.000 pessoas que já estavam em ordem: sai na hora");

    std::cout << "a tabela\n";
    Lista v = {ins("Davi", 4, 2, 3), ins("Ana", 6, 3, 3), ins("Carla", 4, 1, 3), ins("Bruno", 4, 2, 3)};
    const Lista antes = v;
    Lista t = tabela(v);
    confere(t.size() == 4 && t[0].nome == "Ana", "normal: mais pontos fica em primeiro");
    confere(t.size() == 4 && t[1].nome == "Bruno" && t[2].nome == "Davi", "limite: pontos e vitórias iguais, vale a ordem alfabética");
    confere(t.size() == 4 && t[3].nome == "Carla", "normal: mesmos pontos, menos vitórias fica atrás");
    confere(iguais(v, antes), "a lista original não muda");
    confere(tabela({}).empty(), "limite: torneio sem inscritos");
    Lista chegada = {ins("Elisa", 2, 1, 1), ins("Davi", 0, 0, 1), ins("Carla", 2, 1, 1), ins("Dani", 0, 0, 1),
                     ins("Ana", 1, 0, 1), ins("Bruno", 1, 0, 1), ins("Fernanda", 0, 0, 0)};
    Lista outra = chegada;
    std::reverse(outra.begin(), outra.end());
    Lista esperada = {ins("Carla", 2, 1, 1), ins("Elisa", 2, 1, 1), ins("Ana", 1, 0, 1), ins("Bruno", 1, 0, 1),
                      ins("Dani", 0, 0, 1), ins("Davi", 0, 0, 1), ins("Fernanda", 0, 0, 0)};
    confere(iguais(tabela(chegada), esperada) && iguais(tabela(outra), esperada), "a primeira rodada: a mesma tabela, em qualquer ordem de chegada");
    confere(tabela(Lista(1000, ins("Ana", 2, 1, 1))).size() == 1000, "mil linhas iguais não derrubam o programa");
    Lista muitos = embaralhada(em_ordem(60000));
    inicio = std::chrono::steady_clock::now();
    t = tabela(muitos);
    double levou = segundos_desde(inicio);
    confere(iguais(t, em_ordem(60000)) && levou < 2, "60.000 inscritos fora de ordem, em menos de dois segundos");
    return resumo();
}
