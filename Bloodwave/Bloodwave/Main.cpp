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


    // =================================================================== G I O C A T O R E ==================================================================================================
  
    bool PlayerVivo = true;
    int x = 510, y = 375;       // posizione del giocatore
    const int lato = 20;
    const int velocita = 3;
    int hpPlayer = 100;
    int ricaricaDanno = 0;
    const int attesaDanno = 60;




    // ====================================================================== P R O I E T T I L I =============================================================================================
   
  
    std::vector<Proiettile> proiettili;
    int ricarica = 0;        
    // 30 frame = circa mezzo secondo
    const int attesa = 45;      
    const float velocitaProiettili = 20;

    
    
    // ====================================================================== N E M I C I ======================================================================================================
   
    //nemico
    double nx = 50, ny = 50;          // posizione del nemico
    const double velNemico = 1.5;     // più lento del giocatore

    //vita nemico
    int vita = 100;
    bool nemicoVivo = true;

   
    
    // ====================================================================== O N D A T E =======================================================================================================

   
    
    
    
    
    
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
        DrawRectangle(0, 0, IMM2D_WIDTH, IMM2D_HEIGHT, DarkGray, White); //mappa
        if (PlayerVivo) DrawRectangle(x, y, lato, lato, LightGreen); //sagoma giocatore
        for (int i = 0; i < (int)proiettili.size(); i++) {
            DrawCircle(                   //sagoma proiettili
                (int)proiettili[i].x,
                (int)proiettili[i].y,
                4,
                Yellow
            );
        }
        if (nemicoVivo) DrawRectangle((int)nx, (int)ny, lato, lato, LightRed); //sagoma nemico
        DrawRectangle(20, 20, 200, 15, DarkGray, White); //sagoma health
        if (hpPlayer > 0) {
            DrawRectangle(20, 20, hpPlayer * 2, 15, LightGreen);
        }
        Present();

        //attesa ricarica
        if (ricarica > 0) {
            ricarica--;
        }
        //creazione proiettile
        if (PlayerVivo && LeftMousePressed() && ricarica == 0) {
            Proiettile p;
            p.x = x + lato / 2;
            p.y = y + lato / 2;

            float dx = MouseX() - p.x;
            float dy = MouseY() - p.y;

            float dist = sqrt(dx * dx + dy * dy);

            if (dist > 0) {
                p.vx = (dx / dist) * velocitaProiettili;
                p.vy = (dy / dist) * velocitaProiettili;

                proiettili.push_back(p);

                ricarica = attesa;
            }
        }

        // Movimento e collisioni dei proiettili
        for (int i = (int)proiettili.size() - 1; i >= 0; i--) {

            proiettili[i].x += proiettili[i].vx;
            proiettili[i].y += proiettili[i].vy;

            // Proiettile fuori dall'arena
            if (proiettili[i].x < 0 ||
                proiettili[i].x > IMM2D_WIDTH ||
                proiettili[i].y < 0 ||
                proiettili[i].y > IMM2D_HEIGHT) {

                proiettili.erase(proiettili.begin() + i);
            }

            // Proiettile colpisce il nemico
            else if (nemicoVivo &&
                proiettili[i].x >= nx &&
                proiettili[i].x <= nx + lato &&
                proiettili[i].y >= ny &&
                proiettili[i].y <= ny + lato) {

                vita -= 25;

                proiettili.erase(proiettili.begin() + i);

                if (vita <= 0) {
                    nemicoVivo = false;
                }
            }
        }

        //se il nemico viene sconfitto = false, nasce uno nuovo
        if (!nemicoVivo) {
            nx = 50;
            ny = 50;
            vita = 100;
            nemicoVivo = true;
        }
        // Attesa tra i danni
        if (ricaricaDanno > 0) {
            ricaricaDanno--;
        }

        // Collisioni nemico-giocatore
        if (nemicoVivo && PlayerVivo && ricaricaDanno == 0 && x < nx + lato && x + lato > nx && y < ny + lato && y + lato > ny) {
            hpPlayer -= 25;
            ricaricaDanno = attesaDanno;

            if(hpPlayer <= 0){
                hpPlayer = 0;
                PlayerVivo = false;
            }
        }
        

        Wait(16);               // circa 60 frame al secondo
    }
}