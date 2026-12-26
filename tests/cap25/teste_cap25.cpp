// Testes do cap. 25: posições em texto. Rode da pasta tests/ (os arquivos estão em cap25/).
#include "confere.h"
#include "posicao.h"
#include "posicoes.h"
#include <sstream>
using namespace std;

const string VAZIO = "........\n........\n........\n........\n........\n........\n........\n";   // sete linhas
const string BOA = "vez brancas\n.p......\n........\n........\n........\n...p....\n..b.....\n........\n........\n";

struct Leitura {
    ErroDePosicao erro;
    int linha = -1;
    Partida p;
};

// Lê o texto por cima de uma partida já começada, para ver se ela muda.
Leitura ler(const string& texto) {
    Leitura x;
    x.p = nova_partida();
    istringstream entrada(texto);
    x.erro = ler_posicao(entrada, x.p, x.linha);
    return x;
}

bool intacta(const Partida& p) {
    return p.tabuleiro == nova_partida().tabuleiro && vez(p) == BRANCAS;
}

// O erro certo, na linha certa, e a partida de antes sem mudar nada.
bool recusa(const string& texto, ErroDePosicao erro, int linha) {
    Leitura x = ler(texto);
    return x.erro == erro && x.linha == linha && intacta(x.p);
}

int main() {
    // ---------- o arquivo ----------
    Partida p;
    int linha = -1;
    bool leu = carregar_posicao("cap25/problema01.txt", p);
    confere(leu, "arquivo: carregar o problema 01");
    vector<string> esperado = {"22x15"};
    confere(leu && vez(p) == BRANCAS && legais_em_texto(p) == esperado, "arquivo: as brancas jogam e só têm 22x15");
    Partida q = nova_partida();
    confere(abrir_posicao("cap25/problema01.txt", q, linha) == POSICAO_LIDA && q.tabuleiro == p.tabuleiro && linha == 10,
            "arquivo: a abrir_posicao lê a mesma posição, em 10 linhas");
    q = nova_partida();
    confere(abrir_posicao("cap25/nao-existe.txt", q, linha) == NAO_ABRIU && linha == 0 && intacta(q),
            "arquivo que não existe: NAO_ABRIU, linha 0, e a partida continua igual");
    confere(!carregar_posicao("cap25/nao-existe.txt", q) && intacta(q), "arquivo que não existe: a carregar_posicao devolve false");
    confere(!carregar_posicao("cap25/so-comentarios.txt", q) && intacta(q), "arquivo só com comentários: não vale, e nada muda");
    confere(!carregar_posicao("cap25/linha-curta.txt", q) && intacta(q), "arquivo com uma linha de 7 letras: não vale, e nada muda");
    confere(!carregar_posicao("cap25/peca-em-casa-clara.txt", q) && intacta(q), "arquivo com peça em casa clara: não vale, e nada muda");

    // ---------- o que vale ----------
    Leitura x = ler(BOA);
    confere(x.erro == POSICAO_LIDA && x.linha == 9 && na_casa(x.p, 1) == PEAO_PRETO && na_casa(x.p, 18) == PEAO_PRETO
            && na_casa(x.p, 22) == PEAO_BRANCO && contar(x.p, VAZIA) == 61, "texto: cada peça na sua casa, e o resto vazio");
    x = ler("vez pretas\n.p......\n" + VAZIO);
    confere(x.erro == POSICAO_LIDA && vez(x.p) == PRETAS, "vez pretas: quem joga são as pretas");
    x = ler("\n# título\n\nvez brancas\n# no meio\n.P......\n\n" + VAZIO + "# no fim\n\n");
    confere(x.erro == POSICAO_LIDA && na_casa(x.p, 1) == DAMA_PRETA && x.linha == 16,
            "comentários e linhas em branco não contam, em qualquer lugar");
    x = ler("vez brancas\n.B......\n........\n........\n........\n........\n........\n........\nP.......");
    confere(x.erro == POSICAO_LIDA && na_casa(x.p, 1) == DAMA_BRANCA && na_casa(x.p, 29) == DAMA_PRETA,
            "damas nas pontas, e a última linha sem Enter");
    x = ler("vez brancas\r\n.p......\r\n........\r\n........\r\n........\r\n........\r\n........\r\n........\r\nb.......\r\n");
    confere(x.erro == POSICAO_LIDA && na_casa(x.p, 29) == PEAO_BRANCO && (int)x.p.tabuleiro[0].size() == TAMANHO,
            "arquivo do Windows: o \\r do fim da linha não conta");
    x = ler("vez brancas  \n.p...... \n" + VAZIO);
    confere(x.erro == POSICAO_LIDA && (int)x.p.tabuleiro[0].size() == TAMANHO, "espaços no fim da linha não contam");
    Leitura jogada;
    jogada.p = nova_partida();
    jogar(jogada.p, lance("22-18"));
    istringstream boa(BOA);
    jogada.erro = ler_posicao(boa, jogada.p, jogada.linha);
    confere(jogada.erro == POSICAO_LIDA && jogada.p.historico.empty() && !desfazer(jogada.p), "a posição lida começa sem histórico");

    // ---------- o que não vale, e em que linha ----------
    confere(recusa("", FALTA_LINHA, 0), "texto vazio: FALTA_LINHA, linha 0");
    confere(recusa("vez azuis\n.p......\n" + VAZIO, VEZ_ERRADA, 1), "vez azuis: VEZ_ERRADA");
    confere(recusa(".p......\n" + VAZIO, VEZ_ERRADA, 1), "esqueceu a linha da vez: VEZ_ERRADA");
    confere(recusa("# a\n\nvez brancas\n.p......\n.......\n" + VAZIO, TAMANHO_ERRADO, 5), "7 letras: TAMANHO_ERRADO, e a linha conta os comentários");
    confere(recusa("vez brancas\n.p.......\n" + VAZIO, TAMANHO_ERRADO, 2), "9 letras: TAMANHO_ERRADO");
    confere(recusa("vez brancas\n.x......\n" + VAZIO, LETRA_ESTRANHA, 2), "a letra x: LETRA_ESTRANHA");
    confere(recusa("vez brancas\np.......\n" + VAZIO, CASA_CLARA, 2), "peça na primeira casa, que é clara: CASA_CLARA");
    confere(recusa("vez brancas\n.b......\n" + VAZIO, PEAO_NO_FIM, 2), "peão branco nas casas 1 a 4: PEAO_NO_FIM");
    confere(recusa("vez brancas\n" + VAZIO + "p.......\n", PEAO_NO_FIM, 9), "peão preto nas casas 29 a 32: PEAO_NO_FIM");
    confere(recusa("vez brancas\n" + VAZIO, FALTA_LINHA, 8), "sete linhas de tabuleiro: FALTA_LINHA, e nada muda");
    confere(recusa(BOA + "........\n", SOBRA_LINHA, 10), "nove linhas de tabuleiro: SOBRA_LINHA");
    confere(recusa("vez brancas\n.......\np.......\n" + VAZIO, TAMANHO_ERRADO, 2), "dois erros: responde o primeiro");

    // ---------- as frases ----------
    vector<string> frases;
    for (ErroDePosicao erro : {NAO_ABRIU, VEZ_ERRADA, TAMANHO_ERRADO, LETRA_ESTRANHA, CASA_CLARA, PEAO_NO_FIM, FALTA_LINHA, SOBRA_LINHA}) {
        frases.push_back(explicar_posicao(erro));
    }
    sort(frases.begin(), frases.end());
    bool todas = !frases[0].empty() && explicar_posicao(POSICAO_LIDA).empty();
    for (int i = 1; i < (int)frases.size(); i++) {
        todas = todas && frases[i] != frases[i - 1];
    }
    confere(todas, "explicar: uma frase diferente para cada erro, e nenhuma quando deu certo");
    return resumo();
}
