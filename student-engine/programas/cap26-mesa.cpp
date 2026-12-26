// cap26-mesa.cpp: a partida que continua amanhã. Vem pronto.
// Quem escreve e lê o arquivo é o partidas.cpp (contracts/partidas.h) e a salvar_partida, do motor.
// Para compilar e jogar, na raiz do repositório:
//   make mesa
//   ./mesa
// Primeiro o nome da partida, com letras sem acento e números. Se ela existe, continua de onde parou.
// Cada lance é guardado na hora: feche o terminal quando quiser.
#include "comandos.h"
#include "conferir.h"
#include "motor.h"
#include "partidas.h"
#include <filesystem>
#include <iostream>
using namespace std;

// O tabuleiro, com o número da primeira e da última casa de cada linha, e a situação.
void desenhar(const Partida& p) {
    for (int linha = 0; linha < (int)p.tabuleiro.size(); linha++) {
        cout << p.tabuleiro[linha] << "  " << 4 * linha + 1 << " a " << 4 * linha + 4 << "\n";
    }
    if (situacao(p) == VITORIA_BRANCAS) {
        cout << "vitória das brancas\n";
    } else if (situacao(p) == VITORIA_PRETAS) {
        cout << "vitória das pretas\n";
    } else if (situacao(p) == EMPATE) {
        cout << "empate combinado\n";
    } else if (vez(p) == BRANCAS) {
        cout << "vez das brancas\n";
    } else {
        cout << "vez das pretas\n";
    }
}

// Só letras de a a z e números: um nome com barra poderia escrever em outra pasta.
bool nome_serve(const string& nome) {
    for (char letra : nome) {
        if (!(letra >= 'a' && letra <= 'z') && !(letra >= '0' && letra <= '9')) {
            return false;
        }
    }
    return !nome.empty() && nome.size() <= 20;
}

// Faz o que a linha pede. Devolve true se a partida mudou.
bool atender(const Comando& comando, Partida& p) {
    if (comando.nome == "jogar") {
        Lance lance;
        Recusa recusa = conferir_lance(p, comando.lance, lance);
        if (situacao(p) != EM_ANDAMENTO) {
            cout << "a partida já terminou; desfazer volta um lance\n";
        } else if (recusa != ACEITO) {
            cout << comando.lance << ": " << explicar(recusa) << "\n";
        } else {
            return jogar(p, lance);
        }
        return false;
    }
    if (comando.nome == "desfazer") {
        bool mudou = false;
        for (int i = 0; i < comando.vezes && desfazer(p); i++) {
            mudou = true;
        }
        if (!mudou) {
            cout << "não há lance para desfazer\n";
        }
        return mudou;
    }
    if (comando.nome == "empate") {
        return combinar_empate(p);
    }
    if (comando.nome == "lances") {
        for (const Lance& lance : p.historico) {
            cout << para_texto(lance) << " ";
        }
        cout << "(" << p.historico.size() << ")\n";
    } else if (comando.nome == "ver") {
        desenhar(p);
    } else if (comando.nome != "fim" && !comando.nome.empty()) {
        cout << "um lance como 22-18, desfazer, desfazer 3, lances, ver, empate, fim\n";
    }
    return false;
}

int main() {
    string nome;
    cout << "nome da partida: ";
    if (!getline(cin, nome) || !nome_serve(minusculas(nome))) {
        cout << "use até 20 letras sem acento e números, sem espaço\n";
        return 1;
    }
    string arquivo = minusculas(nome) + ".partida";
    Partida p = nova_partida();
    if (filesystem::exists(arquivo)) {
        LeituraDePartida leitura = abrir_partida(arquivo, p);
        if (leitura.erro != PARTIDA_LIDA) {            // não joga por cima: o arquivo ainda pode ter conserto
            cout << arquivo << ", linha " << leitura.linha << ": " << explicar_partida(leitura) << "\n";
            return 1;
        }
        cout << "continuando, com " << p.historico.size() << " lances\n";
    } else {
        cout << "partida nova\n";
    }
    desenhar(p);
    string linha;
    Comando comando;
    while (comando.nome != "fim" && getline(cin, linha)) {
        comando = interpretar(linha);
        if (atender(comando, p)) {
            desenhar(p);
            if (!salvar_partida(p, arquivo)) {
                cout << "atenção: não consegui guardar a partida em " << arquivo << "\n";
            }
        }
    }
    return 0;
}
