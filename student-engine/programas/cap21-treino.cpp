// cap21-treino.cpp: o treino que entende comandos e desfaz, com o SEU motor.
// Vem pronto, menos as quatro funções de texto: cole no lugar delas as do seu cap21-comandos.cpp.
// Para compilar, na raiz do repositório:
//   g++ -std=c++20 -Wall -I contracts student-engine/programas/cap21-treino.cpp student-engine/motor.cpp -o treino
//   ./treino
// Primeiro digite a semente do sorteio (um número). Depois, um comando por linha: ajuda mostra a lista.
#include "motor.h"
#include <cctype>
#include <iostream>
#include <sstream>
using namespace std;

struct Comando {
    string nome;                       // vazio: linha em branco; "?": não entendi
    string lance;                      // só no jogar
    int vezes = 1;                     // só no desfazer
};

// Os comandos de uma palavra só.
const vector<string> SEM_ARGUMENTO = {
    "quais", "capturas", "lances", "ver", "ajuda", "desistir", "fim"};

// ---------- cole aqui as suas quatro funções do cap21-comandos.cpp ----------

// As palavras da linha, sem os espaços. Linha em branco: vetor vazio.
vector<string> palavras(const string& linha) {
    // cap. 21: escreva aqui, com um istringstream
    (void)linha;
    return {};
}

// O texto com as letras de A a Z em minúsculas. O original não muda.
string minusculas(string texto) {
    // cap. 21: escreva aqui, com tolower((unsigned char)letra)
    return texto;
}

// O texto inteiro é um número de 1 a 4 algarismos? Só então preenche numero e devolve true.
bool ler_numero(const string& texto, int& numero) {
    // cap. 21: escreva aqui
    (void)texto; (void)numero;
    return false;
}

// Entende uma linha inteira, ou não entende nada dela:
//   linha em branco                       nome vazio
//   22-18  ou  jogar 22-18                nome "jogar", lance "22-18"
//   desfazer  ou  desfazer 3 (1 ou mais)  nome "desfazer", vezes 1 ou 3
//   uma palavra de SEM_ARGUMENTO          nome igual à palavra
//   qualquer outra coisa                  nome "?"
// Maiúsculas valem como minúsculas. Uma palavra só que começa com algarismo é um lance;
// se ele está bem escrito, quem diz é a de_texto do motor.
Comando interpretar(const string& linha) {
    // cap. 21: escreva aqui, com as três de cima
    (void)linha;
    return Comando();
}

// ---------- daqui para baixo, pronto ----------

// O tabuleiro, com o número da primeira e da última casa de cada linha.
void desenhar(const Partida& p) {
    for (int linha = 0; linha < (int)p.tabuleiro.size(); linha++) {
        cout << p.tabuleiro[linha] << "  " << 4 * linha + 1 << " a " << 4 * linha + 4 << "\n";
    }
}

void mostrar_lances(const vector<Lance>& lista) {
    cout << "valem " << lista.size() << ":";
    for (const Lance& lance : lista) {
        cout << " " << para_texto(lance);
    }
    cout << "\n";
}

vector<Lance> so_capturas(const vector<Lance>& lista) {
    vector<Lance> capturas;
    for (const Lance& lance : lista) {
        if (!lance.capturadas.empty()) {
            capturas.push_back(lance);
        }
    }
    return capturas;
}

// Um lance por linha: o número e o texto dele.
void mostrar_historico(const Partida& p) {
    for (int i = 0; i < (int)p.historico.size(); i++) {
        cout << i + 1 << ". " << para_texto(p.historico[i]) << "\n";
    }
}

// O seu lance. Devolve false se ele foi recusado.
// O motor não guarda o sinal: quem confere o x e o - é este programa, com a ficha da lista.
bool tentar_lance(Partida& p, const string& texto) {
    Lance lance;
    if (!de_texto(texto, lance)) {
        cout << texto << ": não é um lance\n";
        return false;
    }
    bool escreveu_x = texto.find('x') != string::npos;
    for (const Lance& legal : lances_legais(p)) {
        if (legal.origem == lance.origem && legal.destino == lance.destino && legal.paradas == lance.paradas) {
            if (escreveu_x != !legal.capturadas.empty()) {
                cout << texto << ": o certo é " << para_texto(legal) << "\n";
                return false;
            }
            return jogar(p, legal);
        }
    }
    cout << texto << ": não vale (digite quais para ver a lista)\n";
    return false;
}

// Volta à sua vez: tira o lance do computador e o seu, tantas vezes quantas pedir.
void voltar(Partida& p, int vezes) {
    int tirados = 0;
    while (tirados < 2 * vezes && desfazer(p)) {
        tirados++;
    }
    cout << "lances desfeitos: " << tirados << "\n";
}

void ajudar() {
    cout << "22-18 ou jogar 22-18, desfazer, desfazer 3";
    for (const string& nome : SEM_ARGUMENTO) {
        cout << ", " << nome;
    }
    cout << "\n";
}

void vez_do_computador(Partida& p) {
    Lance lance = lance_do_computador(p, 0);
    if (jogar(p, lance)) {
        cout << "computador: " << para_texto(lance) << "\n";
    } else {
        cout << "o computador escolheu um lance que não vale\n";
    }
}

void anunciar(Situacao resultado) {
    switch (resultado) {
        case EM_ANDAMENTO:
            cout << "partida interrompida\n";
            break;
        case VITORIA_BRANCAS:
            cout << "vitória das brancas\n";
            break;
        case VITORIA_PRETAS:
            cout << "vitória das pretas\n";
            break;
        case EMPATE:
            cout << "empate\n";
            break;
    }
}

int main() {
    unsigned semente = 0;
    cout << "semente do sorteio: ";
    cin >> semente;
    semear(semente);
    Partida p = nova_partida();
    Situacao resultado = situacao(p);
    Comando comando;
    string linha;
    while (resultado == EM_ANDAMENTO && comando.nome != "fim" && getline(cin, linha)) {
        comando = interpretar(linha);
        if (comando.nome == "?") {
            cout << "não entendi: " << linha << " (digite ajuda)\n";
        } else if (comando.nome == "ajuda") {
            ajudar();
        } else if (comando.nome == "ver") {
            desenhar(p);
        } else if (comando.nome == "quais") {
            mostrar_lances(lances_legais(p));
        } else if (comando.nome == "capturas") {
            mostrar_lances(so_capturas(lances_legais(p)));
        } else if (comando.nome == "lances") {
            mostrar_historico(p);
        } else if (comando.nome == "desfazer") {
            voltar(p, comando.vezes);
        } else if (comando.nome == "desistir") {
            resultado = VITORIA_PRETAS;
        } else if (comando.nome == "jogar" && tentar_lance(p, comando.lance)) {
            resultado = situacao(p);
            if (resultado == EM_ANDAMENTO) {
                vez_do_computador(p);
                resultado = situacao(p);
            }
        }
    }
    anunciar(resultado);
    desenhar(p);
    return 0;
}
