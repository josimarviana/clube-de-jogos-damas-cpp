// janela.cpp: o tabuleiro na tela, com o raylib. Só desenha e avisa onde foi o clique.
// Quem decide é a mesa (mesa.h); quem sabe as regras é o motor (contracts/motor.h).
// Para jogar, na pasta do repositório: bash gui/jogar.sh
#include "mesa.h"
#include "raylib.h"
#include "revisao.h"
#include <iostream>
#include <random>
using namespace std;

namespace tela {

// As medidas, em pixels.
const int LARGURA = 1000;
const int ALTURA = 724;
const int FAIXA = 60;                          // a altura da faixa do título
const int LADO = 76;                           // o lado de uma casa
const int TAB_X = 24;                          // o canto de cima à esquerda do tabuleiro
const int TAB_Y = FAIXA + 28;
const int PAINEL_X = TAB_X + 8 * LADO + 28;
const int PAINEL_L = LARGURA - PAINEL_X - 24;  // a largura do painel

// As cores do livro 1: vinho, do #2e070b ao #96202a.
const Color FUNDO = {252, 246, 244, 255};
const Color VINHO_ESCURO = {46, 7, 11, 255};
const Color VINHO_MEDIO = {102, 21, 29, 255};
const Color VINHO = {150, 32, 42, 255};
const Color CASA_CLARA = {243, 225, 194, 255};
const Color CASA_ESCURA = {143, 58, 56, 255};
const Color CASA_DO_LANCE = {196, 132, 58, 255};
const Color DOURADO = {242, 193, 78, 255};
const Color MARFIM = {251, 244, 230, 255};
const Color CARVAO = {34, 26, 20, 255};
const Color CINZA = {110, 88, 84, 255};

struct Letras {
    Font normal;
    Font forte;
};

// O raylib é uma biblioteca de C. O c_str() entrega o nosso string do jeito que o C lê.
void escrever(const Font& letra, const string& texto, float x, float y, float tamanho, Color cor) {
    DrawTextEx(letra, texto.c_str(), {x, y}, tamanho, 0, cor);
}

float largura_do(const Font& letra, const string& texto, float tamanho) {
    return MeasureTextEx(letra, texto.c_str(), tamanho, 0).x;
}

// Desenha um botão de canto reto. Devolve true se ele foi clicado neste quadro.
bool botao(const Letras& letras, const string& texto, float x, float y, float largura) {
    Rectangle area = {x, y, largura, 36};
    bool em_cima = CheckCollisionPointRec(GetMousePosition(), area);
    DrawRectangleRec(area, em_cima ? VINHO_MEDIO : VINHO);
    float sobra = largura - largura_do(letras.normal, texto, 17);
    escrever(letras.normal, texto, x + sobra / 2, y + 9, 17, WHITE);
    return em_cima && IsMouseButtonPressed(MOUSE_BUTTON_LEFT);
}

void desenhar_peca(char peca, float x, float y) {
    bool branca = peca == PEAO_BRANCO || peca == DAMA_BRANCA;
    Color corpo = branca ? MARFIM : CARVAO;
    Color borda = branca ? Color{90, 58, 34, 255} : Color{232, 211, 173, 255};
    DrawCircleV({x, y}, 29, borda);
    DrawCircleV({x, y}, 26.5, corpo);
    DrawRing({x, y}, 18.5, 20, 0, 360, 48, borda);
    if (peca == DAMA_BRANCA || peca == DAMA_PRETA) {
        Color coroa = branca ? VINHO : DOURADO;
        for (float ponta : {-9.0f, 0.0f, 9.0f}) {
            DrawTriangle({x + ponta, y - 10}, {x + ponta - 5, y + 5}, {x + ponta + 5, y + 5}, coroa);
        }
        DrawRectangleRec({x - 14, y + 4, 28, 5}, coroa);
    }
}

// O tabuleiro inteiro, perguntando ao motor o que há em cada casa. A janela não guarda peça nenhuma.
void desenhar_tabuleiro(const Letras& letras, const Mesa& mesa, bool virado, int cursor) {
    vector<int> proximas = proximas_casas(mesa);
    vector<int> obrigadas = mesa.caminho.empty() ? pecas_que_tomam(mesa) : vector<int>();
    vector<int> ultimo;
    if (!mesa.partida.historico.empty()) {
        ultimo = casas_do_lance(mesa.partida.historico.back());
    }
    DrawRectangle(TAB_X - 4, TAB_Y - 4, 8 * LADO + 8, 8 * LADO + 8, VINHO_ESCURO);
    for (int i = 0; i < TAMANHO; i++) {
        for (int j = 0; j < TAMANHO; j++) {
            int linha = virado ? 7 - i : i;
            int coluna = virado ? 7 - j : j;
            float x = TAB_X + j * LADO;
            float y = TAB_Y + i * LADO;
            bool escura = (linha + coluna) % 2 == 1;
            int casa = linha_coluna_para_casa(linha, coluna);
            bool escolhida = casa != 0 && contem(mesa.caminho, casa);
            Color fundo = escura ? CASA_ESCURA : CASA_CLARA;
            if (escolhida) {
                fundo = DOURADO;
            } else if (casa != 0 && contem(ultimo, casa)) {
                fundo = CASA_DO_LANCE;
            }
            DrawRectangleRec({x, y, LADO, LADO}, fundo);
            if (casa != 0) {
                escrever(letras.normal, to_string(casa), x + 4, y + 2, 13, escolhida ? VINHO_ESCURO : MARFIM);
            }
            // No meio de uma cadeia, a peça aparece na última casa clicada.
            char peca = peca_em(mesa.partida, linha, coluna);
            if (mesa.caminho.size() > 1 && casa == mesa.caminho[0]) {
                peca = VAZIA;
            }
            if (mesa.caminho.size() > 1 && casa == mesa.caminho.back()) {
                int l = 0;
                int c = 0;
                casa_para_linha_coluna(mesa.caminho[0], l, c);
                peca = peca_em(mesa.partida, l, c);
            }
            if (peca != VAZIA && peca != FORA) {
                desenhar_peca(peca, x + LADO / 2.0f, y + LADO / 2.0f);
            }
            if (casa != 0 && contem(proximas, casa)) {
                DrawCircleV({x + LADO / 2.0f, y + LADO / 2.0f}, 11, DOURADO);
            }
            if (casa != 0 && contem(obrigadas, casa)) {
                DrawRectangleLinesEx({x, y, LADO, LADO}, 4, DOURADO);
            }
            if (casa != 0 && casa == cursor) {
                DrawRectangleLinesEx({x + 2, y + 2, LADO - 4, LADO - 4}, 3, WHITE);
            }
        }
    }
}

string titulo_da_vez(const Mesa& mesa) {
    switch (situacao(mesa.partida)) {
        case VITORIA_BRANCAS: return "Vitória das brancas";
        case VITORIA_PRETAS:  return "Vitória das pretas";
        case EMPATE:          return "Empate combinado";
        case EM_ANDAMENTO:    break;
    }
    if (vez_do_computador(mesa)) {
        return "O computador joga";
    }
    return vez(mesa.partida) == BRANCAS ? "Vez das brancas" : "Vez das pretas";
}

// Uma cadeia comprida não cabe na coluna: fica só o começo e o fim.
string lance_curto(const Letras& letras, const Lance& lance) {
    string texto = para_texto(lance);
    if (largura_do(letras.normal, texto, 15) > 112) {
        texto = to_string(lance.origem) + "x...x" + to_string(lance.destino);
    }
    return texto;
}

// Os últimos lances, dois por linha, como na súmula do torneio.
void desenhar_sumula(const Letras& letras, const Mesa& mesa, float y) {
    DrawRectangle(PAINEL_X, y, PAINEL_L, 176, WHITE);
    DrawRectangleLinesEx({(float)PAINEL_X, y, (float)PAINEL_L, 176}, 1, CASA_DO_LANCE);
    const vector<Lance>& lances = mesa.partida.historico;
    int linhas = ((int)lances.size() + 1) / 2;
    int primeira = max(0, linhas - 8);
    for (int n = primeira; n < linhas; n++) {
        float altura = y + 8 + 20 * (n - primeira);
        escrever(letras.normal, to_string(n + 1) + ".", PAINEL_X + 10, altura, 15, CINZA);
        escrever(letras.normal, lance_curto(letras, lances[2 * n]), PAINEL_X + 44, altura, 15, VINHO_ESCURO);
        if (2 * n + 1 < (int)lances.size()) {
            escrever(letras.normal, lance_curto(letras, lances[2 * n + 1]), PAINEL_X + 164, altura, 15, VINHO_ESCURO);
        }
    }
}

void desenhar_faltas(const Letras& letras, const vector<Falta>& faltas, float y) {
    escrever(letras.forte, "Falta no motor", PAINEL_X, y, 16, VINHO);
    if (faltas.empty()) {
        escrever(letras.normal, "nada: o motor está completo", PAINEL_X, y + 24, 15, CINZA);
    }
    for (int i = 0; i < (int)faltas.size() && i < 4; i++) {
        string texto = "cap. " + to_string(faltas[i].capitulo) + ": " + faltas[i].funcao;
        if (i == 3 && faltas.size() > 4) {
            texto = "e mais " + to_string(faltas.size() - 3) + ", no terminal";
        }
        escrever(letras.normal, texto, PAINEL_X, y + 24 + 20 * i, 15, CINZA);
    }
}

// O painel da direita. Os botões mudam a mesa.
void painel(const Letras& letras, Mesa& mesa, bool& virado, const vector<Falta>& faltas) {
    float x = PAINEL_X;
    float meio = (PAINEL_L - 10) / 2.0f;
    escrever(letras.forte, titulo_da_vez(mesa), x, TAB_Y - 4, 24, VINHO_ESCURO);
    string recado = mesa.recado;
    if (recado.empty() && !vez_do_computador(mesa) && !pecas_que_tomam(mesa).empty()) {
        recado = "há captura, e ela é obrigatória";
    }
    escrever(letras.normal, recado, x, TAB_Y + 32, 16, VINHO);

    if (botao(letras, "Nova partida", x, TAB_Y + 72, meio)) {
        mesa = nova_mesa(mesa.nivel_das_pretas);
    }
    if (botao(letras, "Desfazer", x + meio + 10, TAB_Y + 72, meio)) {
        voltar(mesa);
    }
    if (botao(letras, "Empate", x, TAB_Y + 118, meio)) {
        pedir_empate(mesa);
    }
    if (botao(letras, "Virar", x + meio + 10, TAB_Y + 118, meio)) {
        virado = !virado;
    }

    escrever(letras.forte, "Pretas", x, TAB_Y + 174, 16, VINHO);
    const vector<string> jogadores = {"uma pessoa", "o computador sorteia", "o computador escolhe"};
    if (botao(letras, jogadores[mesa.nivel_das_pretas + 1], x, TAB_Y + 198, PAINEL_L)) {
        mesa.nivel_das_pretas = mesa.nivel_das_pretas == 1 ? PESSOA : mesa.nivel_das_pretas + 1;
        mesa.caminho.clear();
        mesa.recado = "";
    }
    escrever(letras.forte, "Súmula", x, TAB_Y + 254, 16, VINHO);
    desenhar_sumula(letras, mesa, TAB_Y + 278);
    desenhar_faltas(letras, faltas, TAB_Y + 474);
}

// Pelo teclado: as setas andam pelo tabuleiro, e o Enter vale um clique.
void ler_teclado(Mesa& mesa, bool virado, int& i, int& j) {
    int antes_i = i;
    int antes_j = j;
    i += IsKeyPressed(KEY_DOWN) - IsKeyPressed(KEY_UP);
    j += IsKeyPressed(KEY_RIGHT) - IsKeyPressed(KEY_LEFT);
    if (i < 0 || i > 7 || j < 0 || j > 7) {
        i = antes_i;
        j = antes_j;
    }
    if (IsKeyPressed(KEY_ENTER)) {
        clicar(mesa, casa_no_ponto(j * LADO, i * LADO, LADO, virado));
    }
}

Letras carregar_letras() {
    vector<int> codigos;                       // do espaço ao ÿ: cobre os acentos do português
    for (int codigo = 32; codigo < 256; codigo++) {
        codigos.push_back(codigo);
    }
    Letras letras;
    letras.normal = LoadFontEx("gui/fonte/Inter-Regular.otf", 48, codigos.data(), codigos.size());
    letras.forte = LoadFontEx("gui/fonte/Inter-SemiBold.otf", 48, codigos.data(), codigos.size());
    SetTextureFilter(letras.normal.texture, TEXTURE_FILTER_BILINEAR);
    SetTextureFilter(letras.forte.texture, TEXTURE_FILTER_BILINEAR);
    return letras;
}

}  // namespace tela

int main() {
    using namespace tela;
    vector<Falta> faltas = o_que_falta();
    cout << "Falta no motor:" << (faltas.empty() ? " nada" : "") << "\n";
    for (const Falta& falta : faltas) {
        cout << "  cap. " << falta.capitulo << ": " << falta.funcao << "\n";
    }
    cout.flush();                              // a lista sai agora, e não quando a janela fechar
    semear(random_device{}());

    SetTraceLogLevel(LOG_ERROR);
    SetConfigFlags(FLAG_MSAA_4X_HINT | FLAG_WINDOW_HIGHDPI);
    InitWindow(LARGURA, ALTURA, "Damas do Clube de Jogos");
    if (!IsWindowReady()) {
        cout << "não consegui abrir a janela: é preciso ambiente gráfico, com OpenGL 3.3\n";
        return 1;
    }
    SetTargetFPS(60);
    Letras letras = carregar_letras();

    Mesa mesa = nova_mesa(PESSOA);
    bool virado = false;
    bool com_teclado = false;
    int i = 5;                                 // o cursor do teclado, na tela
    int j = 0;
    while (!WindowShouldClose()) {
        // 1. O que aconteceu desde o quadro anterior?
        if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
            Vector2 mouse = GetMousePosition();
            int casa = casa_no_ponto((int)mouse.x - TAB_X, (int)mouse.y - TAB_Y, LADO, virado);
            com_teclado = false;
            if (casa != 0) {
                clicar(mesa, casa);
            }
        }
        com_teclado = com_teclado || GetKeyPressed() != 0;
        ler_teclado(mesa, virado, i, j);
        passar_o_tempo(mesa, GetTime());

        // 2. Desenhar tudo de novo.
        BeginDrawing();
        ClearBackground(FUNDO);
        DrawRectangleGradientH(0, 0, LARGURA, FAIXA, VINHO_ESCURO, VINHO);
        escrever(letras.forte, "Damas do Clube de Jogos", 24, 17, 26, WHITE);
        int cursor = com_teclado ? casa_no_ponto(j * LADO, i * LADO, LADO, virado) : 0;
        desenhar_tabuleiro(letras, mesa, virado, cursor);
        painel(letras, mesa, virado, faltas);
        EndDrawing();
    }
    UnloadFont(letras.normal);
    UnloadFont(letras.forte);
    CloseWindow();
}
