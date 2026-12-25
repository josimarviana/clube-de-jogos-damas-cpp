// Testes do cap. 18: a rede de segurança da Parte II.
// Nenhuma função nova: o que vale aqui vale no damas 0.5 e vale nas regras completas do torneio.
// Rode depois de cada mudança dos caps. 19 a 31. Estes testes nunca podem falhar.
#include "confere.h"
#include "posicao.h"

// Joga o texto numa cópia e devolve a partida depois.
Partida depois(Partida p, const std::string& texto) {
    jogar(p, lance(texto));
    return p;
}

bool recusa_sem_mudar(const Partida& p, const std::string& texto) {
    Partida q = p;
    return !eh_legal(p, lance(texto)) && !jogar(q, lance(texto))
        && q.tabuleiro == p.tabuleiro && q.vez == p.vez;
}

// A eh_legal e a jogar dão a mesma resposta em todos os pares de casas?
bool concordam(const Partida& p) {
    for (int origem = 1; origem <= CASAS; origem++) {
        for (int destino = 1; destino <= CASAS; destino++) {
            Lance x;
            x.origem = origem;
            x.destino = destino;
            Partida q = p;
            if (eh_legal(p, x) != jogar(q, x)) {
                return false;
            }
        }
    }
    return true;
}

int main() {
    Partida inicio = nova_partida();
    Partida solta = posicao(BRANCAS, {{22, PEAO_BRANCO}, {11, PEAO_PRETO}});

    // peões
    confere(eh_legal(solta, lance("22-18")) && eh_legal(solta, lance("22-17")), "peão: um passo para a frente, dos dois lados");
    confere(recusa_sem_mudar(solta, "22-15"), "peão: não anda duas casas sem capturar");
    confere(recusa_sem_mudar(solta, "22-26"), "peão: não anda para trás");
    confere(recusa_sem_mudar(inicio, "11-15"), "vez: as pretas esperam as brancas");
    Partida atras = posicao(BRANCAS, {{14, PEAO_BRANCO}, {18, PEAO_PRETO}, {2, PEAO_PRETO}});
    confere(eh_legal(atras, lance("14x23")), "peão: captura para trás");
    confere(recusa_sem_mudar(posicao(BRANCAS, {{27, PEAO_BRANCO}, {18, PEAO_PRETO}, {1, PEAO_PRETO}}), "27x9"),
            "peão: não captura de longe");

    // a obrigação é só de quem pode capturar
    Partida outro = posicao(BRANCAS, {{18, PEAO_BRANCO}, {30, PEAO_BRANCO}, {15, PEAO_PRETO}, {11, PEAO_PRETO}});
    confere(eh_legal(outro, lance("30-26")), "obrigação: a captura das pretas não prende as brancas");
    confere(eh_legal(inicio, lance("22-18")), "obrigação: sem captura, o lance simples vale");
    Partida duas = posicao(BRANCAS, {{22, PEAO_BRANCO}, {23, PEAO_BRANCO}, {18, PEAO_PRETO}, {1, PEAO_PRETO}});
    confere(eh_legal(duas, lance("22x15")) && eh_legal(duas, lance("23x14")), "obrigação: entre capturas iguais, o jogador escolhe");

    // damas
    Partida dama = posicao(BRANCAS, {{18, DAMA_BRANCA}, {1, PEAO_PRETO}});
    confere(eh_legal(dama, lance("18-15")) && eh_legal(dama, lance("18-22")), "dama: anda nos dois sentidos");
    confere(recusa_sem_mudar(dama, "18-17") && recusa_sem_mudar(dama, "18-10"), "dama: só na diagonal");
    Partida propria = posicao(BRANCAS, {{29, DAMA_BRANCA}, {22, PEAO_BRANCO}, {4, PEAO_PRETO}});
    confere(recusa_sem_mudar(propria, "29-18") && recusa_sem_mudar(propria, "29-15"), "dama: não pula a própria peça");
    Partida parede = posicao(BRANCAS, {{29, DAMA_BRANCA}, {22, PEAO_PRETO}, {18, PEAO_PRETO}});
    confere(recusa_sem_mudar(parede, "29-15") && recusa_sem_mudar(parede, "29x15"), "dama: não pula duas peças juntas");
    Partida perto = posicao(BRANCAS, {{29, DAMA_BRANCA}, {25, PEAO_PRETO}, {1, PEAO_PRETO}});
    confere(eh_legal(perto, lance("29x22")), "dama: captura a peça vizinha");

    // captura e vez
    Partida uma = depois(duas, "22x15");
    confere(na_casa(uma, 18) == VAZIA && na_casa(uma, 15) == PEAO_BRANCO && contar(uma, PEAO_PRETO) == 1, "captura: a peça tomada sai, e só ela");
    confere(vez(uma) == PRETAS, "captura: sem outra peça para tomar, a vez passa");
    Partida cadeia = posicao(BRANCAS, {{27, PEAO_BRANCO}, {23, PEAO_PRETO}, {14, PEAO_PRETO}, {1, PEAO_PRETO}});
    Partida jogada = depois(cadeia, "27x18x9");
    bool inteira = na_casa(jogada, 9) == PEAO_BRANCO && contar(jogada, PEAO_PRETO) == 1;
    bool intacta = jogada.tabuleiro == cadeia.tabuleiro && vez(jogada) == BRANCAS;
    confere(inteira || intacta, "cadeia: joga inteira ou não joga nada");
    confere(recusa_sem_mudar(cadeia, "27x18x11"), "cadeia: um salto errado recusa a cadeia toda");

    // promoção e fim
    confere(na_casa(depois(posicao(BRANCAS, {{5, PEAO_BRANCO}, {12, PEAO_PRETO}}), "5-1"), 1) == DAMA_BRANCA, "promoção: chegou à última linha, vira dama");
    Partida presa = posicao(PRETAS, {{20, PEAO_PRETO}, {24, PEAO_BRANCO}, {27, PEAO_BRANCO}});
    confere(situacao(presa) == VITORIA_BRANCAS, "fim: a peça da Ana, presa na 20");
    confere(situacao(inicio) == EM_ANDAMENTO, "fim: a partida começa em andamento");

    // as duas respostas do motor
    confere(concordam(inicio) && concordam(atras) && concordam(cadeia), "acordo: eh_legal e jogar respondem igual, com peões");
    confere(concordam(dama) && concordam(propria) && concordam(perto), "acordo: eh_legal e jogar respondem igual, com damas");
    return resumo();
}
