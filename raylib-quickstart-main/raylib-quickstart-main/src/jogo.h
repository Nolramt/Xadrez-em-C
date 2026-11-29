
#ifndef JOGO_H
#define JOGO_H

#include "introducao.h"
#include "xadrez.h"

typedef enum {
    ESTADO_MENU,
    ESTADO_INTRODUCAO,
    ESTADO_PARTIDA,
    ESTADO_PROMOCAO,
    ESTADO_RESULTADO,
    ESTADO_SALVAR
} EstadoJogo;

void InicializarJogo(void);
void AtualizarJogo(EstadoJogo *estadoAtual, Introducao *introducao, Tabuleiro *tabuleiro);
void DesenharJogo(EstadoJogo estadoAtual, Introducao *introducao, Tabuleiro *tabuleiro);

#endif
