// revisao.h: o que ainda falta no motor, para a tela contar a quem está construindo.
#ifndef REVISAO_H
#define REVISAO_H

#include <string>
#include <vector>

namespace tela {

struct Falta {
    int capitulo = 0;
    std::string funcao;
};

// Faz uma pergunta curta a cada função do contrato. Na ordem dos capítulos.
// Lista vazia não prova que o motor está certo: quem confere são os testes de tests/.
std::vector<Falta> o_que_falta();

}  // namespace tela

#endif
