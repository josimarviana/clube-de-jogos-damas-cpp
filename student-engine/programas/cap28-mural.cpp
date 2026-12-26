// cap28-mural.cpp: a tabela que vai para o mural (cap. 28).
// Está pronto. Lê os inscritos e os resultados, soma os pontos e mostra a sua tabela().
// Rode na raiz do repositório: make mural e ./mural
#include "torneio.h"
#include <fstream>
#include <iostream>
#include <string>
#include <vector>
using namespace std;

const string PASTA = "examples/torneio/";

string aparar(const string& texto) {
    const string SOBRAS = " \t\r";
    size_t ini = texto.find_first_not_of(SOBRAS);
    if (ini == string::npos) {
        return "";
    }
    return texto.substr(ini, texto.find_last_not_of(SOBRAS) - ini + 1);
}

// As linhas do arquivo que não são vazias nem comentário. false se ele não abriu.
bool ler_linhas(const string& arquivo, vector<string>& linhas) {
    ifstream entrada(arquivo);
    if (!entrada) {
        cout << "não abri " << arquivo << "\n";
        return false;
    }
    string texto;
    while (getline(entrada, texto)) {
        texto = aparar(texto);
        if (!texto.empty() && texto[0] != '#') {
            linhas.push_back(texto);
        }
    }
    return true;
}

// Separa "Carla venceu Dani" nos dois nomes. false se o meio não está no texto.
bool separar(const string& texto, const string& meio, string& a, string& b) {
    size_t lugar = texto.find(meio);
    if (lugar == string::npos) {
        return false;
    }
    a = aparar(texto.substr(0, lugar));
    b = aparar(texto.substr(lugar + meio.size()));
    return true;
}

// Soma uma linha de resultado. false se ela não faz sentido.
bool somar(vector<Inscrito>& inscritos, const vector<string>& nomes, const string& texto) {
    string a;
    string b;
    bool empate = separar(texto, " empatou com ", a, b);
    if (!empate && !separar(texto, " venceu ", a, b)) {
        return false;
    }
    int i = buscar_inscrito(nomes, a);          // cap. 27: exige os nomes em ordem alfabética
    int j = buscar_inscrito(nomes, b);
    if (i == -1 || j == -1 || i == j) {
        return false;
    }
    inscritos[i].partidas++;
    inscritos[j].partidas++;
    if (empate) {
        inscritos[i].pontos += 1;
        inscritos[j].pontos += 1;
    } else {
        inscritos[i].pontos += 2;
        inscritos[i].vitorias++;
    }
    return true;
}

int main(int quantos, char* argumentos[]) {
    string arquivo = PASTA + "rodada-1.txt";
    if (quantos > 1) {
        arquivo = argumentos[1];
    }
    vector<string> nomes;
    vector<string> resultados;
    if (!ler_linhas(PASTA + "inscritos.txt", nomes) || !ler_linhas(arquivo, resultados)) {
        return 1;
    }
    vector<Inscrito> inscritos;
    for (const string& nome : nomes) {
        Inscrito novo;
        novo.nome = nome;
        inscritos.push_back(novo);
    }
    for (const string& texto : resultados) {
        if (!somar(inscritos, nomes, texto)) {
            cout << "não entendi: " << texto << "\n";
            return 1;
        }
    }
    vector<Inscrito> t = tabela(inscritos);
    cout << "pos\tpontos\tvit\tpart\tnome\n";
    for (int i = 0; i < (int)t.size(); i++) {
        cout << i + 1 << "\t" << t[i].pontos << "\t" << t[i].vitorias << "\t" << t[i].partidas << "\t" << t[i].nome << "\n";
    }
}
