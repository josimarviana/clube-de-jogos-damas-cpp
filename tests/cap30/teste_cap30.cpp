// Testes do cap. 30: a cadeia, a lei da maioria e a dama que voa.
// Os artigos citados são os da regra da IDF (4.8, 4.11, 4.16).
#include "confere.h"
#include "partidas.h"
#include "posicao.h"
#include <sstream>
using Textos = std::vector<std::string>;

// ---------- Outro jeito de achar os lances, para comparar com o seu ----------
// Sem recursão e sem desfazer: cada caminho por terminar leva a sua cópia do tabuleiro.
struct Caminho {
    std::vector<std::string> t;
    std::vector<int> casas;
    int tomadas = 0;
};

char lado(char peca) {
    if (peca == PEAO_BRANCO || peca == DAMA_BRANCA) return BRANCAS;
    if (peca == PEAO_PRETO || peca == DAMA_PRETA) return PRETAS;
    return VAZIA;
}

char ver(const std::vector<std::string>& t, int l, int c) {
    return l < 0 || l > 7 || c < 0 || c > 7 ? FORA : t[l][c];
}

std::string juntar(const std::vector<int>& casas, const std::string& sinal) {
    std::string texto = std::to_string(casas[0]);
    for (int i = 1; i < (int)casas.size(); i++) texto += sinal + std::to_string(casas[i]);
    return texto;
}

Textos por_outro_caminho(const Partida& p) {
    Textos simples, melhores;
    int maior = 0;
    for (int casa = 1; casa <= CASAS; casa++) {
        int lo = 0, co = 0;
        casa_para_linha_coluna(casa, lo, co);
        char peca = p.tabuleiro[lo][co];
        if (lado(peca) != p.vez) continue;
        bool dama = peca == DAMA_BRANCA || peca == DAMA_PRETA;
        Caminho comeco;
        comeco.t = p.tabuleiro;
        comeco.t[lo][co] = VAZIA;
        comeco.casas = {casa};
        std::vector<Caminho> abertos = {comeco};
        while (!abertos.empty()) {
            Caminho a = abertos.back();
            abertos.pop_back();
            int l = 0, c = 0;
            casa_para_linha_coluna(a.casas.back(), l, c);
            for (int dl = -1; dl <= 1; dl += 2) {
                for (int dc = -1; dc <= 1; dc += 2) {
                    int k = 1;
                    while (dama && ver(a.t, l + k * dl, c + k * dc) == VAZIA) k++;
                    char alvo = ver(a.t, l + k * dl, c + k * dc);
                    if (a.tomadas == 0) {
                        int longe = dama ? k - 1 : (alvo == VAZIA && dl == (p.vez == BRANCAS ? -1 : 1) ? 1 : 0);
                        for (int j = 1; j <= longe; j++)
                            simples.push_back(juntar({casa, linha_coluna_para_casa(l + j * dl, c + j * dc)}, "-"));
                    }
                    if (lado(alvo) == VAZIA || lado(alvo) == p.vez) continue;
                    for (int j = k + 1; ver(a.t, l + j * dl, c + j * dc) == VAZIA; j++) {
                        Caminho b = a;
                        b.t[l + k * dl][c + k * dc] = '#';
                        b.casas.push_back(linha_coluna_para_casa(l + j * dl, c + j * dc));
                        b.tomadas++;
                        abertos.push_back(b);
                        if (!dama) break;
                    }
                }
            }
            if (a.tomadas > maior) {
                maior = a.tomadas;
                melhores.clear();
            }
            if (a.tomadas == maior && maior > 0) melhores.push_back(juntar(a.casas, "x"));
        }
    }
    Textos resposta = maior > 0 ? melhores : simples;
    std::sort(resposta.begin(), resposta.end());
    return resposta;
}

// Quantas posições sorteadas dão uma lista diferente da outra conta.
int diferentes(int quantas) {
    std::srand(2026);
    int erros = 0;
    for (int i = 0; i < quantas && erros < 5; i++) {
        Partida p = posicao(i % 2 == 0 ? BRANCAS : PRETAS, {});
        int pecas = 4 + std::rand() % 12;
        for (int j = 0; j < pecas; j++) {
            int casa = 5 + std::rand() % 24, l = 0, c = 0;
            casa_para_linha_coluna(casa, l, c);
            p.tabuleiro[l][c] = std::string("bbbpppBP")[std::rand() % 8];
        }
        if (legais_em_texto(p) != por_outro_caminho(p)) erros++;
    }
    return erros;
}

// Quantas partidas diferentes há com esse número de lances, a partir desta posição.
long quantas_partidas(const Partida& p, int lances) {
    std::vector<Lance> lista = lances_legais(p);
    if (lances == 1) return (long)lista.size();
    long total = 0;
    for (const Lance& x : lista) {
        Partida q = p;
        if (jogar(q, x)) total += quantas_partidas(q, lances - 1);
    }
    return total;
}

int main() {
    // a cadeia do peão
    Partida s = posicao(BRANCAS, {{22, PEAO_BRANCO}, {17, PEAO_PRETO}, {9, PEAO_PRETO}, {1, PEAO_PRETO}});
    confere(legais_em_texto(s) == Textos{"22x13x6"}, "cadeia: vai até o fim (22x13x6)");
    confere(!eh_legal(s, lance("22x13")), "cadeia: parar no meio não vale");
    Partida t = posicao(PRETAS, {{11, PEAO_PRETO}, {15, PEAO_BRANCO}, {23, PEAO_BRANCO}, {32, PEAO_BRANCO}});
    confere(legais_em_texto(t) == Textos{"11x18x27"}, "cadeia: as pretas também (11x18x27)");
    bool jogou = jogar(s, lance("22x13x6"));
    confere(jogou && na_casa(s, 6) == PEAO_BRANCO && na_casa(s, 22) == VAZIA && na_casa(s, 13) == VAZIA,
            "cadeia: a peça sai da primeira casa e fica na última");
    confere(na_casa(s, 17) == VAZIA && na_casa(s, 9) == VAZIA && na_casa(s, 1) == PEAO_PRETO,
            "cadeia: saem as peças tomadas, e só elas");
    confere(vez(s) == PRETAS && s.historico.size() == 1, "cadeia: é um lance só, e a vez passa uma vez");
    confere(jogou && s.historico[0].capturadas == std::vector<int>({17, 9}), "cadeia: o histórico guarda as tomadas, em ordem");
    confere(desfazer(s) && na_casa(s, 22) == PEAO_BRANCO && na_casa(s, 17) == PEAO_PRETO && na_casa(s, 9) == PEAO_PRETO,
            "cadeia: desfazer devolve todas as peças");

    // a mesa da Elisa: o caminho que dá a volta
    Partida e = posicao(BRANCAS, {{22, PEAO_BRANCO}, {17, PEAO_PRETO}, {18, PEAO_PRETO}, {19, PEAO_PRETO}, {26, PEAO_PRETO}, {27, PEAO_PRETO}});
    Partida igual = e;
    confere(legais_em_texto(e) == Textos({"22x15x24x31x22x13", "22x31x24x15x22x13"}), "a volta: as cinco peças, nos dois sentidos");
    confere(!eh_legal(e, lance("22x13")), "a volta: o primeiro caminho achado, com uma peça, não vale");
    confere(!eh_legal(e, lance("22x15x24x31x22")), "a volta: parar na 22 com a 17 na mesa não vale");
    confere(e.tabuleiro == igual.tabuleiro && e.vez == igual.vez && e.historico.empty(), "a volta: procurar não muda a partida");
    confere(jogar(e, lance("22x31x24x15x22x13")) && contar(e, PEAO_PRETO) == 0 && na_casa(e, 13) == PEAO_BRANCO,
            "a volta: tomadas as cinco, sobra o peão na 13");
    confere(situacao(e) == VITORIA_BRANCAS, "a volta: sem peças, as pretas perdem");
    std::stringstream arquivo;
    Partida lida;
    escrever_partida(e, arquivo);
    confere(ler_partida(arquivo, lida).erro == PARTIDA_LIDA && lida.tabuleiro == e.tabuleiro && lida.historico.size() == 1,
            "a volta: a partida com a cadeia vai ao arquivo e volta");

    // a lei da maioria (4.16.1)
    Partida m = posicao(BRANCAS, {{22, PEAO_BRANCO}, {17, PEAO_PRETO}, {18, PEAO_PRETO}, {11, PEAO_PRETO}, {1, PEAO_PRETO}});
    confere(legais_em_texto(m) == Textos{"22x15x8"}, "maioria: só vale a cadeia que toma duas");
    confere(!eh_legal(m, lance("22x13")), "maioria: a captura menor é recusada");
    Partida o = posicao(BRANCAS, {{21, PEAO_BRANCO}, {17, PEAO_PRETO}, {23, PEAO_BRANCO}, {19, PEAO_PRETO}, {12, PEAO_PRETO}, {11, PEAO_PRETO}});
    confere(legais_em_texto(o) == Textos{"23x16x7"}, "maioria: compara as peças todas, e não uma de cada vez");
    Partida v = posicao(BRANCAS, {{22, PEAO_BRANCO}, {17, DAMA_PRETA}, {18, PEAO_PRETO}, {11, PEAO_PRETO}, {1, PEAO_PRETO}});
    confere(legais_em_texto(v) == Textos{"22x15x8"}, "maioria: dois peões valem mais que uma dama");

    // o peão e a última linha (4.16.2 e 4.16.3)
    Partida c = posicao(BRANCAS, {{9, PEAO_BRANCO}, {6, PEAO_PRETO}, {7, PEAO_PRETO}, {32, PEAO_PRETO}});
    confere(jogar(c, lance("9x2x11")), "última linha: a cadeia passa por ela");
    confere(na_casa(c, 11) == PEAO_BRANCO && na_casa(c, 2) == VAZIA, "última linha: quem só passa não vira dama");
    Partida f = posicao(BRANCAS, {{9, PEAO_BRANCO}, {6, PEAO_PRETO}, {16, PEAO_PRETO}});
    confere(legais_em_texto(f) == Textos{"9x2"}, "última linha: o peão não captura de longe no meio do lance");
    confere(jogar(f, lance("9x2")) && na_casa(f, 2) == DAMA_BRANCA, "última linha: quem para nela vira dama");

    // a dama que voa
    Partida w = posicao(BRANCAS, {{29, DAMA_BRANCA}, {4, PEAO_PRETO}});
    confere(legais_em_texto(w) == Textos({"29-11", "29-15", "29-18", "29-22", "29-25", "29-8"}), "dama: anda quantas casas livres quiser");
    Partida d = posicao(BRANCAS, {{29, DAMA_BRANCA}, {18, PEAO_PRETO}, {16, PEAO_PRETO}, {1, PEAO_PRETO}});
    confere(legais_em_texto(d) == Textos{"29x11x20"}, "dama: toma a 18 e, da 11, a 16");
    Partida q = posicao(BRANCAS, {{29, DAMA_BRANCA}, {18, PEAO_PRETO}, {1, PEAO_PRETO}});
    confere(legais_em_texto(q) == Textos({"29x11", "29x15", "29x4", "29x8"}), "dama: sem segunda captura, pousa em qualquer casa livre depois");
    Partida j = posicao(BRANCAS, {{29, DAMA_BRANCA}, {18, PEAO_PRETO}, {15, PEAO_PRETO}});
    confere(legais_em_texto(j) == Textos({"29-22", "29-25"}), "dama: não toma duas peças juntas");
    Partida k = posicao(BRANCAS, {{29, DAMA_BRANCA}, {22, PEAO_PRETO}, {14, PEAO_PRETO}, {6, PEAO_PRETO}, {27, PEAO_PRETO}});
    confere(legais_em_texto(k) == Textos{"29x18x9x2"}, "dama: a peça tomada fica até o fim e fecha a passagem (4.11)");

    // a lista inteira
    confere(quantas_partidas(nova_partida(), 5) == 7473, "a abertura: 7.473 partidas diferentes de cinco lances");
    confere(diferentes(4000) == 0, "4.000 posições sorteadas: a mesma lista que outro jeito de procurar");
    return resumo();
}
