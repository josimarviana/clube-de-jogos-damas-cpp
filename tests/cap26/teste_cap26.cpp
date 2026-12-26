// Testes do cap. 26: escrever, ler de volta e trocar o arquivo sem perder o antigo. Rode da pasta tests/.
#include "confere.h"
#include "partidas.h"
#include "posicao.h"
#include <filesystem>
#include <fstream>
#include <set>
#include <sstream>
#ifndef _WIN32
#include <csignal>
#include <sys/resource.h>
#endif
using namespace std;
namespace fs = std::filesystem;

const string TOPO = "# partida salva pelo Clube de Jogos do Córrego Rico\n";
const string INICIO = "vez brancas\n.p.p.p.p\np.p.p.p.\n.p.p.p.p\n........\n........\nb.b.b.b.\n.b.b.b.b\nb.b.b.b.\n";
const string PASTA = "cap26/";

string escrita(const Partida& p) {
    ostringstream saida;
    escrever_partida(p, saida);
    return saida.str();
}
Partida com_lances(Partida p, const vector<string>& lances) {
    for (const string& texto : lances) jogar(p, lance(texto));
    return p;
}
bool iguais(const Partida& a, const Partida& b) {
    if (a.tabuleiro != b.tabuleiro || a.vez != b.vez || a.empate_combinado != b.empate_combinado
            || a.antes != b.antes || a.historico.size() != b.historico.size()) return false;
    for (int i = 0; i < (int)a.historico.size(); i++) {
        if (para_texto(a.historico[i]) != para_texto(b.historico[i])
                || a.historico[i].capturadas != b.historico[i].capturadas) return false;
    }
    return true;
}
bool vai_e_volta(const Partida& p) {
    istringstream entrada(escrita(p));
    Partida q;
    return ler_partida(entrada, q).erro == PARTIDA_LIDA && iguais(p, q);
}
LeituraDePartida ler(const string& texto, Partida& p) {
    istringstream entrada(texto);
    return ler_partida(entrada, p);
}
// O texto é recusado com esse erro, nessa linha, e a partida que já estava na mesa não muda.
bool recusa(const string& texto, ErroDePartida erro, int linha) {
    Partida mesa = com_lances(nova_partida(), {"21-17", "12-16"});
    Partida antes = mesa;
    LeituraDePartida leitura = ler(texto, mesa);
    return leitura.erro == erro && leitura.linha == linha && iguais(mesa, antes);
}
string conteudo_de(const string& arquivo) {
    ifstream entrada(arquivo);
    ostringstream tudo;
    tudo << entrada.rdbuf();
    return tudo.str();
}
void gravar(const string& arquivo, const string& texto) { ofstream(arquivo) << texto; }

int main() {
    Partida tres = com_lances(nova_partida(), {"22-18", "11-15", "18x11"});
    Partida problema = posicao(PRETAS, {{1, 'p'}, {4, 'P'}, {30, 'b'}, {29, 'B'}});

    // escrever
    confere(escrita(nova_partida()) == TOPO + INICIO + "lances\n", "partida nova: a posição do começo e a palavra lances");
    confere(escrita(tres) == TOPO + INICIO + "lances 22-18 11-15 18x11\n", "três lances: o tabuleiro é o do começo, e não o de agora");
    Partida jogado = com_lances(problema, {"1-5"});
    confere(jogado.historico.size() == 1 && escrita(jogado).find("vez pretas\np.......") == string::npos
            && escrita(jogado).find("vez pretas\n.p.....P\n") != string::npos, "começou num problema: a vez e a posição de lá");
    Partida empatada = tres;
    combinar_empate(empatada);
    confere(escrita(empatada) == escrita(tres) + "empate\n", "empate combinado: uma linha a mais");
    ostringstream quebrada;
    quebrada.setstate(ios::badbit);
    ostringstream boa;
    confere(escrever_partida(tres, boa) && !escrever_partida(tres, quebrada), "devolve true, ou false se a saída falhou");

    // vai e volta
    confere(vai_e_volta(nova_partida()), "vai e volta: partida nova");
    confere(vai_e_volta(tres), "vai e volta: a vez, os lances e as peças tomadas");
    confere(vai_e_volta(jogado), "vai e volta: a que começou num problema, com as pretas");
    confere(vai_e_volta(empatada), "vai e volta: o empate combinado");
    Partida longa = nova_partida();
    for (int i = 0; i < 60 && !lances_legais(longa).empty(); i++) jogar(longa, lances_legais(longa)[i % lances_legais(longa).size()]);
    confere(longa.historico.size() > 20 && vai_e_volta(longa), "vai e volta: uma partida comprida");
    Partida volta;
    ler(escrita(tres), volta);
    confere(desfazer(volta) && desfazer(volta) && desfazer(volta) && !desfazer(volta)
            && volta.tabuleiro == nova_partida().tabuleiro && volta.vez == BRANCAS, "desfazer volta até o começo");

    // ler
    Partida q;
    confere(ler(INICIO, q).erro == PARTIDA_LIDA && q.historico.empty() && q.tabuleiro == nova_partida().tabuleiro, "só a posição, como no cap. 25: zero lances");
    LeituraDePartida lida = ler("# um\n\n" + INICIO + "\n# dois\n  lances 22-18   11-15  \n\n# fim\n", q);
    confere(lida.erro == PARTIDA_LIDA && q.historico.size() == 2 && lida.linha == 16, "comentários, linhas em branco e espaços não atrapalham");
    string windows;
    for (char letra : escrita(empatada)) windows += letra == '\n' ? string("\r\n") : string(1, letra);
    confere(ler(windows, q).erro == PARTIDA_LIDA && iguais(q, empatada), "arquivo do Windows, com o \\r");
    confere(recusa(INICIO + "lances 22-18 11-x\n", LANCE_ILEGIVEL, 10), "22-18 11-x: LANCE_ILEGIVEL, na linha 10");
    confere(recusa(INICIO + "lances 22-18 22-17\n", LANCE_IMPOSSIVEL, 10), "um lance que não vale: LANCE_IMPOSSIVEL");
    confere(recusa(INICIO + "lances 11-15\n", LANCE_IMPOSSIVEL, 10), "as pretas começando fora da vez: LANCE_IMPOSSIVEL");
    lida = ler(INICIO + "lances 22-18 11-15 18-14 8-12\n", q);
    confere(lida.lance == "18-14" && lida.numero == 3, "diz qual lance: o 3, 18-14");
    lida = ler("vez brancas\n.p.p\n", q);
    confere(lida.erro == POSICAO_ERRADA && lida.posicao == TAMANHO_ERRADO && lida.linha == 2, "erro no tabuleiro: o mesmo do cap. 25, com a linha");
    confere(recusa("vez brancas\n.p.p.p.p\nlances 22-18\n", POSICAO_ERRADA, 2), "lances antes da oitava linha: POSICAO_ERRADA");
    confere(recusa(INICIO + "lances 22-18\nlances 11-15\n", SOBRA_NO_FIM, 11), "duas linhas de lances: SOBRA_NO_FIM");
    confere(recusa(INICIO + "lances\nempate\nempate\n", SOBRA_NO_FIM, 12), "dois empates: SOBRA_NO_FIM");

    // o arquivo
    string arquivo = PASTA + "salva.txt";
    fs::remove(arquivo);
    confere(salvar_partida(tres, arquivo) && conteudo_de(arquivo) == escrita(tres), "salvar cria o arquivo");
    confere(carregar_posicao(arquivo, q) && iguais(q, tres), "carregar_posicao traz a partida inteira");
    confere(salvar_partida(nova_partida(), arquivo) && abrir_partida(arquivo, q).erro == PARTIDA_LIDA && q.historico.empty(), "salvar de novo troca o antigo pelo novo");
    confere(!fs::exists(arquivo + ".novo"), "nenhum .novo fica para trás");
    gravar(arquivo + ".novo", "resto de uma queda: este texto é bem mais comprido do que a partida que vem depois dele\n" + escrita(tres) + escrita(tres));
    confere(salvar_partida(tres, arquivo) && conteudo_de(arquivo) == escrita(tres), "um .novo esquecido não atrapalha");
    confere(!salvar_partida(tres, PASTA + "pasta-que-nao-existe/salva.txt"), "pasta que não existe: false");

    error_code erro;
    fs::remove(arquivo + ".novo", erro);
    fs::create_directory(arquivo + ".novo", erro);
    confere(!salvar_partida(nova_partida(), arquivo) && conteudo_de(arquivo) == escrita(tres), "não conseguiu começar o novo: false, e o antigo intacto");
    fs::remove(arquivo + ".novo", erro);
    fs::remove(PASTA + "ocupado", erro);
    fs::create_directory(PASTA + "ocupado", erro);
    confere(!salvar_partida(tres, PASTA + "ocupado") && !fs::exists(PASTA + "ocupado.novo"), "não conseguiu trocar o nome: false, sem deixar o .novo");
    fs::remove(PASTA + "ocupado", erro);
    fs::remove(PASTA + "ocupado.novo", erro);
#ifndef _WIN32
    cout << flush;
    signal(SIGXFSZ, SIG_IGN);                          // o disco cheio, de mentira: nenhum arquivo passa de 40 bytes
    rlimit normal, cheio;
    getrlimit(RLIMIT_FSIZE, &normal);
    cheio = normal;
    cheio.rlim_cur = 40;
    setrlimit(RLIMIT_FSIZE, &cheio);
    bool salvou = salvar_partida(nova_partida(), arquivo);
    setrlimit(RLIMIT_FSIZE, &normal);
    confere(!salvou && conteudo_de(arquivo) == escrita(tres) && !fs::exists(arquivo + ".novo"), "disco cheio no meio: false, e o antigo intacto");
#else
    confere(true, "disco cheio no meio: só no Linux e no Mac");
#endif
    Partida mesa = tres;
    lida = abrir_partida(PASTA + "nao-existe.txt", mesa);
    confere(lida.erro == PARTIDA_NAO_ABRIU && lida.linha == 0 && iguais(mesa, tres), "arquivo que não existe: PARTIDA_NAO_ABRIU, e a partida não muda");

    // as frases
    set<string> frases;
    for (ErroDePartida erro : {PARTIDA_NAO_ABRIU, LANCE_ILEGIVEL, LANCE_IMPOSSIVEL, SOBRA_NO_FIM}) {
        LeituraDePartida l;
        l.erro = erro;
        l.lance = "18-11";
        l.numero = 3;
        string frase = explicar_partida(l);
        bool de_lance = erro == LANCE_ILEGIVEL || erro == LANCE_IMPOSSIVEL;
        if (!de_lance || (frase.find("18-11") != string::npos && frase.find('3') != string::npos)) frases.insert(frase);
    }
    frases.erase("");
    LeituraDePartida l;
    bool certa = explicar_partida(l) == "";
    l.erro = POSICAO_ERRADA;
    l.posicao = CASA_CLARA;
    confere(frases.size() == 4 && certa && explicar_partida(l) == explicar_posicao(CASA_CLARA) && explicar_posicao(CASA_CLARA) != "", "uma frase para cada erro, com o número e o texto do lance");
    return resumo();
}
