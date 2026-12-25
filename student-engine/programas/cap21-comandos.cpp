// cap21-comandos.cpp: lê uma linha por vez e diz o que entendeu. Não joga: só interpreta.
// Escreva as quatro funções marcadas com "cap. 21". O resto vem pronto. Para conferir, na raiz:
//   bash tests/confere-tudo.sh 21
#include <cctype>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>
using namespace std;

struct Comando {
    string nome;                       // vazio: linha em branco; "?": não entendi
    string lance;                      // só no jogar
    int vezes = 1;                     // só no desfazer
};

// Os comandos de uma palavra só.
const vector<string> SEM_ARGUMENTO = {
    "quais", "capturas", "lances", "ver", "ajuda", "desistir", "fim"};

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

int main() {
    string linha;
    while (getline(cin, linha)) {
        Comando comando = interpretar(linha);
        if (comando.nome == "?") {
            cout << "não entendi: " << linha << "\n";
        } else if (comando.nome == "jogar") {
            cout << "jogar " << comando.lance << "\n";
        } else if (comando.nome == "desfazer") {
            cout << "desfazer " << comando.vezes << "\n";
        } else if (comando.nome != "") {
            cout << comando.nome << "\n";
        }
    }
    return 0;
}
