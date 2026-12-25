# Makefile: o que compilar de novo quando um arquivo muda (cap. 22). Rode na raiz: make
# A linha de cada comando começa com um TAB, não com espaços.
OPCOES = -std=c++20 -Wall -I contracts

treino: cap22-treino.o comandos.o motor.o
	g++ cap22-treino.o comandos.o motor.o -o treino

cap22-treino.o: student-engine/programas/cap22-treino.cpp contracts/motor.h contracts/comandos.h
	g++ $(OPCOES) -c student-engine/programas/cap22-treino.cpp

comandos.o: student-engine/comandos.cpp contracts/comandos.h
	g++ $(OPCOES) -c student-engine/comandos.cpp

# Cap. 22: quando dividir o motor.cpp, troque esta regra por uma para cada arquivo novo
# e ponha todos os .o nas duas linhas do treino.
motor.o: student-engine/motor.cpp contracts/motor.h
	g++ $(OPCOES) -c student-engine/motor.cpp

limpar:
	rm -f *.o treino
