// Testes do cap. 21: desfazer. Os comandos em texto são conferidos com os arquivos .entrada e .saida.
#include "confere.h"
#include "posicao.h"
#include <fstream>

// As duas partidas estão no mesmo ponto? Olha o tabuleiro, a vez e o tamanho dos registros.
bool igual(const Partida& a, const Partida& b) {
    return a.tabuleiro == b.tabuleiro && a.vez == b.vez
        && a.historico.size() == b.historico.size() && a.antes.size() == b.antes.size();
}

int main() {
    Partida p = nova_partida();
    Partida inicio = p;
    jogar(p, lance("22-18"));
    Partida depois_do_primeiro = p;
    jogar(p, lance("11-15"));
    confere(desfazer(p), "normal: desfazer o último lance");
    confere(p.tabuleiro == depois_do_primeiro.tabuleiro && vez(p) == PRETAS, "normal: voltou para depois de 22-18");
    confere(p.historico.size() == 1, "normal: o histórico encolheu");
    confere(p.antes.size() == 1, "normal: a pilha de tabuleiros encolheu junto");
    confere(p.historico.size() == 1 && para_texto(p.historico[0]) == "22-18", "normal: quem saiu foi o último, e não o primeiro");
    confere(jogar(p, lance("9-13")) && p.historico.size() == 2, "normal: depois de desfazer, outro lance vale");
    confere(desfazer(p) && igual(p, depois_do_primeiro), "normal: e ele também se desfaz");

    // sem lances
    Partida nova = nova_partida();
    confere(!desfazer(nova), "limite: sem lances, não há o que desfazer");
    confere(igual(nova, inicio), "limite: e nada muda, nem a vez");
    confere(desfazer(p) && !desfazer(p), "inválido: desfazer mais vezes que os lances para no começo");
    confere(igual(p, inicio), "limite: tudo desfeito é a posição inicial");

    // a peça tomada e o peão que virou dama
    Partida toma = posicao(BRANCAS, {{22, PEAO_BRANCO}, {18, PEAO_PRETO}, {1, PEAO_PRETO}});
    Partida antes_de_tomar = toma;
    confere(jogar(toma, lance("22x15")) && na_casa(toma, 18) == VAZIA && desfazer(toma) && igual(toma, antes_de_tomar),
            "captura: a peça tomada volta ao tabuleiro");
    Partida coroa = posicao(BRANCAS, {{5, PEAO_BRANCO}, {32, PEAO_PRETO}});
    confere(jogar(coroa, lance("5-1")) && na_casa(coroa, 1) == DAMA_BRANCA && desfazer(coroa) && na_casa(coroa, 5) == PEAO_BRANCO,
            "coroação: a dama volta a ser peão");
    Partida ultima = posicao(BRANCAS, {{22, PEAO_BRANCO}, {18, PEAO_PRETO}});
    confere(jogar(ultima, lance("22x15")) && situacao(ultima) == VITORIA_BRANCAS && desfazer(ultima) && situacao(ultima) == EM_ANDAMENTO,
            "fim: desfazer o lance que venceu reabre a partida");

    // o que não entra na conta
    Partida recusa = depois_do_primeiro;
    confere(!jogar(recusa, lance("22-18")) && desfazer(recusa) && igual(recusa, inicio), "recusado: o lance que não valeu não se desfaz");
    Partida original = depois_do_primeiro;
    Partida copia = original;
    confere(desfazer(copia) && original.historico.size() == 1 && vez(original) == PRETAS, "cópia: desfazer na cópia não mexe na original");

    // a mesa 1 inteira, para a frente e para trás
    std::ifstream arquivo("../examples/partidas/mesa-1.txt");
    std::string texto;
    Partida mesa = nova_partida();
    std::vector<Partida> fotos;
    bool jogou = true;
    while (arquivo >> texto) {
        fotos.push_back(mesa);
        jogou = jogou && jogar(mesa, lance(texto));
    }
    bool voltou = jogou && fotos.size() == 39;
    for (int i = (int)fotos.size() - 1; i >= 0 && voltou; i--) {
        voltou = desfazer(mesa) && igual(mesa, fotos[i]);
    }
    confere(voltou, "mesa 1: os 39 lances se desfazem, um por um");
    return resumo();
}
