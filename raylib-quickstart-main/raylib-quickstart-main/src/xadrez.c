
#include "xadrez.h"
#include "raylib.h"
#include <stdlib.h>

void InicializarTabuleiro(Tabuleiro *tabuleiro)
{   
    tabuleiro->vezAtual = BRANCO;
    // Preenche todas as casas como vazias.
    for (int linha = 0; linha < TAM_TABULEIRO; linha++)
    {
        for (int coluna = 0; coluna < TAM_TABULEIRO; coluna++)
        {
            tabuleiro->casas[linha][coluna].tipo = VAZIO;
            tabuleiro->casas[linha][coluna].jaMoveu = 0;
        }
    }

    // Posiciona as peças pretas.
    tabuleiro->casas[0][0] = (Peca){TORRE, PRETO};
    tabuleiro->casas[0][1] = (Peca){CAVALO, PRETO};
    tabuleiro->casas[0][2] = (Peca){BISPO, PRETO};
    tabuleiro->casas[0][3] = (Peca){RAINHA, PRETO};
    tabuleiro->casas[0][4] = (Peca){REI, PRETO};
    tabuleiro->casas[0][5] = (Peca){BISPO, PRETO};
    tabuleiro->casas[0][6] = (Peca){CAVALO, PRETO};
    tabuleiro->casas[0][7] = (Peca){TORRE, PRETO};

    // Peões pretos.
    for (int coluna = 0; coluna < TAM_TABULEIRO; coluna++)
    {
        tabuleiro->casas[1][coluna] = (Peca){PEAO, PRETO};
    }

    // Posiciona as peças brancas.
    tabuleiro->casas[7][0] = (Peca){TORRE, BRANCO};
    tabuleiro->casas[7][1] = (Peca){CAVALO, BRANCO};
    tabuleiro->casas[7][2] = (Peca){BISPO, BRANCO};
    tabuleiro->casas[7][3] = (Peca){RAINHA, BRANCO};
    tabuleiro->casas[7][4] = (Peca){REI, BRANCO};
    tabuleiro->casas[7][5] = (Peca){BISPO, BRANCO};
    tabuleiro->casas[7][6] = (Peca){CAVALO, BRANCO};
    tabuleiro->casas[7][7] = (Peca){TORRE, BRANCO};

    // Peões brancos.
    for (int coluna = 0; coluna < TAM_TABULEIRO; coluna++)
    {
        tabuleiro->casas[6][coluna] = (Peca){PEAO, BRANCO};
    }
    tabuleiro->linhaSelecionada = -1;
    tabuleiro->colunaSelecionada = -1;
    tabuleiro->resultado = PARTIDA_EM_ANDAMENTO;
    tabuleiro->promocaoPendente = 0;
    tabuleiro->linhaPromocao = -1;
    tabuleiro->colunaPromocao = -1;
    tabuleiro->enPassantDisponivel = 0;
    tabuleiro->linhaEnPassant = -1;
    tabuleiro->colunaEnPassant = -1;

    
}


void DesenharTabuleiro(Tabuleiro *tabuleiro)
{
    int tamanhoCasa = 70;

    int inicioX = 220;
    int inicioY = 45;

    Color corClara = (Color){238, 216, 181, 255};
    Color corEscura = (Color){145, 100, 65, 255};

    for (int linha = 0; linha < TAM_TABULEIRO; linha++)
    {
        for (int coluna = 0; coluna < TAM_TABULEIRO; coluna++)
        {
            int posicaoX = inicioX + coluna * tamanhoCasa;
            int posicaoY = inicioY + linha * tamanhoCasa;

            if (linha == tabuleiro->linhaSelecionada && coluna == tabuleiro->colunaSelecionada)
            {
                DrawRectangle(posicaoX, posicaoY, tamanhoCasa, tamanhoCasa, GOLD);
            }
            else if ((linha + coluna) % 2 == 0)
            {
                DrawRectangle(posicaoX, posicaoY, tamanhoCasa, tamanhoCasa, corClara);
            }
            else
            {
                DrawRectangle(posicaoX, posicaoY, tamanhoCasa, tamanhoCasa, corEscura);
            }
        }
    }
}

char ObterSimboloPeca(Peca peca)
{
    switch (peca.tipo)
    {
        case REI:
            return 'K';

        case RAINHA:
            return 'Q';

        case TORRE:
            return 'R';

        case BISPO:
            return 'B';

        case CAVALO:
            return 'N';

        case PEAO:
            return 'P';

        default:
            return ' ';
    }
}


void DesenharPecas(Tabuleiro *tabuleiro)
{
    int tamanhoCasa = 70;
    int inicioX = 220;
    int inicioY = 45;

    for (int linha = 0; linha < TAM_TABULEIRO; linha++)
    {
        for (int coluna = 0; coluna < TAM_TABULEIRO; coluna++)
        {
            Peca pecaAtual = tabuleiro->casas[linha][coluna];

            if (pecaAtual.tipo != VAZIO)
            {
                char simbolo = ObterSimboloPeca(pecaAtual);

                int posicaoX = inicioX + coluna * tamanhoCasa;
                int posicaoY = inicioY + linha * tamanhoCasa;

                Color cor = (pecaAtual.cor == BRANCO) ? WHITE : BLACK;

                DrawText(
                    TextFormat("%c", simbolo),
                    posicaoX + 23,
                    posicaoY + 17,
                    35,
                    cor
                );
            }
        }
    }
}

void MoverPeca(Tabuleiro *tabuleiro, int linhaOrigem, int colunaOrigem, int linhaDestino, int colunaDestino)
{
    // Guarda a peça que está na posição de origem.
    Peca peca = tabuleiro->casas[linhaOrigem][colunaOrigem];

    // Verifica se o movimento é uma captura en passant.
    int capturaEnPassant =
        peca.tipo == PEAO &&
        tabuleiro->enPassantDisponivel &&
        linhaDestino == tabuleiro->linhaEnPassant - (peca.cor == BRANCO ? 1 : -1) &&
        colunaDestino == tabuleiro->colunaEnPassant &&
        tabuleiro->casas[linhaDestino][colunaDestino].tipo == VAZIO;

    if (capturaEnPassant)
    {
        tabuleiro->casas[tabuleiro->linhaEnPassant]
                        [tabuleiro->colunaEnPassant].tipo = VAZIO;
    }

    // Verifica se um peão avançou duas casas.
    if (peca.tipo == PEAO && abs(linhaDestino - linhaOrigem) == 2)
    {
        tabuleiro->enPassantDisponivel = 1;
        tabuleiro->linhaEnPassant = linhaDestino;
        tabuleiro->colunaEnPassant = colunaDestino;
    }
    else
    {
        tabuleiro->enPassantDisponivel = 0;
        tabuleiro->linhaEnPassant = -1;
        tabuleiro->colunaEnPassant = -1;
    }

    peca.jaMoveu = 1;


    // Coloca a peça na posição de destino.
    tabuleiro->casas[linhaDestino][colunaDestino] = peca;

    // Esvazia a posição de origem.
    tabuleiro->casas[linhaOrigem][colunaOrigem].tipo = VAZIO;
}

int ValidarMovimento(Tabuleiro *tabuleiro,
                     int linhaOrigem, int colunaOrigem,
                     int linhaDestino, int colunaDestino)
{
    Peca peca = tabuleiro->casas[linhaOrigem][colunaOrigem];

    if (linhaDestino < 0 || linhaDestino >= TAM_TABULEIRO ||
        colunaDestino < 0 || colunaDestino >= TAM_TABULEIRO)
    {
        return 0;
    }

    Peca destino = tabuleiro->casas[linhaDestino][colunaDestino];

    // Não permite movimentar para a própria casa.
    if (linhaOrigem == linhaDestino &&
        colunaOrigem == colunaDestino)
    {
        return 0;
    }

    // Não permite capturar peças da mesma cor.
    if (destino.tipo != VAZIO && destino.cor == peca.cor)
    {
        return 0;
    }

    // REGRAS DO PEAO
    if (peca.tipo == PEAO)
    {
        int direcao;
        int linhaInicial;

        if (peca.cor == BRANCO)
        {
            direcao = -1;
            linhaInicial = 6;
        }
        else
        {
            direcao = 1;
            linhaInicial = 1;
        }

        // Movimento de uma casa.
        if (colunaOrigem == colunaDestino &&
            linhaDestino == linhaOrigem + direcao &&
            destino.tipo == VAZIO)
        {
            return 1;
        }

        // Movimento inicial de duas casas.
        if (colunaOrigem == colunaDestino &&
            linhaOrigem == linhaInicial &&
            linhaDestino == linhaOrigem + (2 * direcao) &&
            destino.tipo == VAZIO &&
            tabuleiro->casas[linhaOrigem + direcao][colunaOrigem].tipo == VAZIO)
        {
            return 1;
        }

        // Captura diagonal.
        if (linhaDestino == linhaOrigem + direcao &&
            (colunaDestino == colunaOrigem + 1 ||
             colunaDestino == colunaOrigem - 1) &&
            destino.tipo != VAZIO &&
            destino.cor != peca.cor)
        {
            return 1;
        }
        // Captura en passant.
        if (tabuleiro->enPassantDisponivel &&
            linhaDestino == linhaOrigem + direcao &&
            (colunaDestino == colunaOrigem + 1 ||
            colunaDestino == colunaOrigem - 1) &&
            linhaDestino == tabuleiro->linhaEnPassant + direcao &&
            colunaDestino == tabuleiro->colunaEnPassant &&
            destino.tipo == VAZIO)
        {
            return 1;
        }

        return 0;
    }

    // REGRAS DA TORRE
    if (peca.tipo == TORRE || peca.tipo == RAINHA && (linhaOrigem == linhaDestino || colunaOrigem == colunaDestino))
    {
        // A torre precisa permanecer na mesma linha ou coluna.
        if (linhaOrigem != linhaDestino &&
            colunaOrigem != colunaDestino)
        {
            return 0;
        }

        int passoLinha = 0;
        int passoColuna = 0;

        if (linhaDestino > linhaOrigem)
            passoLinha = 1;
        else if (linhaDestino < linhaOrigem)
            passoLinha = -1;

        if (colunaDestino > colunaOrigem)
            passoColuna = 1;
        else if (colunaDestino < colunaOrigem)
            passoColuna = -1;

        int linha = linhaOrigem + passoLinha;
        int coluna = colunaOrigem + passoColuna;

        // Verifica se existem peças bloqueando o caminho.
        while (linha != linhaDestino || coluna != colunaDestino)
        {
            if (tabuleiro->casas[linha][coluna].tipo != VAZIO)
            {
                return 0;
            }

            linha += passoLinha;
            coluna += passoColuna;
        }

        return 1;
    }

    // REGRAS DO BISPO
    if (peca.tipo == BISPO || peca.tipo == RAINHA && abs(linhaDestino - linhaOrigem) == abs(colunaDestino - colunaOrigem))
    {
        // O bispo precisa movimentar na diagonal.
        if (abs(linhaDestino - linhaOrigem) !=
            abs(colunaDestino - colunaOrigem))
        {
            return 0;
        }

        int passoLinha = (linhaDestino > linhaOrigem) ? 1 : -1;
        int passoColuna = (colunaDestino > colunaOrigem) ? 1 : -1;

        int linha = linhaOrigem + passoLinha;
        int coluna = colunaOrigem + passoColuna;

        // Verifica se existem peças bloqueando o caminho.
        while (linha != linhaDestino && coluna != colunaDestino)
        {
            if (tabuleiro->casas[linha][coluna].tipo != VAZIO)
            {
                return 0;
            }

            linha += passoLinha;
            coluna += passoColuna;
        }

        return 1;
    }

    // REGRAS DO CAVALO
    if (peca.tipo == CAVALO)
    {
        int diferencaLinha = abs(linhaDestino - linhaOrigem);
        int diferencaColuna = abs(colunaDestino - colunaOrigem);

        if ((diferencaLinha == 2 && diferencaColuna == 1) ||
            (diferencaLinha == 1 && diferencaColuna == 2))
        {
            return 1;
        }

        return 0;
    }

    // REGRAS DO REI
    if (peca.tipo == REI)
    {
        int diferencaLinha = abs(linhaDestino - linhaOrigem);
        int diferencaColuna = abs(colunaDestino - colunaOrigem);

        if (diferencaLinha <= 1 && diferencaColuna <= 1)
        {
            return 1;
        }

        return 0;
    }

    return 0;
}

int ReiEmXeque(Tabuleiro *tabuleiro, CorPeca cor)
{
    int linhaRei = -1;
    int colunaRei = -1;

    // Procura a posição do rei.
    for (int linha = 0; linha < TAM_TABULEIRO; linha++)
    {
        for (int coluna = 0; coluna < TAM_TABULEIRO; coluna++)
        {
            Peca peca = tabuleiro->casas[linha][coluna];

            if (peca.tipo == REI && peca.cor == cor)
            {
                linhaRei = linha;
                colunaRei = coluna;
                break;
            }
        }

        if (linhaRei != -1)
            break;
    }

    // Caso o rei não seja encontrado.
    if (linhaRei == -1)
        return 0;

    // Descobre a cor adversária.
    CorPeca adversario;

    if (cor == BRANCO)
        adversario = PRETO;
    else
        adversario = BRANCO;

    // Verifica se a casa do rei está sendo ameaçada.
    return CasaEstaAmeacada(tabuleiro, linhaRei, colunaRei, adversario);
}

int MovimentoDeixaReiEmXeque(Tabuleiro *tabuleiro, int linhaOrigem, int colunaOrigem, int linhaDestino, int colunaDestino)
{
    // Guarda a peça que será movimentada.
    Peca pecaMovida = tabuleiro->casas[linhaOrigem][colunaOrigem];

    // Guarda a peça que está no destino.
    Peca pecaCapturada = tabuleiro->casas[linhaDestino][colunaDestino];

    // Verifica se o movimento simulado é um en passant.
    int capturaEnPassant =
        pecaMovida.tipo == PEAO &&
        tabuleiro->enPassantDisponivel &&
        linhaDestino == tabuleiro->linhaEnPassant -
                        (pecaMovida.cor == BRANCO ? 1 : -1) &&
        colunaDestino == tabuleiro->colunaEnPassant &&
        pecaCapturada.tipo == VAZIO;

    // Guarda o peão que seria capturado por en passant.
    Peca peaoEnPassant;

    if (capturaEnPassant)
    {
        peaoEnPassant = tabuleiro->casas
            [tabuleiro->linhaEnPassant]
            [tabuleiro->colunaEnPassant];
    }

    // Simula a movimentação.
    tabuleiro->casas[linhaDestino][colunaDestino] = pecaMovida;
    tabuleiro->casas[linhaOrigem][colunaOrigem].tipo = VAZIO;

    // Remove temporariamente o peão capturado por en passant.
    if (capturaEnPassant)
    {
        tabuleiro->casas[tabuleiro->linhaEnPassant]
                        [tabuleiro->colunaEnPassant].tipo = VAZIO;
    }

    // Verifica se o rei ficou em xeque.
    int resultado = ReiEmXeque(tabuleiro, pecaMovida.cor);

    // Restaura a posição original.
    tabuleiro->casas[linhaOrigem][colunaOrigem] = pecaMovida;
    tabuleiro->casas[linhaDestino][colunaDestino] = pecaCapturada;

    // Restaura o peão capturado por en passant.
    if (capturaEnPassant)
    {
        tabuleiro->casas[tabuleiro->linhaEnPassant]
                        [tabuleiro->colunaEnPassant] = peaoEnPassant;
    }

    return resultado;
}

int CasaEstaAmeacada(Tabuleiro *tabuleiro, int linha, int coluna, CorPeca corAtacante)
{
    for (int l = 0; l < TAM_TABULEIRO; l++)
    {
        for (int c = 0; c < TAM_TABULEIRO; c++)
        {
            Peca peca = tabuleiro->casas[l][c];

            if (peca.tipo == VAZIO || peca.cor != corAtacante)
                continue;

            // Verifica os ataques dos peões.
            if (peca.tipo == PEAO)
            {
                int direcao;

                if (peca.cor == BRANCO)
                    direcao = -1;
                else
                    direcao = 1;

                if (linha == l + direcao &&
                    abs(coluna - c) == 1)
                {
                    return 1;
                }
            }
            else if (ValidarMovimento(tabuleiro, l, c, linha, coluna))
            {
                return 1;
            }
        }
    }

    return 0;
}

int ExisteMovimentoLegal(Tabuleiro *tabuleiro, CorPeca cor)
{
    // Percorre todas as casas do tabuleiro.
    for (int linhaOrigem = 0; linhaOrigem < TAM_TABULEIRO; linhaOrigem++)
    {
        for (int colunaOrigem = 0; colunaOrigem < TAM_TABULEIRO; colunaOrigem++)
        {
            Peca peca = tabuleiro->casas[linhaOrigem][colunaOrigem];

            // Ignora casas vazias e peças adversárias.
            if (peca.tipo == VAZIO || peca.cor != cor)
                continue;

            // Testa todas as casas como possíveis destinos.
            for (int linhaDestino = 0; linhaDestino < TAM_TABULEIRO; linhaDestino++)
            {
                for (int colunaDestino = 0; colunaDestino < TAM_TABULEIRO; colunaDestino++)
                {
                    // Verifica se o movimento respeita as regras da peça.
                    if (ValidarMovimento(tabuleiro, linhaOrigem, colunaOrigem, linhaDestino, colunaDestino))
                    {
                        // Verifica se o movimento deixa o próprio rei em xeque.
                        if (!MovimentoDeixaReiEmXeque(tabuleiro, linhaOrigem, colunaOrigem, linhaDestino, colunaDestino))
                        {
                            return 1;
                        }
                    }
                }
            }
        }
    }

    // Nenhuma movimentação legal foi encontrada.
    return 0;
}

ResultadoPartida VerificarResultado(Tabuleiro *tabuleiro, CorPeca cor)
{
    // Verifica se o jogador possui alguma jogada legal.
    if (ExisteMovimentoLegal(tabuleiro, cor))
    {
        return PARTIDA_EM_ANDAMENTO;
    }

    // Se não possui jogadas, verifica se está em xeque.
    if (ReiEmXeque(tabuleiro, cor))
    {
        return XEQUE_MATE;
    }

    // Sem jogadas e sem xeque: afogamento.
    return AFOGAMENTO;
}

int PecaPrecisaSerPromovida(Tabuleiro *tabuleiro, int linha, int coluna)
{
    Peca peca = tabuleiro->casas[linha][coluna];

    // Verifica se existe um peão na posição.
    if (peca.tipo != PEAO)
        return 0;

    // Verifica se o peão branco chegou à última linha.
    if (peca.cor == BRANCO && linha == 0)
        return 1;

    // Verifica se o peão preto chegou à última linha.
    if (peca.cor == PRETO && linha == 7)
        return 1;

    return 0;
}

void PromoverPeca(Tabuleiro *tabuleiro, TipoPeca novoTipo)
{
    if (!tabuleiro->promocaoPendente)
        return;

    tabuleiro->casas[tabuleiro->linhaPromocao]
                    [tabuleiro->colunaPromocao].tipo = novoTipo;
    

    tabuleiro->promocaoPendente = 0;
    tabuleiro->linhaPromocao = -1;
    tabuleiro->colunaPromocao = -1;
}

void DesenharPromocao(void)
{
    DrawRectangle(250, 200, 500, 250, DARKGRAY);

    DrawText("ESCOLHA UMA PECA", 350, 225, 30, RAYWHITE);

    DrawText("1 - RAINHA", 300, 290, 25, RAYWHITE);
    DrawText("2 - TORRE", 300, 330, 25, RAYWHITE);
    DrawText("3 - BISPO", 300, 370, 25, RAYWHITE);
    DrawText("4 - CAVALO", 300, 410, 25, RAYWHITE);
}

int PodeRealizarRoque(Tabuleiro *tabuleiro, CorPeca cor, int lado)
{
    int linha;

    // Determina a linha inicial das peças.
    if (cor == BRANCO)
        linha = 7;
    else
        linha = 0;

    // Verifica se existe um rei na posição inicial.
    if (tabuleiro->casas[linha][4].tipo != REI ||
        tabuleiro->casas[linha][4].cor != cor)
        return 0;

    // Verifica se o rei já se movimentou.
    if (tabuleiro->casas[linha][4].jaMoveu)
        return 0;

    int colunaTorre;

    if (lado == 0)
        colunaTorre = 7;
    else
        colunaTorre = 0;

    // Verifica se existe uma torre da mesma cor.
    if (tabuleiro->casas[linha][colunaTorre].tipo != TORRE ||
        tabuleiro->casas[linha][colunaTorre].cor != cor)
        return 0;

    // Verifica se a torre já se movimentou.
    if (tabuleiro->casas[linha][colunaTorre].jaMoveu)
        return 0;

    // Verifica se as casas entre o rei e a torre estão vazias.
    if (lado == 0)
    {
        // Roque pequeno: verifica as colunas 5 e 6.
        if (tabuleiro->casas[linha][5].tipo != VAZIO ||
            tabuleiro->casas[linha][6].tipo != VAZIO)
            return 0;
    }
    else
    {
        // Roque grande: verifica as colunas 1, 2 e 3.
        if (tabuleiro->casas[linha][1].tipo != VAZIO ||
            tabuleiro->casas[linha][2].tipo != VAZIO ||
            tabuleiro->casas[linha][3].tipo != VAZIO)
            return 0;
    }
    // O rei não pode realizar o roque estando em xeque.
    if (ReiEmXeque(tabuleiro, cor))
        return 0;

    int adversario;

    if (cor == BRANCO)
        adversario = PRETO;
    else
        adversario = BRANCO;

    // Verifica as casas que o rei atravessa.
    if (lado == 0)
    {
        // Roque pequeno: colunas 5 e 6.
        if (CasaEstaAmeacada(tabuleiro, linha, 5, adversario) ||
            CasaEstaAmeacada(tabuleiro, linha, 6, adversario))
            return 0;
    }
    else
    {
        // Roque grande: colunas 3 e 2.
        if (CasaEstaAmeacada(tabuleiro, linha, 3, adversario) ||
            CasaEstaAmeacada(tabuleiro, linha, 2, adversario))
            return 0;
    }
        

return 1;
}

void RealizarRoque(Tabuleiro *tabuleiro, CorPeca cor, int lado)
{
    int linha;

    if (cor == BRANCO)
        linha = 7;
    else
        linha = 0;

    int colunaTorre;
    int colunaDestinoRei;
    int colunaDestinoTorre;

    if (lado == 0)
    {
        // Roque pequeno.
        colunaTorre = 7;
        colunaDestinoRei = 6;
        colunaDestinoTorre = 5;
    }
    else
    {
        // Roque grande.
        colunaTorre = 0;
        colunaDestinoRei = 2;
        colunaDestinoTorre = 3;
    }

    // Guarda o rei e a torre.
    Peca rei = tabuleiro->casas[linha][4];
    Peca torre = tabuleiro->casas[linha][colunaTorre];

    // Marca as duas peças como movimentadas.
    rei.jaMoveu = 1;
    torre.jaMoveu = 1;

    // Posiciona o rei e a torre.
    tabuleiro->casas[linha][colunaDestinoRei] = rei;
    tabuleiro->casas[linha][colunaDestinoTorre] = torre;

    // Limpa as posições originais.
    tabuleiro->casas[linha][4].tipo = VAZIO;
    tabuleiro->casas[linha][colunaTorre].tipo = VAZIO;
}
