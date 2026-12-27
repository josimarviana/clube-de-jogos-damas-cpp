// cap31-damas.cpp: o damas 1.0. Está pronto: junta o que você escreveu do cap. 19 ao 31.
// Não há regra das damas aqui. O programa só conhece os cabeçalhos de contracts/.
//   make damas
//   ./damas
// Cada partida fica em nome.partida. Com um nome que já existe, ela continua de onde parou.
#include "avaliar.h"
#include "comandos.h"
#include "conferir.h"
#include "motor.h"
#include "partidas.h"
#include <filesystem>
#include <iostream>
#include <random>
#include <string>
#include <vector>
using namespace std;

const int PESSOA = -1;                         // no lugar do nível, quando quem joga é gente
const int LIMITE = 200;                        // dois computadores param aqui

struct Mesa {
    Partida partida;
    string arquivo;
    int nivel_das_brancas = PESSOA;            // PESSOA, 0 (sorteia) ou 1 (escolhe)
    int nivel_das_pretas = PESSOA;
};

string nome_da_cor(char cor) {
    return cor == BRANCAS ? "brancas" : "pretas";
}

char outra_cor(char cor) {
    return cor == BRANCAS ? PRETAS : BRANCAS;
}

int nivel_de(const Mesa& mesa, char cor) {
    return cor == BRANCAS ? mesa.nivel_das_brancas : mesa.nivel_das_pretas;
}

void desenhar(const Partida& p) {
    for (int linha = 0; linha < (int)p.tabuleiro.size(); linha++) {
        cout << p.tabuleiro[linha] << "  " << 4 * linha + 1 << " a " << 4 * linha + 4 << "\n";
    }
    switch (situacao(p)) {
        case VITORIA_BRANCAS: cout << "vitória das brancas\n"; break;
        case VITORIA_PRETAS:  cout << "vitória das pretas\n"; break;
        case EMPATE:          cout << "empate combinado\n"; break;
        case EM_ANDAMENTO:    cout << "vez das " << nome_da_cor(vez(p)) << "\n"; break;
    }
}

// Toda mudança da partida passa por aqui: guarda o arquivo e mostra a mesa a quem vai jogar.
void mudou(const Mesa& mesa) {
    const Partida& p = mesa.partida;
    if (situacao(p) != EM_ANDAMENTO || nivel_de(mesa, vez(p)) == PESSOA) {
        desenhar(p);
    }
    if (!salvar_partida(p, mesa.arquivo)) {
        cout << "atenção: não consegui guardar a partida em " << mesa.arquivo << "\n";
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

// Pergunta quem joga com esta cor. Devolve false se a entrada acabar.
bool pedir_jogador(char cor, int& nivel) {
    int numero = 0;
    do {
        cout << "0: uma pessoa, 1: o computador que sorteia, 2: o computador que escolhe\n";
        if (!pedir_numero(cin, "quem joga de " + nome_da_cor(cor) + "? ", numero)) {
            return false;
        }
    } while (numero > 2);
    nivel = numero - 1;                        // 0 vira PESSOA; 1 e 2 viram os níveis 0 e 1
    return true;
}

// Joga pelo computador enquanto a vez for dele.
void jogar_pelo_computador(Mesa& mesa) {
    Partida& p = mesa.partida;
    bool ha_pessoa = mesa.nivel_das_brancas == PESSOA || mesa.nivel_das_pretas == PESSOA;
    while (situacao(p) == EM_ANDAMENTO && nivel_de(mesa, vez(p)) != PESSOA
           && (ha_pessoa || (int)p.historico.size() < LIMITE)) {
        Lance lance = lance_do_computador(p, nivel_de(mesa, vez(p)));
        string quem = "computador, de " + nome_da_cor(vez(p));
        if (!jogar(p, lance)) {
            cout << "o computador escolheu um lance que não vale\n";
            return;
        }
        cout << quem << ": " << para_texto(lance) << "\n";
        mudou(mesa);
    }
}

void tentar_lance(Mesa& mesa, const string& texto) {
    Lance lance;
    Recusa recusa = conferir_lance(mesa.partida, texto, lance);
    if (recusa != ACEITO) {
        cout << texto << ": " << explicar(recusa) << "\n";
    } else if (jogar(mesa.partida, lance)) {
        mudou(mesa);
    }
}

// Desfaz os últimos lances até a vez voltar a ser de uma pessoa, tantas vezes quantas pedidas.
void voltar(Mesa& mesa, int vezes) {
    Partida& p = mesa.partida;
    int tirados = 0;
    for (int i = 0; i < vezes && desfazer(p); i++) {
        tirados++;
        while (nivel_de(mesa, vez(p)) != PESSOA && desfazer(p)) {
            tirados++;
        }
    }
    cout << "lances desfeitos: " << tirados << "\n";
    if (tirados > 0) {
        mudou(mesa);
    }
}

// Entre duas pessoas, o empate é combinado na mesa. O computador só aceita se não estiver na frente.
void pedir_empate(Mesa& mesa) {
    char outro = outra_cor(vez(mesa.partida));
    if (nivel_de(mesa, outro) != PESSOA && vantagem(mesa.partida, outro) > 0) {
        cout << "o computador não aceita: está na frente\n";
    } else if (combinar_empate(mesa.partida)) {
        mudou(mesa);
    }
}

void mostrar(const vector<Lance>& lances) {
    for (const Lance& lance : lances) {
        cout << para_texto(lance) << " ";
    }
    cout << "(" << lances.size() << ")\n";
}

// Faz o que a linha pede.
void atender(Mesa& mesa, const Comando& comando) {
    Partida& p = mesa.partida;
    bool acabou = situacao(p) != EM_ANDAMENTO;
    if (comando.nome == "desfazer") {
        voltar(mesa, comando.vezes);
    } else if (comando.nome == "ver") {
        desenhar(p);
    } else if (comando.nome == "lances") {
        mostrar(p.historico);
    } else if (comando.nome == "quais") {
        mostrar(lances_legais(p));
    } else if (comando.nome == "jogar" && !acabou) {
        tentar_lance(mesa, comando.lance);
    } else if (comando.nome == "empate" && !acabou) {
        pedir_empate(mesa);
    } else if (acabou && (comando.nome == "jogar" || comando.nome == "empate")) {
        cout << "a partida já terminou; desfazer volta um lance\n";
    } else if (!comando.nome.empty()) {
        cout << "um lance como 22-18, quais, desfazer, desfazer 3, lances, ver, empate, desistir, fim\n";
    }
}

// Abre a partida guardada com esse nome, ou começa uma. Devolve false se não dá para jogar.
bool preparar(Mesa& mesa) {
    string nome;
    cout << "nome da partida: ";
    if (!getline(cin, nome) || !nome_serve(minusculas(nome))) {
        cout << "use até 20 letras sem acento e números, sem espaço\n";
        return false;
    }
    mesa.arquivo = minusculas(nome) + ".partida";
    mesa.partida = nova_partida();
    if (filesystem::exists(mesa.arquivo)) {
        LeituraDePartida leitura = abrir_partida(mesa.arquivo, mesa.partida);
        if (leitura.erro != PARTIDA_LIDA) {    // não joga por cima: o arquivo ainda pode ter conserto
            cout << mesa.arquivo << ", linha " << leitura.linha << ": "
                 << explicar_partida(leitura) << "\n";
            return false;
        }
        cout << "continuando, com " << mesa.partida.historico.size() << " lances\n";
    }
    return pedir_jogador(BRANCAS, mesa.nivel_das_brancas)
        && pedir_jogador(PRETAS, mesa.nivel_das_pretas);
}

int main() {
    cout << "Damas 1.0, Clube de Jogos do Córrego Rico\n";
    semear(random_device{}());                 // cada partida, um sorteio diferente
    Mesa mesa;
    if (!preparar(mesa)) {
        return 1;
    }
    desenhar(mesa.partida);
    jogar_pelo_computador(mesa);
    if (mesa.nivel_das_brancas != PESSOA && mesa.nivel_das_pretas != PESSOA) {
        if (situacao(mesa.partida) == EM_ANDAMENTO) {
            cout << LIMITE << " lances, e ninguém venceu\n";
            desenhar(mesa.partida);
        }
        return 0;                              // dois computadores: não há o que digitar
    }
    string linha;
    while (getline(cin, linha)) {
        Comando comando = interpretar(linha);
        if (comando.nome == "fim") {
            break;
        }
        if (comando.nome == "desistir" && situacao(mesa.partida) == EM_ANDAMENTO) {
            cout << "vitória das " << nome_da_cor(outra_cor(vez(mesa.partida))) << "\n";
            break;
        }
        atender(mesa, comando);
        jogar_pelo_computador(mesa);
    }
}
