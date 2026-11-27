#include "raylib.h"
#include "jogo.h"
#include <string.h>


void DesenharTextoFormatado(const char *texto, int x, int y, int tamanhoFonte, int larguraMaxima, Color cor)
{
    char linha[200] = "";
    char palavra[100];

    int posicaoY = y;
    int espaco = MeasureText(" ", tamanhoFonte);

    while (*texto != '\0')
    {
        int i = 0;

        // Captura uma palavra.
        while (*texto != ' ' && *texto != '\n' && *texto != '\0')
        {
            palavra[i] = *texto;
            i++;
            texto++;
        }

        palavra[i] = '\0';

        // Verifica se a palavra cabe na linha atual.
        char teste[200];

        if (linha[0] == '\0')
        {
            strcpy(teste, palavra);
        }
        else
        {
            strcpy(teste, linha);
            strcat(teste, " ");
            strcat(teste, palavra);
        }

        if (MeasureText(teste, tamanhoFonte) > larguraMaxima)
        {
            DrawText(linha, x, posicaoY, tamanhoFonte, cor);

            posicaoY += tamanhoFonte + 10;

            strcpy(linha, palavra);
        }
        else
        {
            strcpy(linha, teste);
        }

        // Avança os espaços entre as palavras.
        while (*texto == ' ')
        {
            texto++;
        }

        // Trata uma quebra de linha do arquivo.
        if (*texto == '\n')
        {
            DrawText(linha, x, posicaoY, tamanhoFonte, cor);

            posicaoY += tamanhoFonte + 10;

            linha[0] = '\0';
            texto++;
        }
    }

    // Desenha o restante do texto.
    if (linha[0] != '\0')
    {
        DrawText(linha, x, posicaoY, tamanhoFonte, cor);
    }
}


void InicializarJogo(void)
{
    SetConfigFlags(FLAG_VSYNC_HINT | FLAG_WINDOW_HIGHDPI);
    InitWindow(1000, 650, "Xeque-Mate no Sertao");
}

void AtualizarJogo(EstadoJogo *estadoAtual, Introducao *introducao)
{
    switch (*estadoAtual)
    {
        case ESTADO_MENU:
            if (IsKeyPressed(KEY_ENTER))
            {
                *estadoAtual = ESTADO_INTRODUCAO;
            }
            break;

        case ESTADO_INTRODUCAO:
            if (IsKeyPressed(KEY_ENTER))
            {
                *estadoAtual = ESTADO_PARTIDA;
            }
            else if (IsKeyPressed(KEY_SPACE))
            {
                introducao->cenaAtual++;

                if (introducao->cenaAtual >= introducao->quantidadeCenas)
                {
                    *estadoAtual = ESTADO_PARTIDA;
                }
            }
            break;

        case ESTADO_PARTIDA:
            break;

        case ESTADO_RESULTADO:
            break;
    }
}


void DesenharJogo(EstadoJogo estadoAtual, Introducao *introducao)
{
    BeginDrawing();

    ClearBackground((Color){20, 18, 16, 255});

    switch (estadoAtual)
    {
        case ESTADO_MENU:
            DrawText("O ÚLTIMO CUSCUZ", 350, 200, 30, GOLD);
            DrawText("XEQUE-MATE NO SERTÃO", 270, 250, 35, GOLD);
            DrawText("PRESSIONE ENTER PARA CONTINUAR", 350, 350, 15, GRAY);
            break;

        case ESTADO_INTRODUCAO:
            DrawText("O ULTIMO CUSCUZ", 350, 100, 30, GOLD);

            DesenharTextoFormatado(
                introducao->cenas[introducao->cenaAtual],
                100, 250, 20, 800, RAYWHITE
            );

            DrawText("ESPACO: PROXIMA CENA", 350, 550, 15, GRAY);
            DrawText("ENTER: PULAR HISTORIA", 350, 580, 15, GRAY);
            break;

        case ESTADO_PARTIDA:
            DrawText("PARTIDA DE XADREZ", 350, 250, 30, GOLD);
            break;

        case ESTADO_RESULTADO:
            DrawText("RESULTADO", 350, 250, 30, GOLD);
            break;
    }

    EndDrawing();
}