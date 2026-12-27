// motor-de-mentira.cpp: cumpre os nomes do contrato, sem nenhuma regra das damas.
// O teste da mesa liga este arquivo no lugar da pasta student-engine/ (cap. 22: compilar e ligar).
#include "motor-de-mentira.h"
#include "avaliar.h"
using namespace std;

vector<Lance> legais_de_mentira;
Situacao situacao_de_mentira = EM_ANDAMENTO;
int vantagem_das_pretas = 0;

Partida nova_partida() {
    Partida p;
    p.tabuleiro = {".p.p.p.p", "p.p.p.p.", ".p.p.p.p", "........", "........",
                   "b.b.b.b.", ".b.b.b.b", "b.b.b.b."};
    return p;
}

char peca_em(const Partida& p, int linha, int coluna) {
    return p.tabuleiro[linha][coluna];
}

char vez(const Partida& p) {
    return p.vez;
}

bool casa_para_linha_coluna(int casa, int& linha, int& coluna) {
    if (casa < 1 || casa > CASAS) {
        return false;
    }
    linha = (casa - 1) / 4;
    coluna = 2 * ((casa - 1) % 4) + 1 - linha % 2;
    return true;
}

int linha_coluna_para_casa(int linha, int coluna) {
    if (linha < 0 || linha > 7 || coluna < 0 || coluna > 7 || (linha + coluna) % 2 == 0) {
        return 0;
    }
    return 4 * linha + coluna / 2 + 1;
}

vector<Lance> lances_legais(const Partida&) {
    return legais_de_mentira;
}

// Aceita o que está na lista, anota e passa a vez. As peças nem se mexem.
bool jogar(Partida& p, const Lance& lance) {
    for (const Lance& legal : legais_de_mentira) {
        if (legal.origem == lance.origem && legal.paradas == lance.paradas
            && legal.destino == lance.destino) {
            p.historico.push_back(lance);
            p.vez = p.vez == BRANCAS ? PRETAS : BRANCAS;
            return true;
        }
    }
    return false;
}

bool desfazer(Partida& p) {
    if (p.historico.empty()) {
        return false;
    }
    p.historico.pop_back();
    p.vez = p.vez == BRANCAS ? PRETAS : BRANCAS;
    return true;
}

Situacao situacao(const Partida& p) {
    return p.empate_combinado ? EMPATE : situacao_de_mentira;
}

bool combinar_empate(Partida& p) {
    if (situacao(p) != EM_ANDAMENTO) {
        return false;
    }
    p.empate_combinado = true;
    return true;
}

Lance lance_do_computador(const Partida&, int) {
    return legais_de_mentira.empty() ? Lance() : legais_de_mentira[0];
}

int vantagem(const Partida&, char lado) {
    return lado == PRETAS ? vantagem_das_pretas : -vantagem_das_pretas;
}
