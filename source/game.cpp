#include "Game.h"
#include "textoCentradoMolde.h"

Game::Game() {
	InitWindow(800, 600, "Ultima Jugada");
	SetTargetFPS(fps);

	tableTx = LoadTexture("assets/mesa.png");;
	ballTexture = LoadTexture("assets/bolaNegra.png");

	bola = new Ball(ballTexture, { 400,300 }, 4.0f);
	mesa = new Table(tableTx);

	hitPower = 5.0f; // Potencia inicial
	powerCol = GREEN;

	showDir = false;
}

Game::~Game() {
	delete bola;
	delete mesa;
	UnloadTexture(ballTexture);
	UnloadTexture(tableTx);
	CloseWindow();
}

void Game::RunGame() {
	while (!WindowShouldClose()) {
		Update();
		Draw();
	}
}

void Game::Update() {
	// Si movemos la ruedita aumentamos o disminuimos la potencia de tiro
	float wheel = GetMouseWheelMove();
	if (wheel != 0) {
		hitPower += wheel * 5;
		// Clamping para evitar que la potencia baje de 1 o pase de 120
		if (hitPower < 1.0f) { hitPower = 1.0f; } // Minimo
		if (hitPower > 120.0f) { hitPower = 120.0f; } // Maximo
	}

	// Reviso si el mouse esta dentro de la bola y presiono
	if (IsMouseButtonReleased(MOUSE_BUTTON_LEFT)) {
		Vector2 mousePos = GetMousePosition();
		// Golpeamos la bola
		if (CheckCollisionPointRec(mousePos, bola->GetHitbox())) {
			bola->Hit(hitPower, mousePos);
		}
	}

	if (IsKeyPressed(KEY_R)) {
		bola->ResetPosition();
		fps = 60;
		SetTargetFPS(fps);
	}

	bola->UpdateBall();

	float radius = bola->GetRadius();

	// Si choco contra el borde superior/inferior invierto la velocidad en y
	if (CheckCollisionCircleRec(bola->position, radius, mesa->borders[0]) || CheckCollisionCircleRec(bola->position, radius, mesa->borders[1])) {
		bola->velocity.y *= -1;
	}
	// Si choco contra el borde derecho/izquierdo invierto la velocidad en x
	if (CheckCollisionCircleRec(bola->position, radius, mesa->borders[2]) || CheckCollisionCircleRec(bola->position, radius, mesa->borders[3])) {
		bola->velocity.x *= -1;
	}

	if (IsKeyDown(KEY_UP)) {
		fps++;
		SetTargetFPS(fps);
	}
	if (IsKeyDown(KEY_DOWN)) {
		fps--;
		SetTargetFPS(fps);
	}

	// Detalle de color para marcar la potencia
	if (hitPower <= 20.0) { powerCol = GREEN; }
	if (hitPower > 20.0 && hitPower <= 50.0) { powerCol = YELLOW; }
	if (hitPower > 50.0 && hitPower <= 100.0) { powerCol = ORANGE; }
	if (hitPower > 100.0) { powerCol = RED; }

}

void Game::Draw() {
	BeginDrawing();
	ClearBackground(DARKBLUE);

	// Dibujo la mesa y el personaje
	mesa->DrawTable();
	bola->DrawBall();

	// Marco qué parte de la bola golpeo
	Vector2 mousePos = GetMousePosition();
	if (CheckCollisionPointRec(mousePos, bola->GetHitbox())) {
		DrawCircleV(mousePos, 5.0f, powerCol);
	}

	// Información para el jugador
	textoCentrado(TextFormat("FPS REALES: %i", GetFPS()), 800, 10, 20, LIGHTGRAY);
	textoCentrado(TextFormat("POTENCIA: %.1f", hitPower), 800, 500, 20, powerCol);
	textoCentrado("Ruedita para potencia. Click para disparar. R para reiniciar", 800, 560, 20, LIGHTGRAY);

	EndDrawing();
}