// comandos.h: o que os programas do clube sabem perguntar sobre uma linha digitada (cap. 22).
// Aqui só há declarações. As funções estão escritas uma vez, em student-engine/comandos.cpp.
#ifndef COMANDOS_H
#define COMANDOS_H

#include <string>
#include <vector>

struct Comando {
    std::string nome;                  // vazio: linha em branco; "?": não entendi
    std::string lance;                 // só no jogar
    int vezes = 1;                     // só no desfazer
};

// Os comandos de uma palavra só.
const std::vector<std::string> SEM_ARGUMENTO = {
    "quais", "capturas", "lances", "ver", "ajuda", "empate", "desistir", "fim"};

// As palavras da linha, sem os espaços. Linha em branco: vetor vazio.
std::vector<std::string> palavras(const std::string& linha);

// O texto com as letras de A a Z em minúsculas. O original não muda.
std::string minusculas(std::string texto);

// O texto inteiro é um número de 1 a 4 algarismos? Só então preenche numero e devolve true.
bool ler_numero(const std::string& texto, int& numero);

// Entende uma linha inteira, ou não entende nada dela:
//   linha em branco                       nome vazio
//   22-18  ou  jogar 22-18                nome "jogar", lance "22-18"
//   desfazer  ou  desfazer 3 (1 ou mais)  nome "desfazer", vezes 1 ou 3
//   uma palavra de SEM_ARGUMENTO          nome igual à palavra
//   qualquer outra coisa                  nome "?"
Comando interpretar(const std::string& linha);

#endif
