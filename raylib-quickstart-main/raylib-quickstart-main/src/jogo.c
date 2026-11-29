#include "raylib.h"
#include "jogo.h"
#include <string.h>
#include "xadrez.h"
#include <stdlib.h>
#include "salvamento.h"



void DesenharTextoFormatado(const char *texto, int x, int y, int tamanhoFonte, int larguraMaxima, Color cor)
{
    char linhas[50][200];
    char palavra[100];
    char teste[200];

    int quantidadeLinhas = 0;

    linhas[0][0] = '\0';

    while (*texto != '\0' && quantidadeLinhas < 50)
    {
        int i = 0;

        while (*texto != ' ' && *texto != '\n' && *texto != '\0')
        {
            palavra[i] = *texto;
            i++;
            texto++;
        }

        palavra[i] = '\0';

        if (linhas[quantidadeLinhas][0] == '\0')
        {
            strcpy(teste, palavra);
        }
        else
        {
            strcpy(teste, linhas[quantidadeLinhas]);
            strcat(teste, " ");
            strcat(teste, palavra);
        }

        if (MeasureText(teste, tamanhoFonte) > larguraMaxima)
        {
            quantidadeLinhas++;

            if (quantidadeLinhas >= 50)
                break;

            strcpy(linhas[quantidadeLinhas], palavra);
        }
        else
        {
            strcpy(linhas[quantidadeLinhas], teste);
        }

        while (*texto == ' ')
        {
            texto++;
        }

        if (*texto == '\n')
        {
            quantidadeLinhas++;

            if (quantidadeLinhas >= 50)
                break;

            linhas[quantidadeLinhas][0] = '\0';
            texto++;
        }
    }

    if (linhas[quantidadeLinhas][0] != '\0')
    {
        quantidadeLinhas++;
    }

    int alturaLinha = tamanhoFonte + 10;
    int alturaTotal = quantidadeLinhas * alturaLinha;

    int posicaoY = y - alturaTotal / 2;

    for (int i = 0; i < quantidadeLinhas; i++)
    {
        int larguraTexto = MeasureText(linhas[i], tamanhoFonte);

        int posicaoX = x + (larguraMaxima - larguraTexto) / 2;

        DrawText(linhas[i], posicaoX, posicaoY, tamanhoFonte, cor);

        posicaoY += alturaLinha;
    }
}



void InicializarJogo(void)
{
    SetConfigFlags(FLAG_VSYNC_HINT | FLAG_WINDOW_HIGHDPI);
    InitWindow(1000, 650, "Xeque-Mate no Sertao");
}

void AtualizarJogo(EstadoJogo *estadoAtual, Introducao *introducao, Tabuleiro *tabuleiro)
{
    switch (*estadoAtual)
    {
        case ESTADO_MENU:
            // Continua uma partida salva.
            if (IsKeyPressed(KEY_C))
            {
                if (CarregarPartida(tabuleiro))
                {
                    *estadoAtual = ESTADO_PARTIDA;
                }
            }

            // Inicia uma nova partida.
            else if (IsKeyPressed(KEY_N))
            {
                InicializarTabuleiro(tabuleiro);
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
    
        if (IsKeyPressed(KEY_P))
        {
            *estadoAtual = ESTADO_SALVAR;
            break;
        }

        if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
        {
            Vector2 mouse = GetMousePosition();

            int inicioX = 220;
            int inicioY = 45;
            int tamanhoCasa = 70;

            if (mouse.x >= inicioX && mouse.x < inicioX + 560 &&
                mouse.y >= inicioY && mouse.y < inicioY + 560)
            {
                int coluna = (mouse.x - inicioX) / tamanhoCasa;
                int linha = (mouse.y - inicioY) / tamanhoCasa;

                // Verifica se ainda não existe uma peça selecionada.
                if (tabuleiro->linhaSelecionada == -1)
                {
                    if (tabuleiro->casas[linha][coluna].tipo != VAZIO &&
                        tabuleiro->casas[linha][coluna].cor == tabuleiro->vezAtual)
                    {
                        tabuleiro->linhaSelecionada = linha;
                        tabuleiro->colunaSelecionada = coluna;
                    }
                }
                else
                {
                    // Verifica se o jogador clicou em uma peça da própria cor.
                    if (tabuleiro->casas[linha][coluna].tipo != VAZIO &&
                        tabuleiro->casas[linha][coluna].cor == tabuleiro->vezAtual)
                    {
                        if (linha == tabuleiro->linhaSelecionada &&
                            coluna == tabuleiro->colunaSelecionada)
                        {
                            tabuleiro->linhaSelecionada = -1;
                            tabuleiro->colunaSelecionada = -1;
                        }
                        else
                        {
                            tabuleiro->linhaSelecionada = linha;
                            tabuleiro->colunaSelecionada = coluna;
                        }
                    }
                    else if (tabuleiro->casas[tabuleiro->linhaSelecionada][tabuleiro->colunaSelecionada].tipo == REI 
                        && tabuleiro->linhaSelecionada == linha && abs(coluna - tabuleiro->colunaSelecionada) == 2)
                    {
                        int lado;

                        if (coluna > tabuleiro->colunaSelecionada)
                            lado = 0;
                        else
                            lado = 1;

                        if (PodeRealizarRoque(tabuleiro, tabuleiro->vezAtual, lado))
                        {
                            RealizarRoque(tabuleiro, tabuleiro->vezAtual, lado);

                            tabuleiro->linhaSelecionada = -1;
                            tabuleiro->colunaSelecionada = -1;

                            // Troca o jogador atual.
                            if (tabuleiro->vezAtual == BRANCO)
                                tabuleiro->vezAtual = PRETO;
                            else
                                tabuleiro->vezAtual = BRANCO;

                            tabuleiro->resultado = VerificarResultado(
                                tabuleiro,
                                tabuleiro->vezAtual
                            );

                            if (tabuleiro->resultado != PARTIDA_EM_ANDAMENTO)
                                *estadoAtual = ESTADO_RESULTADO;
                        }
                    }

                    else if (ValidarMovimento(tabuleiro, tabuleiro->linhaSelecionada, tabuleiro->colunaSelecionada, linha, coluna)
                    && !MovimentoDeixaReiEmXeque(tabuleiro, tabuleiro->linhaSelecionada, tabuleiro->colunaSelecionada, linha, coluna))
                    {
                        MoverPeca(tabuleiro,tabuleiro->linhaSelecionada,tabuleiro->colunaSelecionada,linha,coluna);
                        if (PecaPrecisaSerPromovida(tabuleiro,linha,coluna))
                        {
                            tabuleiro->promocaoPendente = 1;
                            tabuleiro->linhaPromocao = linha;
                            tabuleiro->colunaPromocao = coluna;
                        }
                        if (tabuleiro->promocaoPendente)
                        {
                            *estadoAtual = ESTADO_PROMOCAO;
                        }

                        tabuleiro->linhaSelecionada = -1;
                        tabuleiro->colunaSelecionada = -1;

                        // Só troca o turno se não houver promoção pendente.
                        if (!tabuleiro->promocaoPendente)
                        {
                            if (tabuleiro->vezAtual == BRANCO)
                                tabuleiro->vezAtual = PRETO;
                            else
                                tabuleiro->vezAtual = BRANCO;

                            // Verifica o resultado para o jogador que acabou de receber a vez.
                            tabuleiro->resultado = VerificarResultado(
                                tabuleiro,
                                tabuleiro->vezAtual
                            );

                            if (tabuleiro->resultado != PARTIDA_EM_ANDAMENTO)
                            {
                                *estadoAtual = ESTADO_RESULTADO;
                            }
                        }
                    }
                }
            }
        }
        break;
        case ESTADO_PROMOCAO:
            if (IsKeyPressed(KEY_ONE))
            {
                PromoverPeca(tabuleiro, RAINHA);
            }
            else if (IsKeyPressed(KEY_TWO))
            {
                PromoverPeca(tabuleiro, TORRE);
            }
            else if (IsKeyPressed(KEY_THREE))
            {
                PromoverPeca(tabuleiro, BISPO);
            }
            else if (IsKeyPressed(KEY_FOUR))
            {
                PromoverPeca(tabuleiro, CAVALO);
            }

            if (!tabuleiro->promocaoPendente)
            {
                // Troca o jogador atual.
                if (tabuleiro->vezAtual == BRANCO)
                    tabuleiro->vezAtual = PRETO;
                else
                    tabuleiro->vezAtual = BRANCO;

                tabuleiro->resultado = VerificarResultado(tabuleiro, tabuleiro->vezAtual
                );

                if (tabuleiro->resultado != PARTIDA_EM_ANDAMENTO)
                    *estadoAtual = ESTADO_RESULTADO;
                else
                    *estadoAtual = ESTADO_PARTIDA;
            }
            break;
    

        case ESTADO_RESULTADO:
            break;
            
        case ESTADO_SALVAR:

            // Salva a partida e fecha o jogo.
            if (IsKeyPressed(KEY_S))
            {
                if (SalvarPartida(tabuleiro))
                {
                    CloseWindow();
                    exit(0);
                }
            }

            // Volta para a partida.
            if (IsKeyPressed(KEY_V))
            {
                *estadoAtual = ESTADO_PARTIDA;
            }

            break;

    }

}


void DesenharJogo(EstadoJogo estadoAtual, Introducao *introducao, Tabuleiro *tabuleiro)
{
    BeginDrawing();

    ClearBackground((Color){20, 18, 16, 255});

    switch (estadoAtual)
    {
        case ESTADO_MENU:
            ClearBackground(BLACK);

            DrawText("XEQUE-MATE NO SERTAO", 260, 180, 40, GOLD);

            if (ExistePartidaSalva())
            {
                DrawText("C - CONTINUAR PARTIDA", 330, 320, 25, WHITE);
                DrawText("N - NOVA PARTIDA", 330, 370, 25, WHITE);
            }
            else
            {
                DrawText("N - NOVA PARTIDA", 330, 350, 25, WHITE);
            }
            break;

        case ESTADO_INTRODUCAO:
            DrawText("O ULTIMO CUSCUZ", 350, 100, 30, GOLD);

            DesenharTextoFormatado(
                introducao->cenas[introducao->cenaAtual],
                100, 350, 20, 800, RAYWHITE
            );

            DrawText("ESPACO: PROXIMA CENA", 350, 550, 15, GRAY);
            DrawText("ENTER: PULAR HISTORIA", 350, 580, 15, GRAY);
            break;

        case ESTADO_PARTIDA:
            DesenharTabuleiro(tabuleiro);
            DesenharPecas(tabuleiro);
            if (ReiEmXeque(tabuleiro, BRANCO))
            {
                DrawText("REI BRANCO EM XEQUE!", 350, 620, 20, RED);
            }

            if (ReiEmXeque(tabuleiro, PRETO))
            {
                DrawText("REI PRETO EM XEQUE!", 350, 590, 20, RED);
            }
            break;

        case ESTADO_RESULTADO:
            ClearBackground(RAYWHITE);

            if (tabuleiro->resultado == XEQUE_MATE)
            {
                if (tabuleiro->vezAtual == BRANCO)
                {
                    DrawText("PLAYER 2 VENCEU!", 300, 250, 40, BLACK);
                }
                else
                {
                    DrawText("PLAYER 1 VENCEU!", 300, 250, 40, BLACK);
                }

                DrawText("O cuscuz esta garantido!", 350, 320, 25, DARKGRAY);
            }
            else if (tabuleiro->resultado == AFOGAMENTO)
            {
                DrawText("EMPATE!", 400, 250, 40, BLACK);
                DrawText("Ninguem levou o cuscuz!", 350, 320, 25, DARKGRAY);
            }
            break;

        case ESTADO_PROMOCAO:
            DesenharTabuleiro(tabuleiro);
            DesenharPecas(tabuleiro);
            DesenharPromocao();
            break;

        case ESTADO_SALVAR:

            // Desenha o tabuleiro ao fundo.
            DesenharTabuleiro(tabuleiro);
            DesenharPecas(tabuleiro);

            // Desenha o painel de confirmação.
            DrawRectangle(250, 200, 500, 230, DARKGRAY);
            DrawRectangleLines(250, 200, 500, 230, GOLD);

            DrawText("SALVAR PARTIDA?", 365, 235, 30, GOLD);

            DrawText("S - Salvar e sair", 365, 300, 22, WHITE);
            DrawText("V - Voltar ao jogo", 365, 345, 22, WHITE);

            break;


    }
            

    EndDrawing();
}