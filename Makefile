# Makefile: o que compilar de novo quando um arquivo muda (cap. 22). Rode na raiz: make
# A linha de cada comando começa com um TAB, não com espaços.
OPCOES = -std=c++20 -Wall -I contracts

treino: cap22-treino.o comandos.o partidas.o posicoes.o motor.o
	g++ cap22-treino.o comandos.o partidas.o posicoes.o motor.o -o treino

cap22-treino.o: student-engine/programas/cap22-treino.cpp contracts/motor.h contracts/comandos.h
	g++ $(OPCOES) -c student-engine/programas/cap22-treino.cpp

comandos.o: student-engine/comandos.cpp contracts/comandos.h
	g++ $(OPCOES) -c student-engine/comandos.cpp

# Cap. 22: quando dividir o motor.cpp, troque esta regra por uma para cada arquivo novo
# e ponha todos os .o nas linhas do treino e do treino23.
motor.o: student-engine/motor.cpp contracts/motor.h contracts/posicoes.h contracts/partidas.h
	g++ $(OPCOES) -c student-engine/motor.cpp

# Cap. 23: o treino que explica as recusas. Para jogar: make treino23
treino23: cap23-treino.o conferir.o comandos.o partidas.o posicoes.o motor.o
	g++ cap23-treino.o conferir.o comandos.o partidas.o posicoes.o motor.o -o treino23

cap23-treino.o: student-engine/programas/cap23-treino.cpp contracts/motor.h contracts/comandos.h contracts/conferir.h
	g++ $(OPCOES) -c student-engine/programas/cap23-treino.cpp

conferir.o: student-engine/conferir.cpp contracts/conferir.h contracts/motor.h contracts/comandos.h
	g++ $(OPCOES) -c student-engine/conferir.cpp

macaco: student-engine/programas/cap23-macaco.cpp
	g++ $(OPCOES) student-engine/programas/cap23-macaco.cpp -o macaco

# Cap. 24: os seus testes, com o seu motor. O "assert" para no primeiro que falhar.
testes24: student-engine/programas/cap24-testes.cpp comandos.o partidas.o posicoes.o motor.o
	g++ $(OPCOES) -I tests student-engine/programas/cap24-testes.cpp comandos.o partidas.o posicoes.o motor.o -o testes24
	./testes24

# Cap. 25: os problemas em arquivo. Para jogar: make problemas
problemas: cap25-problemas.o conferir.o comandos.o partidas.o posicoes.o motor.o
	g++ cap25-problemas.o conferir.o comandos.o partidas.o posicoes.o motor.o -o problemas

cap25-problemas.o: student-engine/programas/cap25-problemas.cpp contracts/motor.h contracts/conferir.h contracts/posicoes.h
	g++ $(OPCOES) -c student-engine/programas/cap25-problemas.cpp

posicoes.o: student-engine/posicoes.cpp contracts/posicoes.h contracts/motor.h
	g++ $(OPCOES) -c student-engine/posicoes.cpp

# Cap. 26: a partida que continua amanhã. Para jogar: make mesa
mesa: cap26-mesa.o conferir.o comandos.o partidas.o posicoes.o motor.o
	g++ cap26-mesa.o conferir.o comandos.o partidas.o posicoes.o motor.o -o mesa

cap26-mesa.o: student-engine/programas/cap26-mesa.cpp contracts/motor.h contracts/comandos.h contracts/conferir.h contracts/partidas.h contracts/posicoes.h
	g++ $(OPCOES) -c student-engine/programas/cap26-mesa.cpp

partidas.o: student-engine/partidas.cpp contracts/partidas.h contracts/posicoes.h contracts/motor.h contracts/comandos.h
	g++ $(OPCOES) -c student-engine/partidas.cpp

# Cap. 27: a porta do torneio. Para usar: make porta
porta: cap27-porta.o torneio.o
	g++ cap27-porta.o torneio.o -o porta

cap27-porta.o: student-engine/programas/cap27-porta.cpp contracts/torneio.h
	g++ $(OPCOES) -c student-engine/programas/cap27-porta.cpp

# Cap. 28: a tabela do mural. Para usar: make mural
mural: cap28-mural.o torneio.o
	g++ cap28-mural.o torneio.o -o mural

cap28-mural.o: student-engine/programas/cap28-mural.cpp contracts/torneio.h
	g++ $(OPCOES) -c student-engine/programas/cap28-mural.cpp

# Cap. 29: a fase final em que quem perde sai. Para usar: make chave
chave: cap29-chave.o torneio.o
	g++ cap29-chave.o torneio.o -o chave

cap29-chave.o: student-engine/programas/cap29-chave.cpp contracts/torneio.h
	g++ $(OPCOES) -c student-engine/programas/cap29-chave.cpp

# Cap. 30: o que a regra deixa jogar numa posição. Para usar: make cadeias
cadeias: cap30-cadeias.o partidas.o posicoes.o motor.o
	g++ cap30-cadeias.o partidas.o posicoes.o motor.o -o cadeias

cap30-cadeias.o: student-engine/programas/cap30-cadeias.cpp contracts/motor.h contracts/posicoes.h
	g++ $(OPCOES) -c student-engine/programas/cap30-cadeias.cpp

torneio.o: student-engine/torneio.cpp contracts/torneio.h
	g++ $(OPCOES) -c student-engine/torneio.cpp

limpar:
	rm -f *.o treino treino23 macaco testes24 problemas mesa porta mural chave cadeias
