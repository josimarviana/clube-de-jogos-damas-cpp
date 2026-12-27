// revisao.cpp: uma pergunta de resposta conhecida para cada parte do motor.
#include "revisao.h"
#include "avaliar.h"
#include "motor.h"
using namespace std;

namespace tela {

struct Peca {
    int casa;
    char letra;
};

// Uma partida só com estas peças, e a vez das brancas. A linha e a coluna saem da conta do cap. 6,
// e não do motor, que pode ainda não saber fazê-la.
Partida partida_com(const vector<Peca>& pecas) {
    Partida p;
    p.tabuleiro = vector<string>(TAMANHO, string(TAMANHO, VAZIA));
    for (const Peca& peca : pecas) {
        int linha = (peca.casa - 1) / 4;
        int k = (peca.casa - 1) % 4;
        p.tabuleiro[linha][2 * k + 1 - linha % 2] = peca.letra;
    }
    return p;
}

// Há lances, e todos tomam esta quantidade de peças?
bool todos_tomam(const Partida& p, int quantas) {
    vector<Lance> lances = lances_legais(p);
    for (const Lance& lance : lances) {
        if ((int)lance.capturadas.size() != quantas) {
            return false;
        }
    }
    return !lances.empty();
}

bool sabe_guardar(Partida p) {
    vector<Lance> lances = lances_legais(p);
    return !lances.empty() && jogar(p, lances[0]) && p.historico.size() == 1 && p.antes.size() == 1;
}

bool sabe_desfazer(Partida p) {
    vector<string> antes = p.tabuleiro;
    vector<Lance> lances = lances_legais(p);
    return !lances.empty() && jogar(p, lances[0]) && desfazer(p) && p.tabuleiro == antes;
}

bool sabe_empatar(Partida p) {
    return combinar_empate(p) && situacao(p) == EMPATE;
}

void conferir(vector<Falta>& faltas, bool pronta, int capitulo, const string& funcao) {
    if (!pronta) {
        faltas.push_back({capitulo, funcao});
    }
}

vector<Falta> o_que_falta() {
    vector<Falta> faltas;
    int linha = 0;
    int coluna = 0;
    Partida inicio = partida_com({{22, PEAO_BRANCO}, {11, PEAO_PRETO}});
    Partida captura = partida_com({{22, PEAO_BRANCO}, {32, PEAO_BRANCO}, {18, PEAO_PRETO}});
    Partida cadeia = partida_com({{27, PEAO_BRANCO}, {23, PEAO_PRETO}, {15, PEAO_PRETO}});
    Partida bloqueio = partida_com({{11, PEAO_PRETO}});
    Partida avaliacao = partida_com({{22, DAMA_BRANCA}, {11, PEAO_PRETO}});

    conferir(faltas, casa_para_linha_coluna(22, linha, coluna) && linha == 5 && coluna == 2,
             15, "casa_para_linha_coluna");
    conferir(faltas, linha_coluna_para_casa(5, 2) == 22, 15, "linha_coluna_para_casa");
    conferir(faltas, nova_partida().tabuleiro.size() == 8, 15, "nova_partida");
    conferir(faltas, peca_em(inicio, 5, 2) == PEAO_BRANCO, 15, "peca_em");
    conferir(faltas, situacao(bloqueio) == VITORIA_PRETAS, 17, "situacao");
    conferir(faltas, sabe_guardar(inicio), 19, "jogar (com o histórico)");
    conferir(faltas, !lances_legais(inicio).empty(), 20, "lances_legais");
    conferir(faltas, !lances_legais(inicio).empty() && para_texto(lances_legais(inicio)[0]).size() == 5,
             20, "para_texto");
    conferir(faltas, lance_do_computador(inicio, 0).origem == 22, 20, "lance_do_computador, nível 0");
    conferir(faltas, sabe_desfazer(inicio), 21, "desfazer");
    conferir(faltas, sabe_empatar(inicio), 22, "combinar_empate");
    conferir(faltas, todos_tomam(captura, 1), 24, "captura obrigatória");
    conferir(faltas, todos_tomam(cadeia, 2), 30, "captura em cadeia");
    conferir(faltas, vantagem(avaliacao, BRANCAS) == VALE_DAMA - VALE_PEAO, 31, "vantagem");
    conferir(faltas, lance_do_computador(inicio, 1).origem == 22, 31, "lance_do_computador, nível 1");
    return faltas;
}

}  // namespace tela
