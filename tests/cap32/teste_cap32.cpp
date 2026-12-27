// Testes do cap. 32: a conferência da partida, e partidas inteiras sorteadas, com as regras conferidas a cada lance.
#include "confere.h"
#include "integridade.h"
#include "posicao.h"
#include <set>
#include <string>
using Textos = std::vector<std::string>;

Partida depois_de(Partida p, const Textos& textos) {
    for (const std::string& texto : textos) jogar(p, lance(texto));
    return p;
}

Defeito defeito(const Partida& p) {
    return conferir_partida(p).defeito;
}

bool achou(const Partida& p, Defeito d, int linha, int coluna) {
    Achado a = conferir_partida(p);
    return a.defeito == d && a.linha == linha && a.coluna == coluna;
}

bool iguais(const Partida& a, const Partida& b) {
    return a.tabuleiro == b.tabuleiro && a.vez == b.vez && a.antes == b.antes
        && a.historico.size() == b.historico.size() && a.empate_combinado == b.empate_combinado;
}

void testar_as_certas() {
    Partida p = depois_de(nova_partida(), {"22-18", "11-15", "18x11", "8x15"});
    confere(achou(nova_partida(), SEM_DEFEITO, -1, -1), "certa: a partida nova");
    confere(p.historico.size() == 4 && defeito(p) == SEM_DEFEITO, "certa: quatro lances, com duas capturas");
    Partida menos = p;
    desfazer(menos);
    confere(menos.historico.size() == 3 && defeito(menos) == SEM_DEFEITO, "certa: depois de desfazer");
    Partida pretas = posicao(PRETAS, {{5, PEAO_PRETO}, {22, DAMA_BRANCA}, {32, PEAO_BRANCO}});
    Partida um = depois_de(pretas, {"5-9"});
    confere(defeito(pretas) == SEM_DEFEITO && um.historico.size() == 1 && defeito(um) == SEM_DEFEITO,
            "certa: uma posição com dama em que as pretas começam");
    combinar_empate(p);
    confere(p.empate_combinado && defeito(p) == SEM_DEFEITO, "certa: um empate combinado não é defeito");
}

void testar_o_tabuleiro() {
    confere(achou(Partida{}, TABULEIRO_TORTO, -1, -1), "tabuleiro: a partida que nasceu vazia");
    Partida p = nova_partida();
    p.tabuleiro.pop_back();
    confere(defeito(p) == TABULEIRO_TORTO, "tabuleiro: sete linhas");
    p = nova_partida();
    p.tabuleiro.push_back("........");
    confere(defeito(p) == TABULEIRO_TORTO, "tabuleiro: nove linhas");
    p = nova_partida();
    p.tabuleiro[7].pop_back();
    confere(defeito(p) == TABULEIRO_TORTO, "tabuleiro: a última linha com sete colunas");
    p = nova_partida();
    p.tabuleiro[3] += '.';
    confere(defeito(p) == TABULEIRO_TORTO, "tabuleiro: uma linha com nove colunas");
    p = nova_partida();
    p.tabuleiro[0][0] = 'T';
    p.tabuleiro.pop_back();
    confere(defeito(p) == TABULEIRO_TORTO, "tabuleiro: o tamanho vem antes das peças");
}

void testar_as_pecas() {
    Partida xadrez = nova_partida();
    xadrez.tabuleiro = {"tcbdrbct", "pppppppp", "........", "........", "........", "........", "PPPPPPPP", "TCBDRBCT"};
    confere(achou(xadrez, PECA_DESCONHECIDA, 0, 0), "peça: o tabuleiro de xadrez para na torre");
    Partida p = nova_partida();
    p.tabuleiro[7][6] = 'c';
    confere(achou(p, PECA_DESCONHECIDA, 7, 6), "peça: um cavalo na última linha");
    p = nova_partida();
    p.tabuleiro[4][4] = DAMA_PRETA;
    confere(achou(p, PECA_NA_CASA_CLARA, 4, 4), "peça: uma dama numa casa clara");
    p.tabuleiro[4][2] = PEAO_BRANCO;
    p.tabuleiro[6][1] = 'c';
    confere(achou(p, PECA_NA_CASA_CLARA, 4, 2), "peça: com três defeitos, vale o primeiro da leitura");
    p = nova_partida();
    p.tabuleiro[3][3] = FORA;
    confere(achou(p, PECA_DESCONHECIDA, 3, 3), "peça: na mesma casa, a letra vem antes da cor");
}

void testar_a_vez_e_o_historico() {
    Partida certa = depois_de(nova_partida(), {"22-18", "11-15", "18x11"});
    Partida p = certa;
    p.vez = 'x';
    confere(achou(p, VEZ_DESCONHECIDA, -1, -1), "vez: um lado que não existe");
    p.tabuleiro[0][0] = 'x';
    confere(achou(p, PECA_DESCONHECIDA, 0, 0), "vez: as peças vêm antes");
    p = certa;
    p.vez = BRANCAS;
    confere(achou(p, HISTORICO_NAO_BATE, -1, -1), "histórico: a vez trocada sem lance");
    p = certa;
    p.tabuleiro[0][1] = VAZIA;
    confere(defeito(p) == HISTORICO_NAO_BATE, "histórico: uma peça que sumiu");
    p = certa;
    p.tabuleiro[7][0] = DAMA_BRANCA;
    confere(defeito(p) == HISTORICO_NAO_BATE, "histórico: um peão que virou dama sem andar");
    p = certa;
    p.historico.pop_back();
    confere(defeito(p) == HISTORICO_NAO_BATE, "histórico: um lance apagado");
    p = certa;
    p.historico[1] = lance("12-16");
    confere(defeito(p) == HISTORICO_NAO_BATE, "histórico: um lance trocado por outro que valia");
    p = nova_partida();
    p.antes.push_back(p.tabuleiro);
    p.historico.push_back(lance("22-13"));
    p.vez = BRANCAS;
    confere(defeito(p) == HISTORICO_NAO_BATE, "histórico: um lance que não vale");
    p = certa;
    p.antes[1][0][1] = VAZIA;
    confere(defeito(p) == HISTORICO_NAO_BATE, "histórico: um tabuleiro de antes mexido");
    p = certa;
    p.antes.clear();
    confere(defeito(p) == HISTORICO_NAO_BATE, "histórico: lances sem os tabuleiros de antes");
}

void testar_as_frases() {
    std::set<std::string> frases;
    for (Defeito d : {TABULEIRO_TORTO, PECA_DESCONHECIDA, PECA_NA_CASA_CLARA, VEZ_DESCONHECIDA, HISTORICO_NAO_BATE}) {
        frases.insert(explicar_defeito({d, 2, 6}));
    }
    confere(explicar_defeito(Achado{}).empty() && frases.size() == 5 && frases.count("") == 0,
            "frases: uma para cada defeito, e nenhuma sem defeito");
    std::string onde = explicar_defeito({PECA_DESCONHECIDA, 2, 6});
    confere(onde.find('2') != std::string::npos && onde.find('6') != std::string::npos,
            "frases: a da peça diz a linha e a coluna");
}

// Doze partidas sorteadas: certas a cada lance e, com uma peça a menos, sempre reprovadas.
void testar_partidas_inteiras() {
    bool sempre_certa = true, sempre_acusa = true, intacta = true;
    for (unsigned semente = 1; semente <= 12; semente++) {
        semear(semente);
        Partida p = nova_partida();
        for (int i = 0; i < 60 && situacao(p) == EM_ANDAMENTO; i++) {
            jogar(p, lance_do_computador(p, 0));
            Partida antes = p;
            if (defeito(p) != SEM_DEFEITO) sempre_certa = false;
            if (!iguais(antes, p)) intacta = false;
            Partida sem = p;
            for (std::string& linha : sem.tabuleiro) {
                size_t onde = linha.find_first_of("bpBP");
                if (onde != std::string::npos) { linha[onde] = VAZIA; break; }
            }
            if (defeito(sem) != HISTORICO_NAO_BATE) sempre_acusa = false;
        }
    }
    confere(sempre_certa && intacta, "partidas: certas a cada lance, e a conferência não muda nada");
    confere(sempre_acusa, "partidas: com uma peça a menos, sempre acusa");
}

int pecas(const Partida& p) {
    return contar(p, PEAO_BRANCO) + contar(p, PEAO_PRETO) + contar(p, DAMA_BRANCA) + contar(p, DAMA_PRETA);
}
int main() {
    testar_as_certas();
    testar_o_tabuleiro();
    testar_as_pecas();
    testar_a_vez_e_o_historico();
    testar_as_frases();
    testar_partidas_inteiras();

    int terminadas = 0;
    bool sempre_legal = true, nunca_cresce = true, volta_ao_comeco = true;
    for (unsigned semente = 1; semente <= 50; semente++) {
        semear(semente);
        Partida p = nova_partida();
        int lances = 0;
        while (situacao(p) == EM_ANDAMENTO && lances < 300) {
            Lance x = lance_do_computador(p, semente % 2);
            int antes = pecas(p);
            if (!eh_legal(p, x) || !jogar(p, x)) { sempre_legal = false; break; }
            if (pecas(p) > antes || pecas(p) != antes - (int)x.capturadas.size()) nunca_cresce = false;
            lances++;
        }
        if (situacao(p) != EM_ANDAMENTO) terminadas++;
        while (desfazer(p)) {}
        if (p.tabuleiro != nova_partida().tabuleiro || vez(p) != BRANCAS) volta_ao_comeco = false;
    }
    confere(sempre_legal, "normal: o computador só joga lances legais");
    confere(nunca_cresce, "normal: cada lance tira exatamente as peças capturadas");
    confere(volta_ao_comeco, "limite: desfazer tudo volta à posição inicial");
    confere(terminadas > 0, "normal: as partidas terminam");
    return resumo();
}
