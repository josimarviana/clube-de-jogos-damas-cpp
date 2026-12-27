// teste-mesa.cpp: o que um clique quer dizer, sem abrir janela e sem o seu motor.
//   bash gui/testar.sh
#include "../mesa.h"
#include "confere.h"
#include "motor-de-mentira.h"
using namespace std;
using namespace tela;

Lance lance(int origem, vector<int> paradas, int destino, vector<int> capturadas) {
    Lance x;
    x.origem = origem;
    x.paradas = paradas;
    x.destino = destino;
    x.capturadas = capturadas;
    return x;
}

// Uma mesa nova, com estes lances valendo.
Mesa mesa_com(const vector<Lance>& legais, int nivel = PESSOA) {
    legais_de_mentira = legais;
    situacao_de_mentira = EM_ANDAMENTO;
    vantagem_das_pretas = 0;
    return nova_mesa(nivel);
}

int lances_jogados(const Mesa& mesa) {
    return (int)mesa.partida.historico.size();
}

void testar_pontos() {
    confere(casa_no_ponto(0, 0, 76, false) == 0, "o canto de cima à esquerda é casa clara");
    confere(casa_no_ponto(76, 0, 76, false) == 1, "76 pixels para a direita começa a casa 1");
    confere(casa_no_ponto(75, 0, 76, false) == 0, "um pixel antes ainda é a casa clara");
    confere(casa_no_ponto(2 * 76 + 30, 5 * 76 + 30, 76, false) == 22, "linha 5, coluna 2 é a 22");
    confere(casa_no_ponto(-20, 76 + 10, 76, false) == 0, "à esquerda do tabuleiro não há casa");
    confere(casa_no_ponto(80, -5, 76, false) == 0, "acima do tabuleiro não há casa");
    confere(casa_no_ponto(8 * 76, 76, 76, false) == 0, "à direita do tabuleiro não há casa");
    confere(casa_no_ponto(76, 0, 76, true) == 32, "com o tabuleiro virado, ali fica a 32");
}

void testar_escolha() {
    vector<Lance> dois = {lance(22, {}, 17, {}), lance(22, {}, 18, {})};
    Mesa mesa = mesa_com(dois);
    clicar(mesa, 22);
    confere(mesa.caminho == vector<int>{22}, "o primeiro clique escolhe a peça");
    confere(proximas_casas(mesa) == vector<int>({17, 18}), "a peça escolhida mostra aonde pode ir");
    clicar(mesa, 22);
    confere(mesa.caminho.empty(), "clicar de novo na peça solta");
    confere(lances_jogados(mesa) == 0, "soltar a peça não é um lance");
    clicar(mesa, 21);
    confere(mesa.caminho.empty() && mesa.recado == "a 21 não tem para onde ir", "peça presa: diz qual");
    clicar(mesa, 9);
    confere(mesa.recado == "a vez é das brancas", "peça do outro: diz de quem é a vez");
    clicar(mesa, 14);
    confere(mesa.recado.empty(), "casa vazia não é erro: o recado some");

    mesa = mesa_com({lance(23, {}, 14, {18})});
    clicar(mesa, 22);
    confere(mesa.recado == "outra peça tem de capturar", "com captura obrigatória, explica");
    confere(pecas_que_tomam(mesa) == vector<int>{23}, "e diz qual peça captura");
}

void testar_lance() {
    vector<Lance> tres = {lance(22, {}, 17, {}), lance(22, {}, 18, {}),
                          lance(23, {}, 18, {})};
    Mesa mesa = mesa_com(tres);
    clicar(mesa, 22);
    clicar(mesa, 18);
    confere(lances_jogados(mesa) == 1, "o segundo clique joga");
    confere(mesa.partida.historico[0].origem == 22, "e joga a peça escolhida");
    confere(mesa.caminho.empty(), "depois do lance, nada fica escolhido");

    mesa = mesa_com({lance(22, {}, 17, {}), lance(23, {}, 18, {})});
    clicar(mesa, 22);
    clicar(mesa, 23);
    confere(mesa.caminho == vector<int>{23}, "clicar em outra peça troca a escolha");
    clicar(mesa, 12);
    confere(mesa.caminho.empty() && lances_jogados(mesa) == 0, "destino que não vale: solta, sem jogar");

    situacao_de_mentira = VITORIA_PRETAS;
    clicar(mesa, 22);
    confere(mesa.caminho.empty(), "partida terminada: o clique não faz nada");
}

void testar_cadeia() {
    // Duas cadeias saem da 22 e chegam à 13, uma por cada lado.
    vector<Lance> cadeias = {lance(22, {15, 6}, 13, {18, 10, 9}), lance(22, {31, 6}, 13, {26, 10, 9})};
    Mesa mesa = mesa_com(cadeias);
    clicar(mesa, 22);
    confere(proximas_casas(mesa) == vector<int>({15, 31}), "a cadeia mostra só a próxima parada");
    clicar(mesa, 13);
    confere(lances_jogados(mesa) == 0, "pular as paradas não joga: há dois caminhos");
    clicar(mesa, 22);
    clicar(mesa, 31);
    confere(lances_jogados(mesa) == 0 && mesa.recado == "continue a captura", "no meio da cadeia, ainda não é lance");
    clicar(mesa, 6);
    clicar(mesa, 13);
    confere(lances_jogados(mesa) == 1 && mesa.partida.historico[0].paradas[0] == 31, "a cadeia jogada é a que foi clicada");

    // A dama dá a volta e para na casa de onde saiu.
    mesa = mesa_com({lance(22, {15, 24, 31}, 22, {18, 19, 27, 26})});
    clicar(mesa, 22);
    clicar(mesa, 15);
    clicar(mesa, 24);
    clicar(mesa, 31);
    clicar(mesa, 22);
    confere(lances_jogados(mesa) == 1, "a cadeia pode acabar na casa de onde saiu");
}

void testar_computador() {
    Mesa mesa = mesa_com({lance(22, {}, 18, {})}, 0);
    passar_o_tempo(mesa, 10.0);
    confere(mesa.hora_de_jogar < 0, "na vez da pessoa, o computador não marca hora");
    clicar(mesa, 22);
    clicar(mesa, 18);
    legais_de_mentira = {lance(11, {}, 15, {})};
    passar_o_tempo(mesa, 20.0);
    confere(lances_jogados(mesa) == 1, "o computador não responde no mesmo quadro");
    clicar(mesa, 11);
    confere(mesa.caminho.empty(), "ninguém mexe nas peças do computador");
    passar_o_tempo(mesa, 20.0 + PAUSA / 2);
    confere(lances_jogados(mesa) == 1, "no meio da pausa, ele ainda espera");
    passar_o_tempo(mesa, 20.0 + PAUSA);
    confere(lances_jogados(mesa) == 2, "acabou a pausa, ele joga");
    passar_o_tempo(mesa, 30.0);
    confere(lances_jogados(mesa) == 2, "e joga uma vez só");

    voltar(mesa);
    confere(lances_jogados(mesa) == 0 && vez(mesa.partida) == BRANCAS, "desfazer volta o dele e o seu");
    voltar(mesa);
    confere(mesa.recado == "não há lance para desfazer", "sem histórico, desfazer explica");

    mesa = mesa_com({lance(22, {}, 18, {})}, 0);
    clicar(mesa, 22);
    clicar(mesa, 18);
    passar_o_tempo(mesa, 1.0);
    voltar(mesa);
    passar_o_tempo(mesa, 9.0);
    confere(lances_jogados(mesa) == 0, "desfazer na pausa cancela a resposta");

    clicar(mesa, 22);
    clicar(mesa, 18);
    passar_o_tempo(mesa, 9.0);
    mesa.nivel_das_pretas = PESSOA;
    passar_o_tempo(mesa, 9.1);
    mesa.nivel_das_pretas = 0;
    passar_o_tempo(mesa, 50.0);
    confere(lances_jogados(mesa) == 1, "trocar quem joga no meio da pausa recomeça a pausa");
    legais_de_mentira = {};
    mesa.hora_de_jogar = -1;
    passar_o_tempo(mesa, 10.0);
    passar_o_tempo(mesa, 11.0);
    confere(mesa.nivel_das_pretas == PESSOA && !mesa.recado.empty(), "motor sem lance_do_computador: avisa e desiste");
}

void testar_empate() {
    Mesa mesa = mesa_com({lance(22, {}, 18, {})}, 1);
    vantagem_das_pretas = 1;
    pedir_empate(mesa);
    confere(situacao(mesa.partida) == EM_ANDAMENTO && !mesa.recado.empty(), "na frente, o computador não aceita empate");
    vantagem_das_pretas = 0;
    pedir_empate(mesa);
    confere(situacao(mesa.partida) == EMPATE, "sem vantagem, ele aceita");

    mesa = mesa_com({lance(22, {}, 18, {})});
    vantagem_das_pretas = 5;
    pedir_empate(mesa);
    confere(situacao(mesa.partida) == EMPATE, "entre pessoas, o empate é combinado na mesa");
}

int main() {
    testar_pontos();
    testar_escolha();
    testar_lance();
    testar_cadeia();
    testar_computador();
    testar_empate();
    return resumo();
}
