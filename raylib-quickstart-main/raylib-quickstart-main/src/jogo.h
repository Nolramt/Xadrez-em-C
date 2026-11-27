
#ifndef JOGO_H
#define JOGO_H

#include "introducao.h"

typedef enum {
    ESTADO_MENU,
    ESTADO_INTRODUCAO,
    ESTADO_PARTIDA,
    ESTADO_RESULTADO
} EstadoJogo;

void InicializarJogo(void);
void AtualizarJogo(EstadoJogo *estadoAtual, Introducao *introducao);
void DesenharJogo(EstadoJogo estadoAtual, Introducao *introducao);

#endif
