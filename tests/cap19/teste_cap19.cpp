// Testes do cap. 19: as fichas Lance e Partida, e o histórico que a jogar guarda.
#include "confere.h"
#include "posicao.h"
#include <fstream>

// Joga os lances em ordem. Devolve false se algum foi recusado.
bool joga_todos(Partida& p, const std::vector<std::string>& textos) {
    for (int i = 0; i < (int)textos.size(); i++) {
        if (!jogar(p, lance(textos[i]))) return false;
    }
    return true;
}

// O lance número i do histórico tem estas casas e estas capturadas?
bool guardou(const Partida& p, int i, int origem, int destino, const std::vector<int>& capturadas) {
    if (i >= (int)p.historico.size()) return false;
    const Lance& x = p.historico[i];
    return x.origem == origem && x.destino == destino && x.paradas.empty() && x.capturadas == capturadas;
}

int main() {
    // as fichas novas
    Partida p = nova_partida();
    confere(p.tabuleiro.size() == 8 && p.tabuleiro[0].size() == 8, "ficha: tabuleiro 8 por 8");
    confere(contar(p, PEAO_BRANCO) == 12 && contar(p, PEAO_PRETO) == 12, "ficha: 12 peões de cada lado");
    confere(na_casa(p, 1) == PEAO_PRETO && na_casa(p, 32) == PEAO_BRANCO, "ficha: pretas em 1 a 12, brancas em 21 a 32");
    confere(na_casa(p, 13) == VAZIA && na_casa(p, 20) == VAZIA, "ficha: 13 a 20 vazias");
    Lance x;
    confere(x.origem == 0 && x.paradas.empty() && x.capturadas.empty(), "ficha: um Lance novo é vazio");
    int l = 0, c = 0;
    confere(!casa_para_linha_coluna(0, l, c), "ficha: a casa 0 não existe");
    confere(linha_coluna_para_casa(0, 0) == 0, "ficha: a casa (0, 0), a8, é clara");
    confere(p.historico.empty() && p.antes.empty(), "ficha: a partida nova não tem lances");

    // o lance simples
    std::vector<std::string> inicio = p.tabuleiro;
    confere(jogar(p, lance("22-18")) && p.historico.size() == 1, "simples: o lance aceito entra no histórico");
    confere(guardou(p, 0, 22, 18, {}), "simples: origem 22, destino 18, sem capturadas");
    confere(p.antes.size() == 1 && p.antes[0] == inicio, "simples: o tabuleiro de antes foi guardado");

    // a captura
    jogar(p, lance("11-15"));
    std::vector<std::string> antes_da_captura = p.tabuleiro;
    confere(jogar(p, lance("18x11")) && guardou(p, 2, 18, 11, {15}), "captura: a casa tomada é a 15");
    confere(p.antes.size() == 3 && p.antes[2] == antes_da_captura, "captura: no tabuleiro de antes, a peça ainda está lá");
    confere(guardou(p, 0, 22, 18, {}) && guardou(p, 1, 11, 15, {}), "captura: os lances anteriores continuam em ordem");
    jogar(p, lance("8x15"));
    confere(guardou(p, 3, 8, 15, {11}), "captura: as pretas também tomam, a da 11");
    Partida tras = posicao(BRANCAS, {{14, PEAO_BRANCO}, {18, PEAO_PRETO}, {2, PEAO_PRETO}});
    confere(jogar(tras, lance("14x23")) && guardou(tras, 0, 14, 23, {18}), "captura: para trás, a da 18");

    // quem manda é o tabuleiro
    Partida q = nova_partida();
    Lance mentira = lance("22-18");
    mentira.capturadas = {1, 2, 3};
    confere(jogar(q, mentira) && guardou(q, 0, 22, 18, {}), "pedido: capturadas inventadas não entram no histórico");
    jogar(q, lance("11-15"));
    Lance repetida = lance("18x11");
    repetida.capturadas = {15};
    confere(jogar(q, repetida) && guardou(q, 2, 18, 11, {15}), "pedido: a tomada aparece uma vez só");

    // a recusa
    Partida r = nova_partida();
    jogar(r, lance("22-18"));
    Partida copia = r;
    confere(!jogar(r, lance("18-14")) && r.historico.size() == 1 && r.antes.size() == 1, "recusa: fora da vez, nada é guardado");
    confere(!jogar(r, lance("11-18")) && r.historico.size() == 1 && r.antes.size() == 1, "recusa: destino errado, nada é guardado");
    confere(r.tabuleiro == copia.tabuleiro && r.vez == copia.vez, "recusa: o tabuleiro e a vez não mudam");

    // a cópia
    jogar(copia, lance("11-15"));
    confere(copia.historico.size() == 2 && r.historico.size() == 1, "cópia: jogar na cópia não mexe no original");

    // a partida inteira
    std::ifstream arquivo("../examples/partidas/mesa-1.txt");
    std::vector<std::string> textos;
    std::string texto;
    while (arquivo >> texto) textos.push_back(texto);
    Partida mesa = nova_partida();
    confere(textos.size() == 39 && joga_todos(mesa, textos) && mesa.historico.size() == 39, "mesa 1: 39 lances no histórico");
    int tomadas = 0;
    for (int i = 0; i < (int)mesa.historico.size(); i++) tomadas += mesa.historico[i].capturadas.size();
    confere(tomadas == 15, "mesa 1: 15 peças tomadas");
    Partida outra = nova_partida();
    bool repetiu = mesa.historico.size() == 39 && mesa.antes.size() == 39;
    for (int i = 0; repetiu && i < (int)mesa.historico.size(); i++) {
        repetiu = outra.tabuleiro == mesa.antes[i] && jogar(outra, mesa.historico[i]);
    }
    confere(repetiu && outra.tabuleiro == mesa.tabuleiro, "mesa 1: o histórico refaz a partida, tabuleiro por tabuleiro");
    return resumo();
}
