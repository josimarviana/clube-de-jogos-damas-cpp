// Testes do cap. 17: damas 0.5. Quando a partida acaba, e quem ganha.
#include "confere.h"
#include "posicao.h"

// A partida da mesa 1, da décima rodada (examples/partidas/mesa-1.txt).
const std::vector<std::string> MESA_1 = {
    "24-19", "11-15", "27-24", "15-18", "23x14", "9x18", "22x15", "12-16", "19x12", "10x19",
    "24x15", "6-10", "15x6", "2x9", "21-17", "9-13", "28-24", "13x22", "25x18", "7-11",
    "24-19", "11-15", "19x10", "1-6", "10x1", "5-9", "26-22", "9-14", "18x9", "8-11",
    "31-27", "3-8", "12x3", "11-16", "27-24", "16-20", "32-27", "4-8", "3x12"};

int main() {
    // andamento: quem tem a vez tem pelo menos um lance
    Partida p = nova_partida();
    confere(situacao(p) == EM_ANDAMENTO, "andamento: a partida começa em andamento");
    p.vez = PRETAS;
    confere(situacao(p) == EM_ANDAMENTO, "andamento: as pretas também teriam lance no começo");
    confere(situacao(posicao(PRETAS, {{1, DAMA_PRETA}, {29, PEAO_BRANCO}})) == EM_ANDAMENTO,
            "andamento: só com uma dama, as pretas continuam");
    confere(situacao(posicao(BRANCAS, {{32, DAMA_BRANCA}, {4, PEAO_PRETO}})) == EM_ANDAMENTO,
            "andamento: só com uma dama, as brancas continuam");
    confere(situacao(posicao(BRANCAS, {{28, PEAO_PRETO}, {32, DAMA_BRANCA}})) == EM_ANDAMENTO,
            "andamento: o lado preso é o que não tem a vez");

    // limite: resta um lance só, ou só a captura
    confere(situacao(posicao(PRETAS, {{20, PEAO_PRETO}, {24, PEAO_BRANCO}})) == EM_ANDAMENTO,
            "limite: o único lance é a captura 20x27");
    confere(situacao(posicao(PRETAS, {{28, PEAO_PRETO}, {32, DAMA_BRANCA}, {24, PEAO_BRANCO}})) == EM_ANDAMENTO,
            "limite: o único lance é a captura para trás 28x19");
    confere(situacao(posicao(BRANCAS, {{5, PEAO_BRANCO}, {1, DAMA_PRETA}, {9, PEAO_PRETO}})) == EM_ANDAMENTO,
            "limite: o único lance é a captura para trás 5x14");
    confere(situacao(posicao(BRANCAS, {{5, PEAO_BRANCO}, {32, PEAO_PRETO}})) == EM_ANDAMENTO,
            "limite: o único lance chega à casa 1");
    confere(situacao(posicao(PRETAS, {{28, PEAO_PRETO}, {1, PEAO_BRANCO}})) == EM_ANDAMENTO,
            "limite: o único lance chega à casa 32");
    confere(situacao(posicao(BRANCAS, {{5, PEAO_BRANCO}, {1, DAMA_PRETA}, {32, PEAO_BRANCO}})) == EM_ANDAMENTO,
            "limite: um peão preso e outro livre");

    // fim: sem peças ou com todas presas
    confere(situacao(posicao(PRETAS, {{22, PEAO_BRANCO}})) == VITORIA_BRANCAS, "fim: sem peças, as pretas perdem");
    confere(situacao(posicao(BRANCAS, {{11, PEAO_PRETO}})) == VITORIA_PRETAS, "fim: sem peças, as brancas perdem");
    confere(situacao(posicao(PRETAS, {{28, PEAO_PRETO}, {32, DAMA_BRANCA}})) == VITORIA_BRANCAS,
            "fim: o peão preto de 28 está preso");
    confere(situacao(posicao(BRANCAS, {{5, PEAO_BRANCO}, {1, DAMA_PRETA}})) == VITORIA_PRETAS,
            "fim: o peão branco de 5 está preso");
    confere(situacao(posicao(BRANCAS, {{32, DAMA_BRANCA}, {27, PEAO_PRETO}, {23, PEAO_PRETO}, {28, PEAO_PRETO}})) == VITORIA_PRETAS,
            "fim: a dama também pode ficar presa");
    confere(situacao(posicao(BRANCAS, {{1, DAMA_BRANCA}, {5, PEAO_BRANCO}, {6, PEAO_BRANCO}, {2, DAMA_PRETA}})) == VITORIA_PRETAS,
            "fim: presas pelas próprias peças");

    // partida: a mesa 1, do primeiro lance ao último
    Partida m = nova_partida();
    int aceitos = 0;
    int em_andamento = 0;
    for (const std::string& texto : MESA_1) {
        if (situacao(m) == EM_ANDAMENTO) em_andamento++;
        if (jogar(m, lance(texto))) aceitos++;
    }
    confere(aceitos == 39, "partida: os 39 lances da mesa 1 valem");
    confere(em_andamento == 39, "partida: antes de cada lance, ela está em andamento");
    confere(situacao(m) == VITORIA_BRANCAS, "partida: depois do lance 39, vitória das brancas");
    confere(contar(m, PEAO_PRETO) == 1 && contar(m, DAMA_BRANCA) == 2,
            "partida: sobra um peão preto, e as brancas têm duas damas");
    Partida ultima = posicao(BRANCAS, {{22, PEAO_BRANCO}, {18, PEAO_PRETO}});
    confere(jogar(ultima, lance("22x15")) && situacao(ultima) == VITORIA_BRANCAS,
            "partida: tomar a última peça também encerra");

    // inválido: depois do fim, e entradas ruins no meio
    std::vector<std::string> parado = m.tabuleiro;
    confere(!jogar(m, lance("20-24")) && !jogar(m, lance("20x27")) && !jogar(m, lance("24-19")),
            "inválido: depois do fim, nenhum lance vale");
    confere(m.tabuleiro == parado && situacao(m) == VITORIA_BRANCAS, "inválido: e o resultado não muda");
    Partida r = nova_partida();
    Lance x;
    confere(!de_texto("abc", x), "inválido: abc não é lance");
    confere(!jogar(r, lance("22-15")) && vez(r) == BRANCAS && situacao(r) == EM_ANDAMENTO,
            "inválido: 22-15 é recusado, e a partida continua");
    return resumo();
}
