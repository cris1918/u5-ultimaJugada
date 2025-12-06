#ifndef TABLE_H
#define TABLE_H

#include "raylib.h"

class Table {
private:
	Texture2D tableTexture;

public:
	Rectangle borders[4];

	Table(Texture2D tx); // Constructor
	void DrawTable();
	Rectangle GetHitbox();
};
#endif
