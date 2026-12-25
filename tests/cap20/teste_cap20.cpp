// Testes do cap. 20: a lista dos lances que valem e o computador que sorteia.
#include "confere.h"
#include "posicao.h"
#include <fstream>

typedef std::vector<std::string> Textos;

// Este lance está na lista? Compara o texto.
bool tem(const std::vector<Lance>& lista, const std::string& texto) {
    for (const Lance& x : lista) {
        if (para_texto(x) == texto) return true;
    }
    return false;
}

// Os textos de n sorteios seguidos na mesma posição.
Textos sorteios(const Partida& p, int n) {
    Textos t;
    for (int i = 0; i < n; i++) t.push_back(para_texto(lance_do_computador(p, 0)));
    return t;
}

int main() {
    // a lista
    Partida p = nova_partida();
    confere(legais_em_texto(p) == Textos{"21-17", "22-17", "22-18", "23-18", "23-19", "24-19", "24-20"},
            "lista: os 7 lances das brancas na abertura");
    Partida q = p;
    jogar(q, lance("22-18"));
    confere(legais_em_texto(q) == Textos{"10-14", "10-15", "11-15", "11-16", "12-16", "9-13", "9-14"},
            "lista: depois de 22-18, os 7 das pretas");
    Partida canto = posicao(BRANCAS, {{4, DAMA_BRANCA}, {11, PEAO_BRANCO}, {32, PEAO_PRETO}});
    confere(legais_em_texto(canto) == Textos{"11-7", "11-8", "4-8"}, "lista: a dama desce, o peão só sobe");
    Partida primeira = posicao(PRETAS, {{1, PEAO_PRETO}, {30, PEAO_BRANCO}});
    confere(legais_em_texto(primeira) == Textos{"1-5", "1-6"}, "lista: a origem 1 entra");
    Partida ultima = posicao(BRANCAS, {{32, PEAO_BRANCO}, {1, PEAO_PRETO}});
    confere(legais_em_texto(ultima) == Textos{"32-27", "32-28"}, "lista: a origem 32 entra");
    Partida chega = posicao(PRETAS, {{28, PEAO_PRETO}, {1, PEAO_BRANCO}});
    confere(legais_em_texto(chega) == Textos{"28-32"}, "lista: o destino 32 entra");
    confere(lances_legais(posicao(BRANCAS, {{1, PEAO_PRETO}})).empty(), "lista: sem peças, vazia");
    confere(lances_legais(posicao(PRETAS, {{20, PEAO_PRETO}, {24, PEAO_BRANCO}, {27, PEAO_BRANCO}})).empty(),
            "lista: com a única peça presa, vazia");

    // a captura na lista
    Partida toma = posicao(BRANCAS, {{21, PEAO_BRANCO}, {17, PEAO_PRETO}});
    std::vector<Lance> lista = lances_legais(toma);
    confere(lista.size() == 1 && lista[0].origem == 21 && lista[0].destino == 14, "captura: 21 toma e cai na 14");
    confere(lista.size() == 1 && lista[0].capturadas == std::vector<int>{17}, "captura: a ficha diz que tomou a 17");
    Partida duas = posicao(BRANCAS, {{22, PEAO_BRANCO}, {17, PEAO_PRETO}, {18, PEAO_PRETO}});
    std::vector<Lance> escolhas = lances_legais(duas);
    confere(escolhas.size() == 2 && tem(escolhas, "22x13") && tem(escolhas, "22x15"), "captura: as duas escolhas entram");
    confere(escolhas.size() == 2 && escolhas[0].capturadas.size() == 1 && escolhas[1].capturadas.size() == 1
                && escolhas[0].capturadas != escolhas[1].capturadas, "captura: cada ficha com a sua peça tomada");
    std::vector<Lance> abertura = lances_legais(p);
    bool limpas = abertura.size() == 7;
    for (const Lance& x : abertura) limpas = limpas && x.capturadas.empty() && x.paradas.empty();
    confere(limpas, "captura: lance simples não traz capturadas");

    // procurar na lista
    bool todos = abertura.size() == 7;
    for (const Lance& x : abertura) {
        Partida copia = p;
        todos = todos && eh_legal(p, x) && jogar(copia, x);
    }
    confere(todos, "procura: todo lance da lista é legal e a jogar aceita");
    confere(eh_legal(toma, lance("21x14")), "procura: acha a captura mesmo sem as capturadas preenchidas");
    confere(!eh_legal(p, lance("22-26")) && !eh_legal(p, lance("22-14")) && !eh_legal(p, Lance()),
            "procura: o que não está na lista não vale");
    confere(!eh_legal(p, lance("22x11x18")), "procura: com uma parada a mais, é outro lance");

    // o texto
    confere(!abertura.empty() && para_texto(lance("22-18")) == "22-18", "texto: lance simples com -");
    confere(lista.size() == 1 && para_texto(lista[0]) == "21x14", "texto: captura com x");
    Lance cadeia;
    cadeia.origem = 27;
    cadeia.paradas = {18};
    cadeia.destino = 9;
    cadeia.capturadas = {23, 14};
    confere(para_texto(cadeia) == "27x18x9", "texto: a cadeia mostra a parada");

    // o computador
    semear(2026);
    Textos sorteados = sorteios(p, 200);
    bool legais = true;
    for (const std::string& t : sorteados) legais = legais && tem(abertura, t);
    confere(legais, "computador: 200 sorteios, todos da lista");
    bool cada_um = abertura.size() == 7;
    for (const Lance& x : abertura) {
        cada_um = cada_um && std::count(sorteados.begin(), sorteados.end(), para_texto(x)) > 0;
    }
    confere(cada_um, "computador: em 200 sorteios, cada um dos 7 saiu");
    semear(2026);
    confere(!abertura.empty() && sorteios(p, 200) == sorteados, "computador: mesma semente, mesma sequência");
    semear(7);
    confere(sorteios(p, 200) != sorteados, "computador: outra semente, outra sequência");
    confere(lance_do_computador(posicao(BRANCAS, {{1, PEAO_PRETO}}), 0).origem == 0,
            "computador: sem lance, devolve origem 0");
    Partida igual = p;
    lance_do_computador(igual, 0);
    confere(!abertura.empty() && igual.tabuleiro == p.tabuleiro && igual.vez == p.vez && igual.historico.empty(),
            "computador: não mexe na partida");

    // partidas inteiras
    std::ifstream arquivo("../examples/partidas/mesa-1.txt");
    std::string texto;
    Partida mesa = nova_partida();
    int achados = 0;
    while (arquivo >> texto) {
        if (tem(lances_legais(mesa), texto) && jogar(mesa, lance(texto))) achados++;
    }
    confere(achados == 39 && lances_legais(mesa).empty(), "mesa 1: os 39 lances estavam na lista, e no fim ela é vazia");
    semear(1);
    Partida treino = nova_partida();
    bool certa = true;
    int jogados = 0;
    while (certa && jogados < 60 && situacao(treino) == EM_ANDAMENTO) {
        certa = jogar(treino, lance_do_computador(treino, 0));
        if (certa) jogados++;
    }
    confere(certa && jogados >= 20, "treino: o computador joga pelos dois lados sem lance recusado");
    return resumo();
}
