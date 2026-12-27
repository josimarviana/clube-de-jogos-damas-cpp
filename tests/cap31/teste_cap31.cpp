// Testes do cap. 31: a vantagem, o pior caso e o computador que escolhe (nível 1).
#include "avaliar.h"
#include "confere.h"
#include "posicao.h"
#include <set>
using Textos = std::vector<std::string>;

// ---------- Outro jeito de fazer a conta, para comparar com o seu ----------
int contar_vantagem(const Partida& p, char lado) {
    int brancas = contar(p, PEAO_BRANCO) + 3 * contar(p, DAMA_BRANCA);
    int pretas = contar(p, PEAO_PRETO) + 3 * contar(p, DAMA_PRETA);
    return lado == BRANCAS ? brancas - pretas : pretas - brancas;
}

int outro_pior_caso(const Partida& p, const Lance& lance) {
    Partida depois = p;
    jogar(depois, lance);
    std::vector<Lance> respostas = lances_legais(depois);
    std::vector<int> valores;
    for (int i = 0; i < (int)respostas.size(); i++) {
        Partida fim = depois;                          // uma cópia para cada resposta
        jogar(fim, respostas[i]);
        valores.push_back(situacao(fim) == EM_ANDAMENTO ? contar_vantagem(fim, p.vez) : -100);
    }
    return valores.empty() ? 100 : *std::min_element(valores.begin(), valores.end());
}

bool iguais(const Partida& a, const Partida& b) {
    return a.tabuleiro == b.tabuleiro && a.vez == b.vez && a.antes == b.antes
        && a.historico.size() == b.historico.size() && a.empate_combinado == b.empate_combinado;
}

// Os lances que o computador joga nesta posição, com 300 sementes. "0-0": não achou lance.
std::set<std::string> escolhas(const Partida& p, int nivel) {
    std::set<std::string> achadas;
    for (unsigned semente = 1; semente <= 300; semente++) {
        semear(semente);
        achadas.insert(para_texto(lance_do_computador(p, nivel)));
    }
    return achadas;
}

// A mesa do Davi: o computador, de pretas, vai jogar o sexto lance.
Partida mesa_do_davi() {
    Partida p = nova_partida();
    for (const std::string& texto : Textos{"24-20", "10-14", "28-24", "6-10", "24-19"}) {
        jogar(p, lance(texto));
    }
    return p;
}

int main() {
    // ---------- vantagem ----------
    confere(nova_partida().tabuleiro.size() == 8 && vantagem(nova_partida(), BRANCAS) == 0
            && vantagem(nova_partida(), PRETAS) == 0, "vantagem: na abertura, zero para os dois");
    Partida v = posicao(PRETAS, {{22, PEAO_BRANCO}, {23, PEAO_BRANCO}, {31, DAMA_BRANCA}, {9, PEAO_PRETO}});
    confere(vantagem(v, BRANCAS) == 4, "vantagem: dois peões e uma dama contra um peão, 4");
    confere(vantagem(v, PRETAS) == -4, "vantagem: a mesma posição, para as pretas, -4");
    v.vez = BRANCAS;
    confere(vantagem(v, BRANCAS) == 4 && vantagem(v, PRETAS) == -4, "vantagem: não depende de quem tem a vez");
    Partida d = posicao(BRANCAS, {{22, PEAO_BRANCO}, {9, DAMA_PRETA}});
    confere(vantagem(d, PRETAS) == 2 && vantagem(d, BRANCAS) == -2, "vantagem: a dama preta também vale 3");

    // ---------- pior caso ----------
    Partida davi = mesa_do_davi();
    std::vector<std::string> textos;
    for (const Lance& x : lances_legais(davi)) {
        textos.push_back(para_texto(x) + " " + std::to_string(pior_caso(davi, x)));
    }
    std::sort(textos.begin(), textos.end());
    confere(textos == Textos{"1-6 0", "10-15 -2", "11-15 0", "11-16 -1", "12-16 -1", "14-17 -3", "14-18 -3", "2-6 0", "9-13 0"},
            "pior caso: os nove lances da mesa do Davi");
    confere(iguais(davi, mesa_do_davi()) && textos.size() == 9, "pior caso: a partida fica como estava, com o histórico");
    Partida toma = posicao(BRANCAS, {{22, PEAO_BRANCO}, {18, PEAO_PRETO}});
    confere(pior_caso(toma, lance("22x15")) == 100, "pior caso: tomar a última peça vale a partida");
    Partida prende = posicao(BRANCAS, {{31, PEAO_BRANCO}, {24, PEAO_BRANCO}, {20, PEAO_PRETO}});
    confere(pior_caso(prende, lance("31-27")) == 100, "pior caso: deixar o outro preso também");
    Partida entrega = posicao(BRANCAS, {{22, PEAO_BRANCO}, {15, PEAO_PRETO}, {2, PEAO_PRETO}});
    confere(pior_caso(entrega, lance("22-18")) == -100, "pior caso: entregar a última peça perde a partida");
    confere(pior_caso(entrega, lance("22-17")) == -1, "pior caso: sem captura, a vantagem não muda");
    Partida beco = posicao(PRETAS, {{16, PEAO_PRETO}, {27, PEAO_BRANCO}, {28, PEAO_BRANCO}});
    confere(pior_caso(beco, lance("16-20")) == -100, "pior caso: ficar preso depois da resposta perde a partida");
    Partida perto = posicao(BRANCAS, {{9, PEAO_BRANCO}, {32, PEAO_BRANCO}, {25, PEAO_PRETO}});
    confere(pior_caso(perto, lance("9-5")) == -1, "pior caso: a resposta que vira dama");

    int comparados = 0;
    bool sempre_igual = true, nunca_muda = true;
    semear(31);
    for (int partida = 0; partida < 60; partida++) {
        Partida p = nova_partida();
        for (int i = 0; i < 80 && situacao(p) == EM_ANDAMENTO; i++) {
            if (i % 4 == 3) {
                for (const Lance& x : lances_legais(p)) {
                    Partida antes = p;
                    sempre_igual = sempre_igual && pior_caso(p, x) == outro_pior_caso(p, x);
                    nunca_muda = nunca_muda && iguais(p, antes);
                    comparados++;
                }
            }
            if (!jogar(p, lance_do_computador(p, 0))) break;
        }
    }
    confere(sempre_igual && comparados > 1000, "pior caso: igual ao de outra conta, em mais de mil lances");
    confere(nunca_muda && comparados > 1000, "pior caso: nenhuma dessas partidas mudou");

    // ---------- o computador que escolhe ----------
    Partida p = posicao(BRANCAS, {{5, PEAO_BRANCO}, {22, PEAO_BRANCO}, {12, PEAO_PRETO}});
    confere(escolhas(p, 1) == std::set<std::string>{"5-1"}, "nível 1: prefere virar dama");
    confere(escolhas(toma, 1) == std::set<std::string>{"22x15"}, "nível 1: a captura que ganha a partida");
    confere(escolhas(prende, 1) == std::set<std::string>{"31-27"}, "nível 1: o lance que prende o outro");
    confere(escolhas(davi, 1) == std::set<std::string>{"1-6", "11-15", "2-6", "9-13"},
            "nível 1: na mesa do Davi, só os quatro que não entregam, e todos eles");
    confere(escolhas(davi, 0).size() == 9, "nível 0: continua sorteando entre os nove");
    confere(escolhas(entrega, 1) == std::set<std::string>{"22-17"},
            "nível 1: não entrega a última peça");
    confere(escolhas(beco, 1) == std::set<std::string>{"16-19"}, "nível 1: foge do lance que o deixa preso");
    Partida perdida = posicao(BRANCAS, {{20, PEAO_BRANCO}, {11, PEAO_PRETO}, {12, PEAO_PRETO}, {8, PEAO_PRETO}, {3, PEAO_PRETO}});
    semear(5);
    Lance unico = lance_do_computador(perdida, 1);
    confere(eh_legal(perdida, unico), "nível 1: quando todos os lances perdem, ainda joga um");
    semear(42);
    Lance x = lance_do_computador(nova_partida(), 1);
    semear(42);
    Lance y = lance_do_computador(nova_partida(), 1);
    confere(para_texto(x) == para_texto(y) && eh_legal(nova_partida(), x), "nível 1: a mesma semente, o mesmo lance");
    Partida depois = davi;
    lance_do_computador(depois, 1);
    confere(iguais(depois, davi) && !davi.historico.empty(), "nível 1: escolher não muda a partida");
    Partida fim = posicao(PRETAS, {{22, PEAO_BRANCO}});
    Partida empatada = nova_partida();
    combinar_empate(empatada);
    confere(lance_do_computador(fim, 1).origem == 0 && lance_do_computador(empatada, 1).origem == 0
            && lances_legais(nova_partida()).size() == 7, "nível 1: partida terminada devolve um lance vazio");

    // ---------- partidas inteiras ----------
    int venceu = 0, terminadas = 0;
    bool legais = true;
    semear(2027);
    for (int i = 0; i < 200; i++) {
        char quem_escolhe = i % 2 == 0 ? BRANCAS : PRETAS;
        Partida jogo = nova_partida();
        while (situacao(jogo) == EM_ANDAMENTO && jogo.historico.size() < 300) {
            if (!jogar(jogo, lance_do_computador(jogo, vez(jogo) == quem_escolhe ? 1 : 0))) {
                legais = false;
                break;
            }
        }
        if (jogo.historico.size() > 10 && situacao(jogo) != EM_ANDAMENTO) terminadas++;
        if (situacao(jogo) == (quem_escolhe == BRANCAS ? VITORIA_BRANCAS : VITORIA_PRETAS)) venceu++;
    }
    confere(legais && terminadas >= 190, "partidas inteiras: 200, só com lances que valem");
    confere(terminadas >= 190 && venceu >= 190, "partidas inteiras: quem escolhe vence quem sorteia em pelo menos 190");
    return resumo();
}
