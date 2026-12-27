#!/usr/bin/env bash
# Compila a tela com o seu motor e abre o tabuleiro: bash gui/jogar.sh
#   Na primeira vez, baixa o raylib (até 4 MB) para gui/raylib/. Não instala nada no computador.
#   MOTOR=pasta usa outro motor; SO_COMPILAR=1 não abre a janela.
set -eu
cd "$(dirname "$0")/.."
VERSAO=6.2
case "$(uname -s)-$(uname -m)" in
  Darwin-*)
    pacote=macos.tar.gz; soma=100437734a44d56ed9d2a1c4b249dbfc6d6cc3477a45e306f9f56fe5f1e2b4ef
    ligar="-framework Cocoa -framework IOKit -framework CoreVideo -framework OpenGL -framework QuartzCore" ;;
  Linux-x86_64)
    pacote=linux_amd64.tar.gz; soma=586bbc32f3596d439382b1c5dbc6c1c573eb7e1d00fe92be7d4deb116883720d
    ligar="-l:libX11.so.6 -lm -lpthread -ldl -lrt" ;;
  Linux-aarch64)
    pacote=linux_arm64.tar.gz; soma=281f3456c9e11c090442f5c1ca923c2c272c8fe53e6693fcd22f07c52f76da5a
    ligar="-l:libX11.so.6 -lm -lpthread -ldl -lrt" ;;
  MINGW*-x86_64|MSYS*-x86_64)
    pacote=win64_mingw-w64.zip; soma=48ba378d100fe7e13fc2c35d708764b855b815596f3b0a31746e37259283961f
    ligar="-lopengl32 -lgdi32 -lwinmm" ;;
  *) echo "não sei qual raylib usar em $(uname -s) $(uname -m); veja gui/README.md"; exit 1 ;;
esac

if [ ! -e gui/raylib/lib/libraylib.a ]; then
  echo "baixando o raylib $VERSAO..."
  mkdir -p gui/raylib gui/build
  curl -fL --progress-bar -o "gui/build/$pacote" \
    "https://github.com/raysan5/raylib/releases/download/$VERSAO/raylib-${VERSAO}_$pacote"
  obtida="$( (sha256sum "gui/build/$pacote" 2>/dev/null || shasum -a 256 "gui/build/$pacote") | cut -d' ' -f1)"
  if [ "$obtida" != "$soma" ]; then
    echo "o arquivo baixado não é o esperado; apague gui/build/$pacote e tente de novo"; exit 1
  fi
  case "$pacote" in
    *.zip) # o tar que vem no Windows abre zip; o do Git Bash, não
           "$SYSTEMROOT/System32/tar.exe" -xf "gui/build/$pacote" -C gui/raylib --strip-components=1 ;;
    *)     tar xzf "gui/build/$pacote" -C gui/raylib --strip-components=1 ;;
  esac
fi

mkdir -p gui/build
echo "compilando a tela com o motor de ${MOTOR:-student-engine}..."
"${CXX:-g++}" -std=c++20 -Wall -O1 -I contracts -isystem gui/raylib/include \
  gui/janela.cpp gui/mesa.cpp gui/revisao.cpp "${MOTOR:-student-engine}"/*.cpp \
  gui/raylib/lib/libraylib.a $ligar -o gui/build/damas-na-tela
[ -n "${SO_COMPILAR:-}" ] || gui/build/damas-na-tela
