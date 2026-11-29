#ifndef SALVAMENTO_H
#define SALVAMENTO_H

#include "xadrez.h"

// Salva o estado atual da partida em um arquivo.
int SalvarPartida(Tabuleiro *tabuleiro);

// Carrega uma partida salva de um arquivo.
int CarregarPartida(Tabuleiro *tabuleiro);

// Verifica se existe uma partida salva.
int ExistePartidaSalva(void);

#endif
