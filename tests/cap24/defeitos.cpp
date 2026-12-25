// defeitos.cpp: motores errados de propósito, para testar os SEUS testes do cap. 24.
// O seu motor é compilado com outros nomes (veja extra.sh). Aqui ficam a lances_legais, a eh_legal e a
// jogar que os seus testes chamam: elas usam as suas e estragam a resposta. A variável DEFEITO escolhe como.
#include "motor.h"
#include <cstdlib>
using namespace std;

vector<Lance> lances_legais_do_aluno(const Partida& p);
bool jogar_do_aluno(Partida& p, const Lance& lance);

int defeito() {
    const char* escolhido = getenv("DEFEITO");
    return escolhido == nullptr ? 0 : atoi(escolhido);
}

bool e_dama(char peca) {
    return peca == DAMA_BRANCA || peca == DAMA_PRETA;
}

char peca_na(const Partida& p, int casa) {
    int l = 0, c = 0;
    casa_para_linha_coluna(casa, l, c);
    return peca_em(p, l, c);
}

// Os passos de uma casa só, como se nenhuma captura obrigasse.
vector<Lance> passos(const Partida& p) {
    vector<Lance> lista;
    for (int origem = 1; origem <= CASAS; origem++) {
        char peca = peca_na(p, origem);
        bool minha = p.vez == BRANCAS ? (peca == PEAO_BRANCO || peca == DAMA_BRANCA)
                                      : (peca == PEAO_PRETO || peca == DAMA_PRETA);
        if (!minha) continue;
        int l = 0, c = 0;
        casa_para_linha_coluna(origem, l, c);
        for (int dl : {-1, 1}) {
            if (!e_dama(peca) && dl != (p.vez == BRANCAS ? -1 : 1)) continue;
            for (int dc : {-1, 1}) {
                if (peca_em(p, l + dl, c + dc) != VAZIA) continue;
                Lance lance;
                lance.origem = origem;
                lance.destino = linha_coluna_para_casa(l + dl, c + dc);
                lista.push_back(lance);
            }
        }
    }
    return lista;
}

bool captura_para_tras(const Partida& p, const Lance& lance) {
    int lo = 0, co = 0, ld = 0, cd = 0;
    casa_para_linha_coluna(lance.origem, lo, co);
    casa_para_linha_coluna(lance.destino, ld, cd);
    return !e_dama(peca_na(p, lance.origem)) && (p.vez == BRANCAS ? ld > lo : ld < lo);
}

vector<Lance> lances_legais(const Partida& p) {
    vector<Lance> lista = lances_legais_do_aluno(p);
    if (p.empate_combinado) return lista;
    bool obriga = !lista.empty() && !lista[0].capturadas.empty();
    vector<Lance> soltos = passos(p);
    switch (defeito()) {
        case 1:                                              // a regra ainda não existe
            if (obriga) lista.insert(lista.end(), soltos.begin(), soltos.end());
            break;
        case 2:                                              // só a última captura achada vale
            if (obriga) lista = {lista.back()};
            break;
        case 3:                                              // só a peça que captura fica presa à regra
            if (obriga) {
                vector<Lance> capturas = lista;
                for (const Lance& passo : soltos) {
                    bool captura = false;
                    for (const Lance& x : capturas) captura = captura || x.origem == passo.origem;
                    if (!captura) lista.push_back(passo);
                }
            }
            break;
        case 4:                                              // sem captura, ninguém joga
            if (!obriga) lista.clear();
            break;
        case 5:                                              // só as brancas são obrigadas
            if (obriga && p.vez == PRETAS) lista.insert(lista.end(), soltos.begin(), soltos.end());
            break;
        case 6: {                                            // a captura para trás não obriga
            bool frente = false;
            for (const Lance& x : lista) frente = frente || !captura_para_tras(p, x);
            if (obriga && !frente) lista.insert(lista.end(), soltos.begin(), soltos.end());
            break;
        }
        case 7: {                                            // a captura do adversário também obriga
            Partida outro = p;
            outro.vez = p.vez == BRANCAS ? PRETAS : BRANCAS;
            vector<Lance> dele = lances_legais_do_aluno(outro);
            if (!obriga && !dele.empty() && !dele[0].capturadas.empty()) lista.clear();
            break;
        }
        default:
            break;
    }
    return lista;
}

bool esta_em(const vector<Lance>& lista, const Lance& lance) {
    for (const Lance& x : lista) {
        if (x.origem == lance.origem && x.destino == lance.destino && x.paradas == lance.paradas) return true;
    }
    return false;
}

bool eh_legal(const Partida& p, const Lance& lance) {
    return esta_em(lances_legais(p), lance);
}

bool jogar(Partida& p, const Lance& lance) {
    bool vale = eh_legal(p, lance);
    if (defeito() == 8) vale = vale || esta_em(passos(p), lance);   // a jogar não pergunta à lista
    if (!vale) return false;
    if (jogar_do_aluno(p, lance)) return true;
    int lo = 0, co = 0, ld = 0, cd = 0;                             // um passo que o motor certo recusaria
    casa_para_linha_coluna(lance.origem, lo, co);
    casa_para_linha_coluna(lance.destino, ld, cd);
    p.antes.push_back(p.tabuleiro);
    p.historico.push_back(lance);
    p.tabuleiro[ld][cd] = p.tabuleiro[lo][co];
    p.tabuleiro[lo][co] = VAZIA;
    p.vez = p.vez == BRANCAS ? PRETAS : BRANCAS;
    return true;
}
