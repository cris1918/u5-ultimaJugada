#ifndef GAME_H
#define GAME_H

#include "raylib.h"
#include "Ball.h"
#include "Table.h"

class Game {
private:
	Table* mesa;
	Texture2D tableTx;
	Ball* bola;
	Texture2D ballTexture;
	float hitPower;
	Color powerCol;
	int fps = 60;
	bool showDir;

public:
	Game();
	~Game();
	void RunGame();
	void Update();
	void Draw();
};
#endif