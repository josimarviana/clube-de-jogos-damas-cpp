// Testes do cap. 24: a captura obrigatória (o aluno escreve os seus; estes são os do autor).
#include "confere.h"
#include "posicao.h"
int main() {
    Partida p = posicao(BRANCAS, {{22, PEAO_BRANCO}, {23, PEAO_BRANCO}, {21, PEAO_BRANCO}, {18, PEAO_PRETO}, {1, PEAO_PRETO}});
    std::vector<std::string> esperado = {"22x15", "23x14"};
    confere(legais_em_texto(p) == esperado, "normal e limite: duas capturas do mesmo tamanho, as duas valem");
    confere(!eh_legal(p, lance("21-17")), "inválido: lance simples recusado quando há captura");
    Partida q = posicao(BRANCAS, {{22, PEAO_BRANCO}, {17, PEAO_PRETO}, {1, PEAO_PRETO}});
    std::vector<std::string> uma = {"22x13"};
    confere(legais_em_texto(q) == uma, "normal: a única captura (22x13) é obrigatória");
    Partida c = posicao(BRANCAS, {{22, PEAO_BRANCO}, {17, PEAO_PRETO}, {9, PEAO_PRETO}, {1, PEAO_PRETO}});
    std::vector<std::string> cadeia = {"22x13x6"};
    confere(legais_em_texto(c) == cadeia, "limite: a cadeia vai até o fim (22x13x6), parar em 13 não vale");
    confere(!eh_legal(c, lance("22x13")), "inválido: parar a cadeia no meio");
    Partida r = posicao(BRANCAS, {{14, PEAO_BRANCO}, {18, PEAO_PRETO}, {2, PEAO_PRETO}});
    std::vector<std::string> atras = {"14x23"};
    confere(legais_em_texto(r) == atras, "normal: o peão captura para trás (14x23)");
    return resumo();
}
