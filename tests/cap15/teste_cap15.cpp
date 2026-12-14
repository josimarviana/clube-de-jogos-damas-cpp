// Testes do cap. 15: desenhar, ler e validar um lance simples.
#include "confere.h"
#include "posicao.h"
int main() {
    Partida p = nova_partida();
    Lance x;
    // normal
    confere(de_texto("22-18", x) && x.origem == 22 && x.destino == 18, "normal: ler 22-18");
    confere(eh_legal(p, lance("22-18")), "normal: 22-18 é legal na abertura");
    // limite: peão na borda (coluna a)
    confere(eh_legal(p, lance("21-17")), "limite: 21-17, peão da coluna a, é legal");
    confere(!eh_legal(p, lance("21-18")), "limite: 21-18 não é diagonal, não vale");
    // inválido
    confere(!eh_legal(p, lance("11-15")), "inválido: 11-15 é peça das pretas, e as brancas jogam");
    confere(!eh_legal(p, lance("22-26")), "inválido: 22-26 anda para trás");
    return resumo();
}
