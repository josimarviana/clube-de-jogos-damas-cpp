// Testes do cap. 27: a lista de inscritos (em ordem), a busca binária, a inscrição e a mesa.
#include "confere.h"
#include "torneio.h"
#include <algorithm>
#include <chrono>
using Nomes = std::vector<std::string>;

// n nomes do mesmo tamanho, em ordem, de dois em dois: "1000000", "1000002"... Sobra lugar entre eles.
Nomes lista_de(int n) {
    Nomes nomes;
    for (int i = 0; i < n; i++) nomes.push_back(std::to_string(1000000 + 2 * i));
    return nomes;
}

int main() {
    const Nomes clube = {"Ana", "Bruno", "Carla", "Dani", "Davi", "Elisa", "Fernanda"};
    const Nomes do_bruno = {"Ana", "Bruno", "Dani", "Davi", "Elisa", "Fernanda", "Carla"};

    std::cout << "a ordem\n";
    confere(fora_de_ordem(clube) == -1, "a lista do clube está em ordem");
    confere(fora_de_ordem(do_bruno) == 6, "na lista do Bruno, a Carla está fora do lugar, na posição 6");
    confere(fora_de_ordem({"Bruno", "Ana", "Carla"}) == 1, "os dois primeiros trocados: posição 1");
    confere(fora_de_ordem({"Ana", "Carla", "Bruno", "Aaron"}) == 2, "com dois fora do lugar, a posição do primeiro");
    confere(fora_de_ordem({"Ana", "Bruno", "Bruno"}) == 2, "um nome repetido também não está em ordem");
    confere(fora_de_ordem({}) == -1 && fora_de_ordem({"Ana"}) == -1, "lista vazia e lista de um nome estão em ordem");

    std::cout << "buscar\n";
    confere(buscar_inscrito(clube, "Carla") == 2, "a Carla está na posição 2");
    confere(buscar_inscrito(clube, "Ana") == 0, "a primeira da lista");
    confere(buscar_inscrito(clube, "Fernanda") == 6, "o último da lista");
    confere(buscar_inscrito(clube, "Aaron") == -1, "um nome que viria antes de todos");
    confere(buscar_inscrito(clube, "Zeca") == -1, "um nome que viria depois de todos");
    confere(buscar_inscrito(clube, "Caio") == -1 && buscar_inscrito(clube, "Dan") == -1, "nomes que cairiam no meio da lista");
    confere(buscar_inscrito({}, "Ana") == -1, "lista vazia");
    confere(buscar_inscrito({"Ana"}, "Ana") == 0 && buscar_inscrito({"Ana"}, "Zeca") == -1, "lista com um nome só");
    bool todos = true, nenhum = true;
    for (int n = 0; n <= 40; n++) {
        Nomes nomes = lista_de(n);
        for (int i = 0; i < n; i++) todos = todos && buscar_inscrito(nomes, nomes[i]) == i;
        for (int i = 0; i <= n; i++) nenhum = nenhum && buscar_inscrito(nomes, std::to_string(999999 + 2 * i)) == -1;
    }
    confere(todos, "acha todos os nomes, em todas as listas de 0 a 40");
    confere(nenhum, "não acha os que faltam, em todos os lugares das mesmas listas");

    {
        const Nomes grande = lista_de(200000);
        auto inicio = std::chrono::steady_clock::now();
        auto segundos = [&] { return std::chrono::duration<double>(std::chrono::steady_clock::now() - inicio).count(); };
        bool certo = true;
        int feitas = 0;
        while (feitas < 20000 && segundos() < 3) {
            int i = feitas * 9973 % 200000;
            certo = certo && buscar_inscrito(grande, grande[i]) == i;
            feitas++;
        }
        confere(certo && feitas == 20000, "20.000 buscas em 200.000 nomes, em menos de 3 segundos (um por um não dá)");
    }

    std::cout << "inscrever\n";
    {
        Nomes nomes = {"Ana", "Bruno", "Dani", "Davi", "Elisa", "Fernanda"};
        confere(inscrever(nomes, "Carla") && nomes == clube, "a Carla entra entre o Bruno e a Dani");
        confere(inscrever(nomes, "Aaron") && nomes.size() == 8 && nomes[0] == "Aaron", "quem vem antes de todos entra no começo");
        confere(inscrever(nomes, "Zeca") && nomes.size() == 9 && nomes[8] == "Zeca", "quem vem depois de todos entra no fim");
        Nomes antes = nomes;
        bool recusou = true;
        for (const std::string& nome : antes) recusou = recusou && !inscrever(nomes, nome) && nomes == antes;
        confere(recusou, "quem já está na lista não entra de novo, do primeiro ao último, e nada muda");
        confere(!inscrever(nomes, "") && nomes == antes, "nome vazio não entra, e nada muda");
    }
    {
        Nomes nomes;
        confere(inscrever(nomes, "Ana") && nomes == Nomes{"Ana"}, "a primeira inscrição, na lista vazia");
    }
    {
        Nomes nomes, certos;
        bool ok = true;
        for (int i = 0; i < 101; i++) {
            std::string nome = std::to_string(1000 + i * 37 % 101);
            certos.push_back(nome);
            std::sort(certos.begin(), certos.end());
            ok = ok && inscrever(nomes, nome) && nomes == certos;
        }
        confere(ok, "101 inscrições fora de ordem, e a lista fica em ordem depois de cada uma");
    }

    std::cout << "a mesa\n";
    confere(mesa_de(clube, "Ana") == 1 && mesa_de(clube, "Bruno") == 1, "a Ana e o Bruno, na mesa 1");
    confere(mesa_de(clube, "Carla") == 2 && mesa_de(clube, "Dani") == 2, "a Carla e a Dani, na mesa 2");
    confere(mesa_de(clube, "Fernanda") == FOLGA, "com sete inscritos, a Fernanda folga");
    confere(mesa_de({"Ana", "Bruno", "Dani", "Davi", "Elisa", "Fernanda"}, "Fernanda") == 3, "com seis, a Fernanda joga na mesa 3");
    confere(mesa_de(clube, "Zeca") == NAO_INSCRITO, "quem não está na lista não tem mesa");
    confere(mesa_de({"Ana"}, "Ana") == FOLGA && mesa_de({}, "Ana") == NAO_INSCRITO, "uma pessoa só folga; na lista vazia, ninguém tem mesa");
    return resumo();
}
