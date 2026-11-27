#ifndef INTRODUCAO_H
#define INTRODUCAO_H

#define MAX_CENAS 30
#define MAX_TAMANHO_CENA 1000

typedef struct {
    char cenas[MAX_CENAS][MAX_TAMANHO_CENA];
    int quantidadeCenas;
    int cenaAtual;
} Introducao;

void CarregarHistoria(Introducao *introducao);

#endif