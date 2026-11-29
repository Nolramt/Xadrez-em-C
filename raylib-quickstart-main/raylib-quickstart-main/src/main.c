#include "raylib.h"
#include "jogo.h"
#include "introducao.h"
#include "resource_dir.h"

/*
Raylib example file.
This is an example main file for a simple raylib project.
Use this as a starting point or replace it with your code.

by Jeffery Myers is marked with CC0 1.0. To view a copy of this license, visit https://creativecommons.org/publicdomain/zero/1.0/

*/

#include "raylib.h"

#include "resource_dir.h"	// utility header for SearchAndSetResourceDir

int main ()
{
	
	InicializarJogo();

	// Utility function from resource_dir.h to find the resources folder and set it as the current working directory so we can load from it
	SearchAndSetResourceDir("resources");

	EstadoJogo estadoAtual = ESTADO_MENU;

	Introducao introducao;
	Tabuleiro tabuleiro;

	CarregarHistoria(&introducao);
	InicializarTabuleiro(&tabuleiro);

	
	// game loop
	while (!WindowShouldClose())		// run the loop until the user presses ESCAPE or presses the Close button on the window
	{
		AtualizarJogo(&estadoAtual, &introducao, &tabuleiro);
		DesenharJogo(estadoAtual, &introducao, &tabuleiro);
	}

	
	// destroy the window and cleanup the OpenGL context
	CloseWindow();
	return 0;
}
