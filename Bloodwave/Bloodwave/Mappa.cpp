#define IMM2D_WIDTH 1020
#define IMM2D_HEIGHT 750
#define IMM2D_SCALE 1
#define IMM2D_IMPLEMENTATION
#include "immediate2d.h"
#include <iostream>
#include <vector>
#include <cmath>

struct Proiettile {
    // posizione
    float x = 0;
    float y = 0;  
    // spostamento a ogni frame
    float vx = 0;
    float vy = 0;   
};

void run() {
    UseDoubleBuffering(true);   // evita lo sfarfallio

    int x = 510, y = 375;       // posizione del giocatore
    const int lato = 20;
    const int velocita = 3;

    bool sparato = false;
    // posizione del proiettile
    int px = 0;
    int py = 0;      
    // spostamento a ogni frame
    int vx = 0;
    int vy = 0;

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

        // disegna
        Clear(Black);
        DrawRectangle(0, 0, IMM2D_WIDTH, IMM2D_HEIGHT, DarkGray, White);
        DrawRectangle(x, y, lato, lato, LightGreen);
        if (sparato) DrawCircle(px, py, 4, Yellow);
        Present();

        // se clicco e non c'è già un proiettile, sparo
        if (LeftMousePressed() && !sparato) {
            sparato = true;
            px = x + lato / 2;
            py = y + lato / 2;
            int dx = MouseX() - px;
            int dy = MouseY() - py;
            double dist = sqrt((double)(dx * dx + dy * dy));   // Pitagorawa
            if (dist > 0) {
                vx = (int)round(dx / dist * 12);   // 12 = velocità del colpo
                vy = (int)round(dy / dist * 12);
            }
            else {
                sparato = false;                   // click esattamente sul centro
            }
        }

        if (sparato) {
            px += vx;
            py += vy;
            if (px < 0 || px > IMM2D_WIDTH || py < 0 || py > IMM2D_HEIGHT)
                sparato = false;    // quando il proiettile e' uscito posso risparare
        }

        Wait(16);               // circa 60 frame al secondo
    }
}