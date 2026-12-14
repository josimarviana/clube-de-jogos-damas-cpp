// Testes do cap. 23: erros de entrada e de regra.
#include "confere.h"
#include "posicao.h"
int main() {
    Lance x;
    confere(!de_texto("", x), "limite: texto vazio");
    confere(!de_texto("22-", x) && !de_texto("-18", x) && !de_texto("0-4", x), "inválido: formas erradas");
    // legal na forma, ilegal na regra: há captura e o lance simples é recusado
    Partida p = posicao(BRANCAS, {{22, PEAO_BRANCO}, {18, PEAO_PRETO}, {24, PEAO_BRANCO}});
    confere(de_texto("24-20", x) && !eh_legal(p, x), "inválido: 24-20 tem a forma certa, mas há captura");
    confere(eh_legal(p, lance("22x15")), "normal: a captura é o lance legal");
    return resumo();
}
