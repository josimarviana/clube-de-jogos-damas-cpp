// Testes do cap. 30: a regra completa (lei da maioria, dama voadora, promoção no fim).
#include "confere.h"
#include "posicao.h"
int main() {
    Partida m = posicao(BRANCAS, {{22, PEAO_BRANCO}, {17, PEAO_PRETO}, {18, PEAO_PRETO}, {11, PEAO_PRETO}, {1, PEAO_PRETO}});
    std::vector<std::string> maioria = {"22x15x8"};
    confere(legais_em_texto(m) == maioria, "normal: lei da maioria, só vale a cadeia que toma duas");
    confere(!eh_legal(m, lance("22x13")), "inválido: a captura menor é recusada");
    Partida d = posicao(BRANCAS, {{29, DAMA_BRANCA}, {18, PEAO_PRETO}, {16, PEAO_PRETO}, {1, PEAO_PRETO}});
    std::vector<std::string> voadora = {"29x11x20"};
    confere(legais_em_texto(d) == voadora, "normal: a dama voa, toma 18 e depois 16");
    Partida e = posicao(BRANCAS, {{29, DAMA_BRANCA}, {18, PEAO_PRETO}, {1, PEAO_PRETO}});
    std::vector<std::string> pousos = {"29x11", "29x15", "29x4", "29x8"};
    confere(legais_em_texto(e) == pousos, "limite: sem segunda captura, a dama pousa em qualquer casa livre depois");
    Partida c = posicao(BRANCAS, {{9, PEAO_BRANCO}, {6, PEAO_PRETO}, {7, PEAO_PRETO}, {32, PEAO_PRETO}});
    confere(jogar(c, lance("9x2x11")), "limite: a cadeia passa pela última linha");
    confere(na_casa(c, 11) == PEAO_BRANCO && na_casa(c, 2) == VAZIA, "limite: quem só passa pela última linha não vira dama");
    Partida s = posicao(BRANCAS, {{22, PEAO_BRANCO}, {17, PEAO_PRETO}, {9, PEAO_PRETO}, {1, PEAO_PRETO}});
    std::vector<std::string> cadeia = {"22x13x6"};
    confere(legais_em_texto(s) == cadeia, "normal: a cadeia vai até o fim (22x13x6)");
    confere(!eh_legal(s, lance("22x13")), "inválido: parar a cadeia no meio");
    return resumo();
}
