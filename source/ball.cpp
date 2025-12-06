#include "Ball.h"

// Constructor
Ball::Ball(Texture2D tx, Vector2 startPos, float sc) {
	ballTx = tx;
	position = startPos;
	scale = sc;
	velocity = { 0.0f, 0.0f };
	friction = 0.98f; // Multiplico la velocidad por esto para ir reduciendo de a poco
	resetPos = startPos;
	
	// Configuración del sprite
	numFrames = 5;
	frameWidth = (float)(ballTx.width / numFrames); // Divido la imagen por 5 para obtener una sola bola
	frameHeight = (float)ballTx.height; // Alto de la imagen

	// Rectángulo de recorte
	sourceRec = { 0.0f, 0.0f, frameWidth, frameHeight };

	// Para controlar la velocidad de la animación
	currentFrame = 0;
	framesCounter = 0;
	framesSpeed = 8;
}

void Ball::UpdateBall() {
	// Movimiento
	position.x += velocity.x;
	position.y += velocity.y;

	// Fricción (perdida de velocidad) / 10 -> 9.9 -> 9.801... 0
	velocity.x *= friction;
	velocity.y *= friction;
	
	// Animación de sprite
	if (velocity.x > 0.1f || velocity.y > 0.1f) {
		framesCounter++;
		if (framesCounter >= (60 / framesSpeed)) {
			framesCounter = 0;
			currentFrame++; // Cambio el dibujo/frame
			if (currentFrame >= numFrames) { currentFrame = 0; } // luego de 5to dibujo vuelvo al 1ro

			// Me muevo en el eje x del sprite para dar la sensación de animación
			sourceRec.x = (float)currentFrame * frameWidth;
		}
	}

}

float Ball::GetRadius() {
	// El sector que dibujo con la escala final divido 2
	return (frameWidth * scale) / 2.0f;
}

void Ball::Hit(float power, Vector2 mousePos) {
	// A partir de la posición y el mouse obtenemos la dirección del vector (resta de vector)
	Vector2 direction = { position.x - mousePos.x, position.y - mousePos.y };

	// Normalizo el vector a 1 / Acá utilizo raymath
	direction = Vector2Normalize(direction);

	// La potencia se la paso después
	velocity.x = direction.x * power;
	velocity.y = direction.y * power;
}

Rectangle Ball::GetHitbox() {
	float ancho = frameWidth * scale;
	float alto = frameHeight * scale;
	return Rectangle{ position.x - ancho / 2, position.y - alto / 2, ancho, alto };
}

void Ball::ResetPosition() {
	position = resetPos;
	velocity = { 0.0f, 0.0f };
}

void Ball::DrawBall() {
	// Dónde y de qué tamaño dibujamos el sprite
	Rectangle destRec = { position.x, position.y, frameWidth * scale, frameHeight * scale };

	// Centro de la bola
	Vector2 origin = { (frameWidth * scale) / 2, (frameHeight * scale) / 2 };

	DrawTexturePro(ballTx, sourceRec, destRec, origin, 0.0f, WHITE);
}