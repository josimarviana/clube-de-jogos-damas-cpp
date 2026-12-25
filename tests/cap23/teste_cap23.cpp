// Testes do cap. 23: por que um lance foi recusado (conferir.h) e como pedir de novo.
#include "conferir.h"
#include "confere.h"
#include "posicao.h"
#include <iostream>
#include <sstream>

bool igual(const Partida& a, const Partida& b) {
    return a.tabuleiro == b.tabuleiro && a.vez == b.vez
        && a.historico.size() == b.historico.size() && a.antes.size() == b.antes.size()
        && a.empate_combinado == b.empate_combinado;
}

// A recusa, com uma ficha qualquer.
Recusa recusa_de(const Partida& p, const std::string& texto) {
    Lance x;
    return conferir_lance(p, texto, x);
}

// Todos os textos têm a mesma recusa?
bool todos(const Partida& p, const std::vector<std::string>& textos, Recusa esperada) {
    for (const std::string& texto : textos) {
        if (recusa_de(p, texto) != esperada) {
            std::cout << "       diferente em: " << texto << "\n";
            return false;
        }
    }
    return true;
}

// Chama pedir_numero com o texto como teclado e guarda o que ela escreveu na tela.
bool pedir(const std::string& digitado, int& numero, std::string& tela, std::string& resto) {
    std::istringstream entrada(digitado);
    std::ostringstream falsa;
    std::streambuf* tela_de_verdade = std::cout.rdbuf(falsa.rdbuf());
    bool conseguiu = pedir_numero(entrada, "semente: ", numero);
    std::cout.rdbuf(tela_de_verdade);
    tela = falsa.str();
    resto = "";
    std::getline(entrada, resto);
    return conseguiu;
}

int vezes_que_aparece(const std::string& texto, const std::string& parte) {
    int n = 0;
    for (size_t i = texto.find(parte); i != std::string::npos; i = texto.find(parte, i + 1)) {
        n++;
    }
    return n;
}

int main() {
    Partida p = nova_partida();
    // Uma captura: 22x15 toma a 18.
    Partida c = posicao(BRANCAS, {{22, PEAO_BRANCO}, {18, PEAO_PRETO}, {1, PEAO_PRETO}});

    // ---------- forma ----------
    confere(todos(p, {"22-x", "22", "22-", "-18", "22--18", "22-18-", "a-b"}, NAO_E_LANCE)
                && recusa_de(p, "22-18") == ACEITO,
            "forma: 22-x, 22, 22-, -18, 22--18, 22-18- e a-b não são lances");
    confere(todos(p, {"22-18-14", "22-18x9", "22x18-9"}, NAO_E_LANCE) && recusa_de(p, "99-1") != NAO_E_LANCE,
            "forma: três casas com - e sinais misturados não são lances");
    confere(todos(p, {"", " ", "asdfghjkl", "22 18", "22-18 ", "22-é"}, NAO_E_LANCE) && recusa_de(p, "22-18") == ACEITO,
            "forma: vazio, espaços e a mão no teclado não são lances");

    // ---------- casas ----------
    confere(todos(p, {"99-1", "22-40", "0-4", "33-1", "22-0"}, CASA_NAO_EXISTE), "casas: 99-1, 22-40, 0-4, 33-1 e 22-0 têm a forma, e a casa não existe");
    confere(todos(p, {"99999999999999999999-1", "22-99999999999999999999"}, CASA_NAO_EXISTE),
            "casas: um número enorme não derruba o programa");
    confere(todos(p, {"22x15x99", "99x1x2"}, CASA_NAO_EXISTE), "casas: também numa cadeia de capturas");

    // ---------- origem ----------
    confere(todos(p, {"18-14", "13-9", "17x10"}, CASA_VAZIA), "origem: 18-14 na abertura sai de uma casa vazia");
    confere(todos(p, {"9-13", "12-16"}, PECA_DO_OUTRO), "origem: 9-13 na abertura é peça das pretas");
    Partida pretas = nova_partida();
    jogar(pretas, lance("22-18"));
    confere(recusa_de(pretas, "23-19") == PECA_DO_OUTRO && recusa_de(pretas, "9-13") == ACEITO,
            "origem: depois de 22-18, quem joga são as pretas");
    Partida damas = posicao(BRANCAS, {{14, DAMA_BRANCA}, {1, DAMA_PRETA}});
    confere(recusa_de(damas, "14-10") == ACEITO && recusa_de(damas, "1-5") == PECA_DO_OUTRO,
            "origem: as damas também têm dono");

    // ---------- sinal ----------
    confere(recusa_de(p, "22x18") == SINAL_TROCADO, "sinal: 22x18 devia ser 22-18");
    confere(recusa_de(c, "22-15") == SINAL_TROCADO, "sinal: 22-15 devia ser 22x15");

    // ---------- regra ----------
    confere(todos(p, {"22-19", "22-26", "22-14", "25-21", "22-22"}, NAO_VALE), "regra: a peça é sua, e o lance não está na lista");
    Partida combinada = nova_partida();
    combinar_empate(combinada);
    confere(recusa_de(combinada, "22-18") == NAO_VALE, "regra: depois do empate, nenhum lance vale");

    // ---------- ordem ----------
    confere(recusa_de(p, "99-x") == NAO_E_LANCE && recusa_de(p, "18-40") == CASA_NAO_EXISTE
                && recusa_de(p, "18x14") == CASA_VAZIA && recusa_de(p, "9x13") == PECA_DO_OUTRO,
            "ordem: com dois problemas, responde o primeiro: forma, casas, origem, sinal");

    // ---------- o lance que volta ----------
    Lance x;
    confere(conferir_lance(c, "22x15", x) == ACEITO && x.origem == 22 && x.destino == 15
                && x.capturadas == std::vector<int>{18},
            "aceito: o lance vem da lista, com a peça capturada");
    confere(jogar(c, x) && na_casa(c, 15) == PEAO_BRANCO && na_casa(c, 18) == VAZIA, "aceito: a jogar aceita o que a conferir_lance aceitou");
    Lance antigo = lance("23-19");
    bool intacto = true;
    for (const std::string& texto : {"22-x", "99-1", "18-14", "9-13", "22x18", "22-19"}) {
        intacto = intacto && conferir_lance(p, texto, antigo) != ACEITO && antigo.origem == 23 && antigo.destino == 19;
    }
    confere(intacto && conferir_lance(p, "22-18", antigo) == ACEITO && antigo.origem == 22, "recusado: a ficha do lance não muda");
    confere(recusa_de(p, "22-18") == ACEITO && recusa_de(p, "99-1") == CASA_NAO_EXISTE && igual(p, nova_partida()),
            "conferir não muda a partida");

    // ---------- explicar ----------
    std::vector<std::string> frases = {explicar(NAO_E_LANCE), explicar(CASA_NAO_EXISTE), explicar(CASA_VAZIA),
                                       explicar(PECA_DO_OUTRO), explicar(SINAL_TROCADO), explicar(NAO_VALE)};
    bool todas = true;
    for (int i = 0; i < (int)frases.size(); i++) {
        todas = todas && !frases[i].empty();
        for (int j = 0; j < i; j++) {
            todas = todas && frases[i] != frases[j];
        }
    }
    confere(todas, "explicar: cada recusa tem a sua frase, e nenhuma se repete");
    confere(todas && explicar(ACEITO).empty(), "explicar: ACEITO não tem o que explicar");

    // ---------- pedir_numero ----------
    int numero = 7;
    std::string tela, resto;
    confere(pedir("9\n22-18\n", numero, tela, resto) && numero == 9 && resto == "22-18" && vezes_que_aparece(tela, "semente: ") == 1,
            "pedir: lê o 9, pergunta uma vez e deixa o 22-18 para depois");
    numero = 7;
    confere(pedir("nove\n22-x\n-5\n\n12 13\n9\n", numero, tela, resto) && numero == 9 && vezes_que_aparece(tela, "semente: ") == 6,
            "pedir: recusa nove, 22-x, -5, a linha em branco e 12 13, e pergunta de novo a cada vez");
    numero = 7;
    confere(pedir("  0  \n", numero, tela, resto) && numero == 0, "pedir: zero é um número, e os espaços em volta não contam");
    numero = 7;
    confere(pedir("99999999999999999999\n9999", numero, tela, resto) && numero == 9999, "pedir: recusa um número enorme sem cair, e aceita 9999");
    numero = 7;
    confere(!pedir("nove\n", numero, tela, resto) && numero == 7 && vezes_que_aparece(tela, "semente: ") >= 1,
            "pedir: se a entrada acaba, devolve false e não muda o número");
    return resumo();
}
