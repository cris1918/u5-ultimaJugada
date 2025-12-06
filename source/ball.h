#ifndef BALL_H
#define BALL_H

#include "raylib.h"
#include "raymath.h"

class Ball {
private:
	float friction; // Para frenar la bola

	Texture2D ballTx; // El sprite completo
	Rectangle sourceRec; // Para dibujar una parte del sprite

	int numFrames; // la cantidad de dibujos/frames
	float frameWidth;
	float frameHeight;

	int currentFrame; // Para indicar que dibujo/frame estoy mostrando
	int framesCounter; 
	int framesSpeed; // Velocidad con la que cambio el dibujo/frame

public:
	Vector2 position;
	Vector2 velocity;
	float scale;
	Vector2 resetPos;

	// Métodos:
	Ball(Texture2D tx, Vector2 startPos, float sc); // Constructor
	void UpdateBall();
	void Hit(float power, Vector2 direction); // Para golpear la bola en una dirección x
	void ResetPosition();
	void DrawBall();

	float GetRadius(); // Para obtener el radio de la bola / mitad del lado del cuadrado
	Rectangle GetHitbox(); // Para obtener un hitbox y poder chequear colisiones
};
#endif