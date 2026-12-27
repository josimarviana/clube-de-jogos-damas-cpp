# Clube de Jogos: damas em C++

Repositório do livro **Fundamentos da Programação em C++**, da série Clube de Jogos do Córrego Rico, de Josimar Viana Silva. O livro e as aulas estão em <https://cursos.corregorico.com.br>.

Você não recebe o jogo pronto. Recebe as regras, o contrato e os testes de cada capítulo, e constrói o motor de damas no terminal.

## O que tem aqui

| Pasta | O que é |
|---|---|
| `contracts/` | o contrato: `motor.h` (o jogo), `comandos.h` (os comandos digitados, cap. 22), `conferir.h` (por que um lance foi recusado, cap. 23), `posicoes.h` e `partidas.h` (os arquivos, caps. 25 e 26), `torneio.h` (o torneio do clube) e `avaliar.h` (quanto vale um lance, cap. 31). Não mude estes arquivos. |
| `student-engine/` | o seu motor: funções vazias com o capítulo em que cada uma é escrita, os programas dos caps. 3 a 14 e o `cap17-damas.cpp`, que joga uma partida com o seu motor |
| `tests/` | os testes de cada capítulo, em `tests/capNN/` |
| `examples/` | posições para carregar e partidas gravadas para repetir |
| `gui/`, `ai/` | a interface e a IA do autor, que chegam depois do último capítulo |

## Como conferir um capítulo

Você precisa do `g++` com C++20 e do `bash` (no Windows, use o Git Bash ou o WSL).

```bash
# caps. 3 a 14: compile o seu programa e confira
g++ -std=c++20 -Wall student-engine/programas/cap05-ler-lance.cpp -o ler-lance
bash tests/confere.sh 05 ./ler-lance

# caps. 15 a 32: o teste já chama o seu motor
bash tests/confere.sh 15

# vários de uma vez (os listados em capitulos-feitos.txt)
bash tests/confere-tudo.sh
```

A partir do cap. 15, você escreve no `student-engine/motor.cpp`. No alto dele estão as funções dos caps. 15 a 17, 19 e 20; mais abaixo, as do contrato. As marcadas com `pronta` já chamam as suas.

Depois do cap. 17, jogue com o seu motor:

```bash
g++ -std=c++20 -Wall -I contracts student-engine/programas/cap17-damas.cpp student-engine/motor.cpp -o damas
./damas                                      # duas pessoas: 22-18, ver, desistir, fim
./damas < examples/partidas/mesa-1.txt       # uma partida gravada
```

No cap. 18 não há função nova. Os testes dele valem no damas 0.5 e nas regras completas: rode `bash tests/confere.sh 18` depois de cada mudança dos caps. 19 a 31. O caderno de casos diz o que ainda falta para o torneio (no fim do livro, `faltam 0`). A partir do cap. 19, use o `cap19-casos.cpp`, com uma ficha por caso:

```bash
g++ -std=c++20 -Wall -I contracts student-engine/programas/cap19-casos.cpp student-engine/motor.cpp -o casos
./casos
```

Depois do cap. 20, o computador joga de pretas, com os lances que o seu motor lista:

```bash
g++ -std=c++20 -Wall -I contracts student-engine/programas/cap20-treino.cpp student-engine/motor.cpp -o treino
./treino                                     # a semente e os lances: 22-18, quais, ver, desistir, fim
```

No cap. 21 há um programa e uma função do motor. Escreva as quatro funções de texto no `student-engine/programas/cap21-comandos.cpp` e a `desfazer` no motor. O `confere-tudo.sh` compila os dois:

```bash
bash tests/confere-tudo.sh 21
```

Depois, cole as quatro funções no `cap21-treino.cpp` e jogue com comandos em texto:

```bash
g++ -std=c++20 -Wall -I contracts student-engine/programas/cap21-treino.cpp student-engine/motor.cpp -o treino
./treino                                     # a semente e um comando por linha: 22-18, desfazer 2, quais, ajuda, fim
```

No cap. 22 o jogo se divide em arquivos. São três tarefas:

1. leve as quatro funções de texto do seu `cap21-comandos.cpp` para o `student-engine/comandos.cpp`, sem a `struct` e sem a lista, que já estão em `contracts/comandos.h`;
2. escreva a `combinar_empate` e ajuste a `situacao`, a `lances_legais` e a `jogar`;
3. divida o `motor.cpp` por assunto, um arquivo por vez, e atualize o `Makefile`.

```bash
bash tests/confere.sh 22
make                                         # compila só o que mudou e cria o programa treino
./treino                                     # agora com o comando empate
```

Os testes compilam todos os `.cpp` da pasta `student-engine/`. Por isso, os programas com `main` ficam em `student-engine/programas/`. Depois da divisão, troque `student-engine/motor.cpp` por `student-engine/*.cpp` nos comandos dos caps. 17 a 20, e use o `cap22-treino.cpp` no lugar do `cap21-treino.cpp`, que tem a própria cópia das funções. No Git Bash do Windows, que não traz o `make`:

```bash
g++ -std=c++20 -Wall -I contracts student-engine/programas/cap22-treino.cpp student-engine/*.cpp -o treino
```

No cap. 23, escreva as três funções do `student-engine/conferir.cpp`. O `contracts/conferir.h` diz o que cada uma promete:

```bash
bash tests/confere.sh 23
make treino23                                # o treino que explica por que recusou
./treino23
```

Se você já dividiu o `motor.cpp`, troque `motor.o` pelos seus arquivos também na regra do `treino23`. Para ver se alguma linha derruba o jogo, use o macaco, que digita ao acaso (a semente e a quantidade de linhas):

```bash
make macaco
echo "9 10000" | ./macaco > linhas.txt
./treino23 < linhas.txt
```

No cap. 24, os testes são seus. Escreva-os em `student-engine/programas/cap24-testes.cpp` **antes** de mudar a regra, e veja o primeiro falhar:

```bash
make testes24                                # os seus testes, com o seu motor
```

Depois escreva a `obrigar_captura`, use-a na `lances_legais` e confira:

```bash
bash tests/confere.sh 24
```

Além dos testes do autor, ele roda os seus: no seu motor, onde têm de passar, e em oito motores errados de propósito (`tests/cap24/defeitos.cpp`), que os seus testes têm de reprovar. Se você já dividiu o `motor.cpp`, troque `motor.o` pelos seus arquivos também na regra do `testes24`.

No cap. 25, escreva as três funções do `student-engine/posicoes.cpp`. O `contracts/posicoes.h` traz o formato dos arquivos e o que cada uma promete. Depois faça a `carregar_posicao`, do motor, chamar a `abrir_posicao`:

```bash
bash tests/confere.sh 25
make problemas                               # os problemas do clube, um em cada arquivo
./problemas
```

Rode o `./problemas` na raiz do repositório: é de lá que ele procura a pasta `examples/posicoes/`. O `rascunho.txt` está errado de propósito. Para acrescentar um problema, crie o arquivo e ponha o nome dele na `lista.txt`. Se você já dividiu o `motor.cpp`, ponha o `posicoes.o` nas regras de todos os programas do seu `Makefile`, porque agora o motor chama a `abrir_posicao`.

No cap. 26, escreva as quatro funções do `student-engine/partidas.cpp`. O `contracts/partidas.h` traz o formato e o que cada uma promete. Depois escreva a `salvar_partida`, do motor, e faça a `carregar_posicao` chamar a `abrir_partida`, que também lê os arquivos do cap. 25:

```bash
bash tests/confere.sh 26
bash tests/confere.sh 25                     # continua passando
make mesa                                    # a partida que continua amanhã
./mesa
```

O `./mesa` guarda cada partida em `nome.partida`, na pasta de onde você o rodou, e o Git não versiona esses arquivos. Se você já dividiu o `motor.cpp`, ponha o `partidas.o` nas regras de todos os programas do seu `Makefile`, porque agora o motor chama a `escrever_partida`.

No cap. 27, escreva as quatro primeiras funções do `student-engine/torneio.cpp`. O `contracts/torneio.h` diz o que cada uma promete:

```bash
bash tests/confere.sh 27
make porta                                   # quem chega digita o nome e lê a mesa
./porta
./porta examples/torneio/lista-do-bruno.txt  # esta tem de ser recusada
```

No cap. 28, escreva as quatro funções seguintes do mesmo arquivo: `vem_antes`, `ordenar_por_selecao`, `ordenar_por_insercao` e `tabela`. As do cap. 27 têm de estar prontas para o mural:

```bash
bash tests/confere.sh 28
make mural                                     # a tabela que vai para a parede
./mural                                        # depois da primeira rodada
./mural examples/torneio/rodadas-1-e-2.txt     # depois da segunda
```

No cap. 29, escreva as três últimas funções do mesmo arquivo, com recursão: `partidas_eliminatorio`, `rodadas_eliminatorio` e `folgas_eliminatorio`:

```bash
bash tests/confere.sh 29
make chave                                     # a fase final em que quem perde sai
./chave                                        # os sete do clube
./chave 40                                     # a escola inteira
```

No cap. 30, o motor ganha a cadeia, a lei da maioria e a dama que voa. As mudanças ficam na `lances_legais` e na `jogar`:

```bash
bash tests/confere.sh 30
make cadeias                                   # o que a regra deixa jogar numa posição
./cadeias                                      # a mesa da Elisa
```

E o caderno de casos do cap. 19 tem de dizer `faltam 0 de 10`.

No cap. 31, escreva as duas funções do `student-engine/avaliar.cpp` e o nível 1 da `lance_do_computador`. O `contracts/avaliar.h` diz o que cada uma promete:

```bash
make testes31                                  # os seus testes, escritos antes do código
bash tests/confere.sh 31
make escolha duelo damas
./escolha                                      # o pior caso de cada lance da mesa do Davi
./duelo                                        # quem escolhe contra quem sorteia, 1.000 partidas
./damas                                        # o damas 1.0
```

Se você já dividiu o `motor.cpp`, ponha o `avaliar.o` nas regras de todos os programas do seu `Makefile`, porque agora o motor chama a `pior_caso`. O `./damas` guarda cada partida em `nome.partida`, como o `./mesa`.

Os testes de todos os capítulos do motor, de uma vez:

```bash
bash tests/confere-tudo.sh 15 16 17 18 19 20 21 22 23 24 25 26 27 28 29 30 31
```

No cap. 31, escreva as duas funções do `student-engine/avaliar.cpp` e o nível 1 da `lance_do_computador`. O `contracts/avaliar.h` diz o que cada uma promete:

```bash
make testes31                                  # os seus testes, escritos antes do código
bash tests/confere.sh 31
make escolha duelo damas
./escolha                                      # o pior caso de cada lance da mesa do Davi
./duelo                                        # quem escolhe contra quem sorteia, 1.000 partidas
./damas                                        # o damas 1.0
```

Se você já dividiu o `motor.cpp`, ponha o `avaliar.o` nas regras de todos os programas do seu `Makefile`, porque agora o motor chama a `pior_caso`. O `./damas` guarda cada partida em `nome.partida`, como o `./mesa`.

Os testes de todos os capítulos do motor, de uma vez:

```bash
bash tests/confere-tudo.sh 15 16 17 18 19 20 21 22 23 24 25 26 27 28 29 30 31
```

Cada teste diz `ok` ou `FALHOU` e o que devia acontecer. Os caps. 1 e 2 são de papel.

## A CI

A cada push, o GitHub compila tudo e roda os testes de todos os capítulos. Ela só fica vermelha se algo não compilar ou travar, ou se falhar um capítulo que você marcou em `capitulos-feitos.txt`.

## Licença

O código é MIT (veja `LICENSE`). Textos e imagens são CC BY 4.0, salvo o que estiver em `CREDITOS.md`.
