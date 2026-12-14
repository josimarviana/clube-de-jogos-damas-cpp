// Testes do cap. 25: problemas em arquivo. Rode da pasta tests/ (os arquivos estão em cap25/).
#include "confere.h"
#include "posicao.h"
int main() {
    Partida p;
    confere(carregar_posicao("cap25/problema01.txt", p), "normal: carregar o problema 01");
    std::vector<std::string> esperado = {"22x15"};
    confere(vez(p) == BRANCAS && legais_em_texto(p) == esperado, "normal: as brancas jogam e só têm 22x15");
    Partida q = nova_partida();
    confere(!carregar_posicao("cap25/so-comentarios.txt", q), "limite: arquivo só com comentários é inválido");
    confere(contar(q, PEAO_BRANCO) == 12, "limite: a partida antiga continua igual depois do erro");
    confere(!carregar_posicao("cap25/linha-curta.txt", q), "inválido: linha com 7 casas");
    confere(!carregar_posicao("cap25/peca-em-casa-clara.txt", q), "inválido: peça em casa clara");
    confere(!carregar_posicao("cap25/nao-existe.txt", q), "inválido: arquivo que não existe");
    return resumo();
}
