#include "Table.h"

Table::Table(Texture2D tx) {
	tableTexture = tx;

	borders[0] = { 0, 0, 800, 74 }; // borde superior
	borders[1] = { 0, 414, 800, 600 }; // borde inferior
	borders[2] = { 0, 0, 68, 600 }; // borde izquierdo
	borders[3] = { 732, 0, 800, 600 }; // borde derecho
}

void Table::DrawTable() {
	DrawTextureEx(tableTexture, Vector2{ 0,0 }, 0.0f, 1.0f, WHITE);
}
