#include "textoCentradoMolde.h"

void textoCentrado(const char* text, int screenWidth, int posY, int size, Color col) {
	// Calculo el tamaño del texto con MeasureText
	int textWidth = MeasureText(text, size);

	// Centrar texto
	int posX = (screenWidth - textWidth) / 2;

	// Dibujamos el texto centrado: texto, posicion, tamaño y color
	DrawText(text, posX, posY, size, col);
}