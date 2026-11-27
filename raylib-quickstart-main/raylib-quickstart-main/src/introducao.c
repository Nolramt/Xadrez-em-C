#include <stdio.h>
#include <string.h>
#include "introducao.h"

void CarregarHistoria(Introducao *introducao)
{
    FILE *arquivo = fopen("../dados/historia.txt", "r");

    if (arquivo == NULL)
    {
        printf("Erro ao abrir o arquivo da historia!\n");
        return;
    }

    introducao->quantidadeCenas = 0;
    introducao->cenaAtual = 0;

    // Inicializa todas as cenas vazias.
    for (int i = 0; i < MAX_CENAS; i++)
    {
        introducao->cenas[i][0] = '\0';
    }

    char linha[MAX_TAMANHO_CENA];

    while (fgets(linha, sizeof(linha), arquivo) != NULL)
    {
        // Verifica se a linha está vazia.
        if (linha[0] == '\n' || linha[0] == '\r')
        {
            if (introducao->cenas[introducao->quantidadeCenas][0] != '\0')
            {
                introducao->quantidadeCenas++;
            }

            continue;
        }

        if (introducao->quantidadeCenas < MAX_CENAS)
        {
            strcat(
                introducao->cenas[introducao->quantidadeCenas],
                linha
            );
        }
    }

    // Conta o último parágrafo, caso o arquivo não termine com linha vazia.
    if (introducao->cenas[introducao->quantidadeCenas][0] != '\0')
    {
        introducao->quantidadeCenas++;
    }

    for (int i = 0; i < introducao->quantidadeCenas; i++)
    {
        printf("\n--- CENA %d ---\n", i + 1);
        printf("%s", introducao->cenas[i]);
    }

    fclose(arquivo);
}