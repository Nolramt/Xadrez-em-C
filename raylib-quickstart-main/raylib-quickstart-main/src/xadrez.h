
#ifndef XADREZ_H
#define XADREZ_H

#define TAM_TABULEIRO 8

typedef enum {
    VAZIO,
    PEAO,
    TORRE,
    CAVALO,
    BISPO,
    RAINHA,
    REI
} TipoPeca;

typedef enum {
    BRANCO,
    PRETO
} CorPeca;

typedef enum {
    PARTIDA_EM_ANDAMENTO,
    XEQUE_MATE,
    AFOGAMENTO
} ResultadoPartida;

typedef struct {
    TipoPeca tipo;
    CorPeca cor;
    int jaMoveu;
} Peca;

typedef struct {
    Peca casas[TAM_TABULEIRO][TAM_TABULEIRO];
    
    int linhaSelecionada;
    int colunaSelecionada;

    CorPeca vezAtual;

    ResultadoPartida resultado;

    int promocaoPendente;
    int linhaPromocao;
    int colunaPromocao;

    int enPassantDisponivel;
    int linhaEnPassant;
    int colunaEnPassant;
} Tabuleiro;

void InicializarTabuleiro(Tabuleiro *tabuleiro);
void DesenharTabuleiro(Tabuleiro *tabuleiro);
char ObterSimboloPeca(Peca peca);
void DesenharPecas(Tabuleiro *tabuleiro);
void MoverPeca(Tabuleiro *tabuleiro, int linhaOrigem, int colunaOrigem, int linhaDestino, int colunaDestino);
int ValidarMovimento(Tabuleiro *tabuleiro, int linhaOrigem, int colunaOrigem, int linhaDestino, int colunaDestino);
int ReiEmXeque(Tabuleiro *tabuleiro, CorPeca cor);
int MovimentoDeixaReiEmXeque(Tabuleiro *tabuleiro, int linhaOrigem, int colunaOrigem, int linhaDestino, int colunaDestino);
int CasaEstaAmeacada(Tabuleiro *tabuleiro, int linha, int coluna, CorPeca corAtacante);
int ExisteMovimentoLegal(Tabuleiro *tabuleiro, CorPeca cor);
ResultadoPartida VerificarResultado(Tabuleiro *tabuleiro, CorPeca cor);
int PecaPrecisaSerPromovida(Tabuleiro *tabuleiro, int linha, int coluna);
void PromoverPeca(Tabuleiro *tabuleiro, TipoPeca novoTipo);
void DesenharPromocao(void);
int PodeRealizarRoque(Tabuleiro *tabuleiro, CorPeca cor, int lado);
void RealizarRoque(Tabuleiro *tabuleiro, CorPeca cor, int lado);

#endif
