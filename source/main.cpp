#ifndef NDEBUG
#include <vld.h> // Visual Leak Detector, útil en modo Debug para detectar fugas de memoria
#endif

#include "Game.h"


int main(void)
{
    // Creamos el juego
    Game juego;

    // Iniciamos el juego
    juego.RunGame();

    return 0;
}

