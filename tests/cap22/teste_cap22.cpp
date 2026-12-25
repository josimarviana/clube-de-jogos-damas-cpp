// Testes do cap. 22: o contrato motor.h, o empate combinado e as funções de texto num lugar só.
#include "comandos.h"
#include "confere.h"
#include "posicao.h"

bool igual(const Partida& a, const Partida& b) {
    return a.tabuleiro == b.tabuleiro && a.vez == b.vez
        && a.historico.size() == b.historico.size() && a.antes.size() == b.antes.size()
        && a.empate_combinado == b.empate_combinado;
}

int main() {
    // ---------- comandos.h: as quatro funções do cap. 21, agora ligadas ao teste ----------
    confere(palavras("  jogar   22-18 ") == std::vector<std::string>{"jogar", "22-18"} && palavras("   ").empty(),
            "comandos: palavras separa a linha, e a linha em branco não tem nenhuma");
    std::string digitado = "Ver 22X18";
    confere(minusculas(digitado) == "ver 22x18" && digitado == "Ver 22X18", "comandos: minusculas não muda o original");
    int numero = 7;
    confere(ler_numero("12", numero) && numero == 12, "comandos: ler_numero preenche o número");
    numero = 7;
    confere(!ler_numero("tres", numero) && !ler_numero("3x", numero) && !ler_numero("", numero)
                && !ler_numero("99999999999", numero) && numero == 7,
            "comandos: ler_numero recusa tres, 3x, vazio e 99999999999, e não mexe no número");
    Comando comando = interpretar("Jogar 22X18");
    confere(comando.nome == "jogar" && comando.lance == "22x18", "comandos: interpretar entende Jogar 22X18");
    comando = interpretar("desfazer 3");
    confere(comando.nome == "desfazer" && comando.vezes == 3, "comandos: interpretar entende desfazer 3");
    confere(interpretar("desfazer tres").nome == "?" && interpretar("desfazer, era 21-17").nome == "?",
            "comandos: interpretar recusa desfazer tres e a linha com sobra");
    confere(interpretar("Empate").nome == "empate" && interpretar("empate agora").nome == "?",
            "comandos: empate, da lista de comandos.h, vale sozinho na linha");

    // ---------- o contrato: cópias independentes e limites ----------
    Partida p = nova_partida();
    Partida copia = p;
    confere(jogar(copia, lance("22-18")) && na_casa(copia, 18) == PEAO_BRANCO && na_casa(p, 22) == PEAO_BRANCO
                && na_casa(p, 18) == VAZIA && p.historico.empty() && vez(p) == BRANCAS,
            "contrato: jogar na cópia não muda o original");
    confere(peca_em(p, -1, 0) == FORA && peca_em(p, 0, 8) == FORA && peca_em(p, 8, 0) == FORA && peca_em(p, 0, -1) == FORA
                && peca_em(p, 0, 1) == PEAO_PRETO,
            "contrato: fora do tabuleiro é FORA");
    Lance simples;
    confere(de_texto("22-18", simples) && para_texto(simples) == "22-18" && !de_texto("abc", simples),
            "contrato: de_texto e para_texto combinam");
    Partida perguntas = nova_partida();
    lances_legais(perguntas); eh_legal(perguntas, lance("22-18")); situacao(perguntas); semear(9);
    Lance sorteado = lance_do_computador(perguntas, 0);
    confere(igual(perguntas, nova_partida()) && eh_legal(perguntas, sorteado),
            "contrato: perguntar não muda a partida, e o computador escolhe um lance legal");
    Partida fim = posicao(PRETAS, {{22, PEAO_BRANCO}});
    confere(situacao(fim) == VITORIA_BRANCAS, "contrato: as pretas jogam e não têm peças, as brancas venceram");
    confere(!jogar(fim, lance("22-18")) && fim.historico.empty(), "contrato: partida terminada não aceita lance");

    // ---------- o empate combinado ----------
    confere(situacao(p) == EM_ANDAMENTO && combinar_empate(p) && situacao(p) == EMPATE, "empate: combinar termina a partida");
    confere(na_casa(p, 22) == PEAO_BRANCO && contar(p, PEAO_BRANCO) == 12 && vez(p) == BRANCAS && p.historico.empty(),
            "empate: as peças, a vez e o histórico não mudam");
    confere(!combinar_empate(p) && situacao(p) == EMPATE, "empate: não se combina duas vezes");
    Partida depois = p;
    confere(situacao(p) == EMPATE && lances_legais(p).empty() && !eh_legal(p, lance("22-18")),
            "empate: nenhum lance é legal");
    confere(situacao(depois) == EMPATE && !jogar(depois, lance("22-18")) && igual(depois, p), "empate: jogar recusa e nada muda");
    confere(situacao(p) == EMPATE && lance_do_computador(p, 0).origem == 0, "empate: o computador não tem o que jogar");
    confere(!combinar_empate(fim) && situacao(fim) == VITORIA_BRANCAS, "empate: não se combina depois de uma vitória");
    Partida volta = nova_partida();
    jogar(volta, lance("22-18"));
    confere(combinar_empate(volta) && desfazer(volta) && situacao(volta) == EM_ANDAMENTO && igual(volta, nova_partida()),
            "empate: desfazer o último lance desfaz o empate");
    Partida mesa = nova_partida();
    Partida outra = mesa;
    confere(combinar_empate(outra) && situacao(outra) == EMPATE && situacao(mesa) == EM_ANDAMENTO,
            "empate: vale só na partida em que foi combinado");
    return resumo();
}
