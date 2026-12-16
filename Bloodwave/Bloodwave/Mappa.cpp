#define IMM2D_WIDTH 1020
#define IMM2D_HEIGHT 750
#define IMM2D_SCALE 1
#define IMM2D_IMPLEMENTATION
#include "immediate2d.h"
#include <iostream>
using namespace std;

void run() {
    UseDoubleBuffering(true);   // evita lo sfarfallio

    int x = 310, y = 230;       // posizione del giocatore
    const int lato = 20;        
    const int velocita = 4;

    while (true) {

        // leggi i tasti
        if (GetAsyncKeyState('W') & 0x8000) y -= velocita;
        if (GetAsyncKeyState('S') & 0x8000) y += velocita;
        if (GetAsyncKeyState('A') & 0x8000) x -= velocita;
        if (GetAsyncKeyState('D') & 0x8000) x += velocita;

        // resta dentro l'arena
        if (x < 0) x = 0;
        if (x > IMM2D_WIDTH - lato) x = IMM2D_WIDTH - lato;
        if (y < 0) y = 0;
        if (y > IMM2D_HEIGHT - lato) y = IMM2D_HEIGHT - lato;

        // 2. disegna
        Clear(Black);
        DrawRectangle(0,0,IMM2D_WIDTH, IMM2D_HEIGHT, DarkGray, White);
        DrawRectangle(x, y, lato, lato, LightGreen);
        Present();

        Wait(16);               // circa 60 frame al secondo
    }
}