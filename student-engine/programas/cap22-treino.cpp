// cap22-treino.cpp: o treino, sem nenhuma cópia. Só a conversa mora aqui: as regras vêm do motor
// (contracts/motor.h), e os comandos, do comandos.cpp (contracts/comandos.h). Vem pronto.
// Para compilar e jogar, na raiz do repositório:
//   make
//   ./treino
// Primeiro digite a semente do sorteio (um número). Depois, um comando por linha: ajuda mostra a lista.
#include "comandos.h"
#include "motor.h"
#include <iostream>
using namespace std;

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
        } else if (comando.nome == "empate" && combinar_empate(p)) {
            resultado = situacao(p);                   // o computador sempre aceita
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
