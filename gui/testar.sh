#!/usr/bin/env bash
# Os testes da mesa. Não abrem janela, não usam o raylib nem o seu motor: bash gui/testar.sh
set -eu
cd "$(dirname "$0")/.."
mkdir -p gui/build
"${CXX:-g++}" -std=c++20 -Wall -Wextra -I contracts -I tests -I gui/testes \
    gui/testes/teste-mesa.cpp gui/testes/motor-de-mentira.cpp gui/mesa.cpp -o gui/build/teste-mesa
gui/build/teste-mesa
