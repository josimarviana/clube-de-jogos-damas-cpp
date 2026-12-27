# O tabuleiro na tela

As damas com o mouse, no motor que **você** escreveu. O apêndice C do livro explica esta pasta: <https://cursos.corregorico.com.br/algoritmos-programacao-2/90-tabuleiro-na-tela.html>.

## Jogar

Na pasta do repositório:

```bash
bash gui/jogar.sh
```

Na primeira vez, o comando baixa o raylib 6.2 (de 2 a 4 MB) para `gui/raylib/`, confere o arquivo e compila a tela com a sua pasta `student-engine/`. Nada é instalado no computador: para desfazer, apague `gui/raylib/` e `gui/build/`.

| Sistema | O que precisa |
|---|---|
| Windows | o `g++` da aula 0 (MSYS2 ou w64devkit) e o Git Bash, ou o terminal UCRT64 do MSYS2 com `pacman -S unzip` |
| Linux | o `g++` e uma sessão com ambiente gráfico |
| Mac | as ferramentas de linha de comando (`xcode-select --install`) |

**Laboratório sem internet:** rode uma vez num computador com rede e copie a pasta `gui/raylib/` para os outros do mesmo sistema.

## Os controles

- Clique na peça e na casa de destino. Numa cadeia, clique em cada parada.
- Clicar de novo na peça a solta. As bordas douradas marcam as peças que têm de capturar.
- Pelo teclado: as setas andam, o Enter vale um clique.
- O botão embaixo de "Pretas" troca quem joga: uma pessoa, o computador que sorteia ou o que escolhe.

## O motor ainda não está pronto?

A tela abre assim mesmo e diz o que falta, com o capítulo de cada parte. "Nada" não quer dizer que o motor está certo: quem confere são os testes de `tests/`.

## O que tem aqui

| Arquivo | O que faz |
|---|---|
| `janela.cpp` | desenha com o raylib e avisa onde foi o clique; nenhuma regra |
| `mesa.h`, `mesa.cpp` | o que um clique quer dizer; não conhece o raylib |
| `revisao.h`, `revisao.cpp` | as perguntas que descobrem o que falta no motor |
| `testes/` | 41 testes da mesa, com um motor de mentira; não abrem janela: `bash gui/testar.sh` |
| `fonte/` | a letra Inter, só com os caracteres do português |
