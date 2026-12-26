// cap25-problemas.cpp: os problemas do clube, cada um num arquivo. Vem pronto.
// Quem lê e confere os arquivos é o posicoes.cpp (contracts/posicoes.h).
// Para compilar e jogar, na raiz do repositório:
//   make problemas
//   ./problemas
// Um número abre o problema. Depois, um lance por linha, das brancas e das pretas: ajuda mostra os comandos.
#include "conferir.h"
#include "motor.h"
#include "posicoes.h"
#include <fstream>
#include <iostream>
using namespace std;

const string PASTA = "examples/posicoes/";

// Os nomes dos arquivos, um por linha da lista. Vazio se a lista não abrir.
vector<string> ler_lista(const string& arquivo) {
    vector<string> nomes;
    ifstream entrada(arquivo);
    string nome;
    while (entrada >> nome) {
        nomes.push_back(nome);
    }
    return nomes;
}

// O tabuleiro, com o número da primeira e da última casa de cada linha.
void desenhar(const Partida& p) {
    for (int linha = 0; linha < (int)p.tabuleiro.size(); linha++) {
        cout << p.tabuleiro[linha] << "  " << 4 * linha + 1 << " a " << 4 * linha + 4 << "\n";
    }
    if (vez(p) == BRANCAS) {
        cout << "vez das brancas\n";
    } else {
        cout << "vez das pretas\n";
    }
}

// Abre o arquivo e conta o que achou. Devolve false, sem mudar p, se ele não vale.
bool abrir(const string& nome, Partida& p) {
    int linha = 0;
    ErroDePosicao erro = abrir_posicao(PASTA + nome, p, linha);
    if (erro == POSICAO_LIDA) {
        return true;
    }
    cout << nome;
    if (linha > 0) {
        cout << ", linha " << linha;
    }
    cout << ": " << explicar_posicao(erro) << "\n";
    return false;
}

void mostrar_lista(const vector<string>& nomes) {
    for (int i = 0; i < (int)nomes.size(); i++) {
        cout << i + 1 << ". ";
        Partida p;
        if (abrir(nomes[i], p)) {
            cout << nomes[i] << ": ok\n";
        }
    }
}

// O número de 1 a total que está escrito em texto, ou 0.
int numero_do_problema(const string& texto, int total) {
    for (int n = 1; n <= total; n++) {
        if (texto == to_string(n)) {
            return n;
        }
    }
    return 0;
}

void tentar_lance(Partida& p, const string& texto) {
    Lance lance;
    Recusa recusa = conferir_lance(p, texto, lance);
    if (recusa != ACEITO) {
        cout << texto << ": " << explicar(recusa) << "\n";
    } else {
        jogar(p, lance);
        desenhar(p);
        if (situacao(p) == VITORIA_BRANCAS) {
            cout << "vitória das brancas em " << (p.historico.size() + 1) / 2 << " lances delas\n";
        } else if (situacao(p) == VITORIA_PRETAS) {
            cout << "vitória das pretas\n";
        }
    }
}

int main() {
    vector<string> nomes = ler_lista(PASTA + "lista.txt");
    if (nomes.empty()) {
        cout << "não consegui ler " << PASTA << "lista.txt; rode o programa na raiz do repositório\n";
        return 1;
    }
    mostrar_lista(nomes);
    Partida p;
    bool aberto = false;
    string linha;
    while (linha != "fim" && getline(cin, linha)) {
        int n = numero_do_problema(linha, nomes.size());
        if (n > 0) {
            if (abrir(nomes[n - 1], p)) {
                aberto = true;
                desenhar(p);
            }
        } else if (linha == "lista") {
            mostrar_lista(nomes);
        } else if (linha == "ajuda") {
            cout << "o número de um problema, um lance como 22-18, desfazer, ver, lista, fim\n";
        } else if (linha == "fim") {
            cout << "até o próximo problema\n";
        } else if (!aberto) {
            cout << "abra um problema primeiro: digite o número dele\n";
        } else if (linha == "ver") {
            desenhar(p);
        } else if (linha == "desfazer") {
            desfazer(p);
            desenhar(p);
        } else {
            tentar_lance(p, linha);
        }
    }
    return 0;
}
