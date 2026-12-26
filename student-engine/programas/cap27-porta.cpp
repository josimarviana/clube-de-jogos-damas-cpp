// cap27-porta.cpp: o programa da porta do torneio (cap. 27). Quem chega digita o nome e lê a mesa.
// Está pronto. Usa as suas quatro funções de student-engine/torneio.cpp.
// Rode na raiz do repositório: make porta e ./porta
#include "torneio.h"
#include <fstream>
#include <iostream>
#include <string>
#include <vector>
using namespace std;

struct Lista {
    vector<string> nomes;
    vector<int> linhas;        // em que linha do arquivo está cada nome
};

string aparar(const string& texto) {
    const string SOBRAS = " \t\r";
    size_t ini = texto.find_first_not_of(SOBRAS);
    if (ini == string::npos) {
        return "";
    }
    return texto.substr(ini, texto.find_last_not_of(SOBRAS) - ini + 1);
}

bool ler_lista(const string& arquivo, Lista& lista) {
    ifstream entrada(arquivo);
    if (!entrada) {
        return false;
    }
    string texto;
    int linha = 0;
    while (getline(entrada, texto)) {
        linha++;
        texto = aparar(texto);
        if (texto.empty() || texto[0] == '#') {
            continue;
        }
        lista.nomes.push_back(texto);
        lista.linhas.push_back(linha);
    }
    return true;
}

void mostrar_mesa(const vector<string>& nomes, const string& nome) {
    int mesa = mesa_de(nomes, nome);
    if (mesa == NAO_INSCRITO) {
        cout << nome << ": não está na lista\n";
    } else if (mesa == FOLGA) {
        cout << nome << ": folga nesta rodada\n";
    } else {
        cout << nome << ": mesa " << mesa << "\n";
    }
}

int main(int quantos, char* argumentos[]) {
    string arquivo = "examples/torneio/inscritos.txt";
    if (quantos > 1) {
        arquivo = argumentos[1];
    }
    Lista lista;
    if (!ler_lista(arquivo, lista)) {
        cout << "não abri " << arquivo << "\n";
        return 1;
    }
    int errado = fora_de_ordem(lista.nomes);
    if (errado != -1) {
        cout << arquivo << ", linha " << lista.linhas[errado] << ": " << lista.nomes[errado]
             << " não pode vir depois de " << lista.nomes[errado - 1] << "\n";
        return 1;
    }
    cout << lista.nomes.size() << " inscritos. Digite um nome, + e um nome para inscrever, ou fim.\n";
    string texto;
    while (cout << "> " && getline(cin, texto)) {
        texto = aparar(texto);
        if (texto == "fim") {
            break;
        }
        if (texto.empty()) {
            continue;
        }
        if (texto[0] != '+') {
            mostrar_mesa(lista.nomes, texto);
        } else {
            string nome = aparar(texto.substr(1));
            if (inscrever(lista.nomes, nome)) {
                cout << nome << " entrou. Confira as mesas de novo: elas podem ter mudado.\n";
            } else {
                cout << "não inscrevi: o nome está vazio ou já está na lista\n";
            }
        }
    }
    cout << "\n";
}
