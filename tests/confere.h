// confere.h: um mini verificador de testes para o livro 1.
// Use confere(condicao, "o que devia acontecer") e termine o main com return resumo();
#ifndef CONFERE_H
#define CONFERE_H

#include <iostream>
#include <string>

inline int& acertos_conferidos() { static int n = 0; return n; }
inline int& falhas_conferidas() { static int n = 0; return n; }

inline void confere(bool condicao, const std::string& mensagem) {
    if (condicao) {
        acertos_conferidos()++;
        std::cout << "ok     " << mensagem << "\n" << std::flush;
    } else {
        falhas_conferidas()++;
        std::cout << "FALHOU " << mensagem << "\n" << std::flush;
    }
}

inline int resumo() {
    std::cout << acertos_conferidos() << " ok, " << falhas_conferidas() << " falharam\n";
    return falhas_conferidas() == 0 ? 0 : 1;
}

#endif
