#define IMM2D_WIDTH 1020
#define IMM2D_HEIGHT 750
#define IMM2D_SCALE 1
#define IMM2D_IMPLEMENTATION
#include "immediate2d.h"
#include <iostream>
#include <vector>
#include <cmath>
#include <cstdlib>
#include <ctime>

struct Proiettile {
    // posizione
    float x = 0;
    float y = 0;  
    // spostamento a ogni frame
    float vx = 0;
    float vy = 0;   
};

struct Nemico {
    double x;
    double y;
    int vita;
    int ricaricaDanno = 0;
};

void run() {
    UseDoubleBuffering(true);   // evita lo sfarfallio
    srand((unsigned int)time(nullptr));


    // =================================================================== G I O C A T O R E ==================================================================================================
  
    bool PlayerVivo = true;
    int x = 510, y = 375;       // posizione del giocatore
    const int lato = 20;
    const int velocita = 3;
    int hpPlayer = 100;
    const int attesaDanno = 60;
    
    // Dash
    int ricaricaDash = 0;
    const int attesaDash = 120;

    int durataDash = 0;
    const int velocitaDash = 15;

    double dashX = 0;
    double dashY = 0;

    bool spazioPrima = false;


    // ====================================================================== P R O I E T T I L I =============================================================================================
   
  
    std::vector<Proiettile> proiettili;
    int ricarica = 0;        
    // 30 frame = circa mezzo secondo
    const int attesa = 45;      
    const float velocitaProiettili = 20;

    
    
    // ====================================================================== N E M I C I ======================================================================================================
   
    const double velNemico = 1.5;

    std::vector<Nemico> nemici = {
        { 50, 50, 100 },
        { 900, 50, 100 },
        { 50, 60, 100 }
    };
   
    
    // ====================================================================== O N D A T E =======================================================================================================

    int ondata = 1;
    int attesaOndata = 0;
    const int pausaOndata = 300;
   
    
    // ================================================================ M E D I K I T ============================================================================================================

    bool medikitPresente = false;
    int medikitX = 0;
    int medikitY = 0;
    
    const int latoMedikit = 18;
    const int curaMedikit = 25;
    
    
    while (true) {

        // Lettura direzione movimento
        int mx = 0;
        int my = 0;

        if (GetAsyncKeyState('W') & 0x8000) my--;
        if (GetAsyncKeyState('S') & 0x8000) my++;
        if (GetAsyncKeyState('A') & 0x8000) mx--;
        if (GetAsyncKeyState('D') & 0x8000) mx++;

        // Ricarica dash
        if (ricaricaDash > 0) {
            ricaricaDash--;
        }

        bool spazioPremuto =
            (GetAsyncKeyState(VK_SPACE) & 0x8000) != 0;

        // Attivazione dash
        if (PlayerVivo && spazioPremuto &&
            !spazioPrima && ricaricaDash == 0) {

            dashX = mx;
            dashY = my;

            // Se il giocatore è fermo, scatta verso il mouse
            if (mx == 0 && my == 0) {
                dashX = MouseX() - (x + lato / 2);
                dashY = MouseY() - (y + lato / 2);
            }

            double distanza = sqrt(dashX * dashX + dashY * dashY);

            if (distanza > 0) {
                dashX /= distanza;
                dashY /= distanza;

                durataDash = 6;
                ricaricaDash = attesaDash;
            }
        }

        spazioPrima = spazioPremuto;

        // Movimento del giocatore
        if (PlayerVivo) {

            if (durataDash > 0) {
                x += (int)round(dashX * velocitaDash);
                y += (int)round(dashY * velocitaDash);

                durataDash--;
            }
            else {
                x += mx * velocita;
                y += my * velocita;
            }
        }

        // resta dentro l'arena
        if (x < 0) x = 0;
        if (x > IMM2D_WIDTH - lato) x = IMM2D_WIDTH - lato;
        if (y < 0) y = 0;
        if (y > IMM2D_HEIGHT - lato) y = IMM2D_HEIGHT - lato;

        // i nemici vanno verso il giocatore
        for (int i = 0; i < (int)nemici.size(); i++) {
            double ex = x - nemici[i].x;
            double ey = y - nemici[i].y;

            double d = sqrt(ex * ex + ey * ey);

            if (d > 1) {
                nemici[i].x += ex / d * velNemico;
                nemici[i].y += ey / d * velNemico;
            }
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


        for (int i = 0; i < (int)nemici.size(); i++) {      //sagoma nemico
            DrawRectangle(
                (int)nemici[i].x,
                (int)nemici[i].y,
                lato,
                lato,
                LightRed
            );
        } 


        DrawRectangle(20, 20, 200, 15, DarkGray, White); //sagoma health
        if (hpPlayer > 0) {
            DrawRectangle(20, 20, hpPlayer * 2, 15, LightGreen);
        }

        //barra di ricarica dash
        DrawRectangle(20, 40, 200, 8, DarkGray, White);
        int caricaDash = 200 * (attesaDash - ricaricaDash) / attesaDash;
        if (caricaDash > 0) {
            DrawRectangle(20, 40, caricaDash, 8, Yellow);
        }

        // Disegno medikit
        if (medikitPresente) {

            DrawRectangle(medikitX, medikitY,
                latoMedikit, latoMedikit, White);

            // Croce verticale
            DrawRectangle(medikitX + 6, medikitY + 3,
                6, 12, LightRed);

            // Croce orizzontale
            DrawRectangle(medikitX + 3, medikitY + 6,
                12, 6, LightRed);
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
                continue;
            }

            // Collisione con uno dei nemici
            for (int j = 0; j < (int)nemici.size(); j++) {

                if (proiettili[i].x >= nemici[j].x &&
                    proiettili[i].x <= nemici[j].x + lato &&
                    proiettili[i].y >= nemici[j].y &&
                    proiettili[i].y <= nemici[j].y + lato) {

                    int dannoProiettile = 15 + rand() % 21;
                    nemici[j].vita -= dannoProiettile;

                    proiettili.erase(proiettili.begin() + i);

                    if (nemici[j].vita <= 0) {

                        //probabilità di generare un medikit
                        if (!medikitPresente && rand() % 4 == 0) {

                            medikitX = (int)nemici[j].x;
                            medikitY = (int)nemici[j].y;

                            medikitPresente = true;
                        }
                        nemici.erase(nemici.begin() + j);
                    }

                    break;
                }
            }
        }


        // Collisioni nemici-giocatore
        for (int i = 0; i < (int)nemici.size(); i++) {

            // Ricarica individuale del nemico
            if (nemici[i].ricaricaDanno > 0) {
                nemici[i].ricaricaDanno--;
            }

            if (PlayerVivo && nemici[i].ricaricaDanno == 0 &&
                x < nemici[i].x + lato &&
                x + lato > nemici[i].x &&
                y < nemici[i].y + lato &&
                y + lato > nemici[i].y) {

                hpPlayer -= 25;
                nemici[i].ricaricaDanno = attesaDanno;

                if (hpPlayer <= 0) {
                    hpPlayer = 0;
                    PlayerVivo = false;
                }
            }
        }

        // Raccolta medikit
        if (PlayerVivo && medikitPresente && hpPlayer < 100 &&
            x < medikitX + latoMedikit &&
            x + lato > medikitX &&
            y < medikitY + latoMedikit &&
            y + lato > medikitY) {

            if (hpPlayer >= 100 - curaMedikit) {
                hpPlayer = 100;
            }
            else {
                hpPlayer += curaMedikit;
            }

            medikitPresente = false;
        }

            // Gestione delle ondate
            if (PlayerVivo && nemici.empty()) {

                // Recupero vita a fine ondata
                if (attesaOndata == 0) {

                    if (hpPlayer >= 50) {
                        hpPlayer = 100;
                    }
                    else {
                        hpPlayer += 50;
                    }
                
                }

                attesaOndata++;

                if (attesaOndata >= pausaOndata) {

                    ondata++;
                    attesaOndata = 0;

                    int numeroNemici = 3 + (ondata - 1) * 2;

                    for (int i = 0; i < numeroNemici; i++) {

                        Nemico n;
                        n.vita = 100;

                        int bordo = rand() % 4;

                        // Bordo superiore
                        if (bordo == 0) {
                            n.x = rand() % (IMM2D_WIDTH - lato);
                            n.y = 0;
                        }

                        // Bordo inferiore
                        else if (bordo == 1) {
                            n.x = rand() % (IMM2D_WIDTH - lato);
                            n.y = IMM2D_HEIGHT - lato;
                        }

                        // Bordo sinistro
                        else if (bordo == 2) {
                            n.x = 0;
                            n.y = rand() % (IMM2D_HEIGHT - lato);
                        }

                        // Bordo destro
                        else {
                            n.x = IMM2D_WIDTH - lato;
                            n.y = rand() % (IMM2D_HEIGHT - lato);
                        }

                        nemici.push_back(n);
                    }
                }
            }

        Wait(16);               // circa 60 frame al secondo
    }
}