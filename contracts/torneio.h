// torneio.h: as funções do torneio do clube (caps. 27 a 29 do livro 1).
#ifndef TORNEIO_H
#define TORNEIO_H

#include <string>
#include <vector>

struct Inscrito {
    std::string nome;
    int pontos = 0;     // vitória 2, empate 1, derrota 0
    int vitorias = 0;
    int partidas = 0;
};

// Cap. 27: a lista de inscritos, um nome por posição, em ordem alfabética e sem repetir.
// "Em ordem" é a ordem do operador <: maiúsculas antes de minúsculas, e letra com acento depois do z.

// A posição do primeiro nome que não vem depois do anterior (fora do lugar ou repetido).
// -1 se a lista inteira está em ordem. Lista vazia ou com um nome só está em ordem.
int fora_de_ordem(const std::vector<std::string>& nomes);

// Busca binária. Antes: fora_de_ordem(nomes_em_ordem) == -1.
// Depois: a posição do nome, ou -1 se ele não está na lista.
int buscar_inscrito(const std::vector<std::string>& nomes_em_ordem, const std::string& nome);

// Põe o nome no lugar dele. Antes: a lista está em ordem. Depois: continua em ordem.
// Devolve false, e não muda nada, se o nome é vazio ou já está na lista.
bool inscrever(std::vector<std::string>& nomes_em_ordem, const std::string& nome);

// A mesa da primeira rodada: as posições 0 e 1 jogam na mesa 1; 2 e 3, na mesa 2; e assim por diante.
// Com número ímpar de inscritos, a última pessoa da lista folga.
const int FOLGA = 0;
const int NAO_INSCRITO = -1;
int mesa_de(const std::vector<std::string>& nomes_em_ordem, const std::string& nome);

// Cap. 28: a ordem da tabela. Mais pontos; no empate, mais vitórias; depois, ordem alfabética (a do operador <).
// true só quando a vem antes de b. Ninguém vem antes de si mesmo. O campo partidas não conta.
bool vem_antes(const Inscrito& a, const Inscrito& b);

// Dois jeitos de pôr a própria lista na ordem da vem_antes, sem usar std::sort.
// Por seleção: a cada volta, escolhe quem vem antes de todos os que sobraram e o troca para o lugar dele.
// Por inserção: a cada volta, leva a próxima pessoa para o lugar dela entre as que já estão em ordem.
void ordenar_por_selecao(std::vector<Inscrito>& lista);
void ordenar_por_insercao(std::vector<Inscrito>& lista);

// A tabela do torneio: uma cópia, na ordem da vem_antes. A lista que chega não muda.
std::vector<Inscrito> tabela(const std::vector<Inscrito>& inscritos);

// Cap. 29: o torneio eliminatório (recursão). Em cada rodada, as pessoas jogam duas a duas; quem perde sai.
// Com número ímpar, uma pessoa folga e passa direto. Acaba quando sobra uma. Com um inscrito, não há rodada.
// Partida empatada se joga de novo até alguém vencer, e conta como uma só.
// As três: -1 se inscritos < 1; valem para qualquer int, porque cada chamada joga uma rodada inteira.
int partidas_eliminatorio(int inscritos);   // quantas partidas no total
int rodadas_eliminatorio(int inscritos);    // quantas rodadas
int folgas_eliminatorio(int inscritos);     // quantas vezes alguém folga

#endif
