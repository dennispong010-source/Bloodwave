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

    bool PlayerVivo = true;
    int x = 510, y = 375;       // posizione del giocatore
    const int lato = 20;
    const int velocita = 3;
    int hpPlayer = 100;

    // posizione del proiettile
    int px = 0;
    int py = 0;      
    // spostamento a ogni frame
    int vx = 0;
    int vy = 0;
    // frame che mancano al prossimo colpo
    int ricarica = 0;        
    // 30 frame = circa mezzo secondo
    const int attesa = 30;      
    bool sparato = false;

   
    //nemico
    double nx = 50, ny = 50;          // posizione del nemico
    const double velNemico = 1.5;     // più lento del giocatore

    //vita nemico
    int vita = 100;
    bool nemicoVivo = true;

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

        // il nemico va verso il giocatore
        double ex = x - nx;
        double ey = y - ny;
        double d = sqrt(ex * ex + ey * ey);
        if (d > 1) {
            nx += ex / d * velNemico;
            ny += ey / d * velNemico;
        }
        // disegna
        Clear(Black);
        if (PlayerVivo)DrawRectangle(0, 0, IMM2D_WIDTH, IMM2D_HEIGHT, DarkGray, White);
        DrawRectangle(x, y, lato, lato, LightGreen);
        if (sparato) DrawCircle(px, py, 4, Yellow);
        if (nemicoVivo) DrawRectangle((int)nx, (int)ny, lato, lato, LightRed);
        Present();

        //attesa ricarica
        if (ricarica > 0) ricarica--;

        if (LeftMousePressed() && ricarica == 0) {
            ricarica = attesa;
            sparato = true;
            px = x + lato / 2;
            py = y + lato / 2;
            int dx = MouseX() - px;
            int dy = MouseY() - py;
            double dist = sqrt((double)(dx * dx + dy * dy));
            if (dist > 0) {
                vx = (int)round(dx / dist * 12);
                vy = (int)round(dy / dist * 12);
            }
            else {
                sparato = false;
            }
        }   

        //muovi il colpo
        if (sparato) {
            px += vx;
            py += vy;
            if (px < 0 || px > IMM2D_WIDTH || py < 0 || py > IMM2D_HEIGHT)
                sparato = false;
        }
        //se il colpo tocca il nemico, al nemico viene tolto 25 di vita, arrivato a zero sparisce
        if (nemicoVivo && sparato && px >= nx && px <= nx + lato && py >= ny && py <= ny + lato) {
            vita -= 25;
            sparato = false;        // il colpo sparisce quando colpisce
            if (vita <= 0) nemicoVivo = false;
        }

        //se il nemico viene sconfitto = false, nasce uno nuovo
        if (!nemicoVivo) {
            nx = 50;
            ny = 50;
            vita = 100;
            nemicoVivo = true;
        }
        //se il nemico tocca il giocatore
        if (nemicoVivo && PlayerVivo && x >= nx && x <= nx + lato && y >= ny && y <= ny + lato) {
            vita -= 25;
            colpito = false;
            if (vita <= 0) PlayerVivo = false;
        }

        Wait(16);               // circa 60 frame al secondo
    }
}