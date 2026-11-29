#include <stdio.h>
#include "salvamento.h"


int SalvarPartida(Tabuleiro *tabuleiro)
{
    // Abre o arquivo para escrita.
    FILE *arquivo = fopen("../dados/partida_salva.txt", "w");

    // Verifica se o arquivo foi aberto corretamente.
    if (arquivo == NULL)
    {

        return 0;
    }

    // Salva as informações das 64 casas.
    for (int linha = 0; linha < TAM_TABULEIRO; linha++)
    {
        for (int coluna = 0; coluna < TAM_TABULEIRO; coluna++)
        {
            Peca peca = tabuleiro->casas[linha][coluna];

            fprintf(arquivo, "%d %d %d\n",
                    peca.tipo,
                    peca.cor,
                    peca.jaMoveu);
        }
    }

    // Salva quem deve jogar.
    fprintf(arquivo, "%d\n", tabuleiro->vezAtual);

    // Salva o resultado da partida.
    fprintf(arquivo, "%d\n", tabuleiro->resultado);

    // Salva as informações da promoção.
    fprintf(arquivo, "%d %d %d\n",
            tabuleiro->promocaoPendente,
            tabuleiro->linhaPromocao,
            tabuleiro->colunaPromocao);

    // Salva as informações do en passant.
    fprintf(arquivo, "%d %d %d\n",
            tabuleiro->enPassantDisponivel,
            tabuleiro->linhaEnPassant,
            tabuleiro->colunaEnPassant);

    // Fecha o arquivo.
    fclose(arquivo);

    return 1;
}


int CarregarPartida(Tabuleiro *tabuleiro)
{
    // Abre o arquivo para leitura.
    FILE *arquivo = fopen("../dados/partida_salva.txt", "r");

    // Verifica se o arquivo foi aberto corretamente.
    if (arquivo == NULL)
    {

        return 0;
    }

    // Carrega as informações das 64 casas.
    for (int linha = 0; linha < TAM_TABULEIRO; linha++)
    {
        for (int coluna = 0; coluna < TAM_TABULEIRO; coluna++)
        {
            Peca *peca = &tabuleiro->casas[linha][coluna];

            if (fscanf(arquivo, "%d %d %d",
                       (int *)&peca->tipo,
                       (int *)&peca->cor,
                       &peca->jaMoveu) != 3)
            {
                fclose(arquivo);
                return 0;
            }
        }
    }

    // Carrega quem deve jogar.
    if (fscanf(arquivo, "%d", (int *)&tabuleiro->vezAtual) != 1)
    {
        fclose(arquivo);
        return 0;
    }

    // Carrega o resultado da partida.
    if (fscanf(arquivo, "%d", (int *)&tabuleiro->resultado) != 1)
    {
        fclose(arquivo);
        return 0;
    }

    // Carrega as informações da promoção.
    if (fscanf(arquivo, "%d %d %d",
               &tabuleiro->promocaoPendente,
               &tabuleiro->linhaPromocao,
               &tabuleiro->colunaPromocao) != 3)
    {
        fclose(arquivo);
        return 0;
    }

    // Carrega as informações do en passant.
    if (fscanf(arquivo, "%d %d %d",
               &tabuleiro->enPassantDisponivel,
               &tabuleiro->linhaEnPassant,
               &tabuleiro->colunaEnPassant) != 3)
    {
        fclose(arquivo);
        return 0;
    }

    // Fecha o arquivo.
    fclose(arquivo);

    // Limpa qualquer seleção anterior.
    tabuleiro->linhaSelecionada = -1;
    tabuleiro->colunaSelecionada = -1;

    return 1;
}

int ExistePartidaSalva(void)
{
    FILE *arquivo = fopen("../dados/partida_salva.txt", "r");

    if (arquivo == NULL)
    {
        return 0;
    }

    fclose(arquivo);

    return 1;
}
