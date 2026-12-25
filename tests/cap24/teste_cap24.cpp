// Testes do cap. 24: a captura obrigatória. Você escreve os seus em programas/cap24-testes.cpp; estes são os do autor.
// Nenhuma posição tem segunda captura: a cadeia, a maioria e a dama que voa são dos caps. 29 e 30,
// e estes testes têm de continuar valendo depois delas.
#include "confere.h"
#include "posicao.h"
#include <fstream>

using Lista = std::vector<std::string>;

// Os dois jeitos de perguntar recusam o lance, e a partida fica como estava.
bool recusa_sem_mudar(const Partida& p, const std::string& texto) {
    Partida q = p;
    return !eh_legal(p, lance(texto)) && !jogar(q, lance(texto)) && q.tabuleiro == p.tabuleiro
        && q.vez == p.vez && q.historico.size() == p.historico.size() && q.antes.size() == p.antes.size();
}

// Joga os textos em ordem; false se algum for recusado.
bool jogar_todos(Partida& p, const Lista& textos) {
    for (const std::string& texto : textos) {
        if (!jogar(p, lance(texto))) return false;
    }
    return true;
}

long contar_a_frente(const Partida& p, int lances) {
    if (lances == 0) return 1;
    long total = 0;
    for (const Lance& x : lances_legais(p)) {
        Partida q = p;
        jogar(q, x);
        total += contar_a_frente(q, lances - 1);
    }
    return total;
}

int main() {
    // a regra
    Partida caderno = posicao(BRANCAS, {{18, PEAO_BRANCO}, {21, PEAO_BRANCO}, {15, PEAO_PRETO}, {1, PEAO_PRETO}});
    confere(legais_em_texto(caderno) == Lista{"18x11"}, "regra: podia capturar, então só a captura vale");
    confere(recusa_sem_mudar(caderno, "21-17"), "regra: 21-17 é recusado, e nada muda na partida");
    confere(recusa_sem_mudar(caderno, "18-14"), "regra: a peça que captura também não pode só andar");
    Partida livre = posicao(BRANCAS, {{18, PEAO_BRANCO}, {21, PEAO_BRANCO}, {1, PEAO_PRETO}});
    confere(legais_em_texto(livre) == Lista({"18-14", "18-15", "21-17"}), "regra: sem captura, todos os passos continuam valendo");
    Partida pretas = posicao(PRETAS, {{15, PEAO_PRETO}, {1, PEAO_PRETO}, {18, PEAO_BRANCO}, {32, PEAO_BRANCO}});
    confere(legais_em_texto(pretas) == Lista{"15x22"}, "regra: as pretas também são obrigadas");

    // mais de uma captura
    Partida duas = posicao(BRANCAS, {{22, PEAO_BRANCO}, {23, PEAO_BRANCO}, {21, PEAO_BRANCO}, {18, PEAO_PRETO}, {1, PEAO_PRETO}});
    confere(legais_em_texto(duas) == Lista({"22x15", "23x14"}), "duas: a mesma peça tomada por duas, as duas valem");
    Partida garfo = posicao(BRANCAS, {{22, PEAO_BRANCO}, {30, PEAO_BRANCO}, {17, PEAO_PRETO}, {18, PEAO_PRETO}});
    confere(legais_em_texto(garfo) == Lista({"22x13", "22x15"}), "duas: a mesma peça com duas capturas, as duas valem");
    Partida longe = posicao(BRANCAS, {{21, PEAO_BRANCO}, {24, PEAO_BRANCO}, {32, PEAO_BRANCO}, {17, PEAO_PRETO}, {20, PEAO_PRETO}, {19, PEAO_PRETO}});
    confere(legais_em_texto(longe) == Lista({"21x14", "24x15"}), "duas: peças diferentes, capturas diferentes, as duas valem");

    // casos de borda
    Partida atras = posicao(BRANCAS, {{14, PEAO_BRANCO}, {32, PEAO_BRANCO}, {18, PEAO_PRETO}, {2, PEAO_PRETO}});
    confere(legais_em_texto(atras) == Lista{"14x23"}, "borda: a captura para trás também obriga");
    Partida outro = posicao(BRANCAS, {{18, PEAO_BRANCO}, {30, PEAO_BRANCO}, {15, PEAO_PRETO}, {11, PEAO_PRETO}});
    confere(eh_legal(outro, lance("30-26")), "borda: a captura que é do adversário não obriga você");
    Partida canto = posicao(BRANCAS, {{16, PEAO_BRANCO}, {30, PEAO_BRANCO}, {12, PEAO_PRETO}, {1, PEAO_PRETO}});
    confere(eh_legal(canto, lance("30-26")), "borda: a peça na beira do tabuleiro não se toma, e não obriga");
    Partida dama = posicao(BRANCAS, {{29, DAMA_BRANCA}, {32, PEAO_BRANCO}, {25, PEAO_PRETO}, {1, PEAO_PRETO}});
    confere(eh_legal(dama, lance("29x22")) && recusa_sem_mudar(dama, "32-28"), "borda: a captura da dama também obriga");
    Partida toma_dama = posicao(BRANCAS, {{22, PEAO_BRANCO}, {30, PEAO_BRANCO}, {18, DAMA_PRETA}});
    confere(legais_em_texto(toma_dama) == Lista{"22x15"}, "borda: a dama do adversário também é captura");
    Partida presa = posicao(PRETAS, {{20, PEAO_PRETO}, {24, PEAO_BRANCO}, {27, PEAO_BRANCO}});
    confere(lances_legais(presa).empty() && situacao(presa) == VITORIA_BRANCAS, "borda: lista vazia continua vazia, e a partida acaba");

    // o resto do motor
    Partida p = nova_partida();
    confere(jogar_todos(p, {"22-18", "11-15"}) && recusa_sem_mudar(p, "21-17") && legais_em_texto(p) == Lista{"18x11"},
            "partida: depois de 22-18 11-15, as brancas têm de tomar");
    confere(jogar(p, lance("18x11")) && legais_em_texto(p) == Lista({"7x16", "8x15"}),
            "partida: as pretas têm duas retomadas, e mais nada");
    confere(desfazer(p) && recusa_sem_mudar(p, "21-17"), "partida: desfazer traz a obrigação de volta");
    bool so_toma = true;
    for (unsigned semente = 1; semente <= 50; semente++) {
        semear(semente);
        so_toma = so_toma && !lance_do_computador(duas, 0).capturadas.empty();
    }
    confere(so_toma, "computador: em 50 sorteios, sempre captura");
    combinar_empate(duas);
    confere(lances_legais(duas).empty(), "empate combinado: nem a captura vale mais");

    // o programa inteiro
    std::ifstream mesa("../examples/partidas/mesa-1.txt");
    Partida m = nova_partida();
    std::string texto;
    int jogados = 0;
    while (mesa >> texto && jogar(m, lance(texto))) jogados++;
    confere(jogados == 39 && situacao(m) == VITORIA_BRANCAS, "mesa 1: os 39 lances da Ana e da Carla continuam valendo");
    Partida n = nova_partida();
    confere(contar_a_frente(n, 1) == 7 && contar_a_frente(n, 2) == 49 && contar_a_frente(n, 3) == 302,
            "contagem: 7, 49 e 302 caminhos nos três primeiros lances");
    return resumo();
}
