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

struct DannoVisivo {
    float x;
    float y;
    int valore;
    int durata;
};


// Disegno ogni cifra attraverso una matrice di 3 colonne e 5 righe
void DisegnaCifra(int cifra, int x, int y) {

    const char* numeri[10] = {
        "111101101101111",
        "010110010010111",
        "111001111100111",
        "111001111001111",
        "101101111001001",
        "111100111001111",
        "111100111101111",
        "111001001001001",
        "111101111101111",
        "111101111001111"
    };

    for (int r = 0; r < 5; r++) {
        for (int c = 0; c < 3; c++) {

            if (numeri[cifra][r * 3 + c] == '1') {

                DrawRectangle(x + c * 2,
                    y + r * 2,
                    2, 2, White);
            }
        }
    }
}


void DisegnaArena() {

    Color pavimento = MakeColor(48, 53, 50);
    Color giunture = MakeColor(30, 35, 33);
    Color metallo = MakeColor(66, 72, 68);
    Color gialloIndustriale = MakeColor(180, 145, 45);

    Clear(pavimento);

    // Pannelli del pavimento
    for (int x = 0; x < IMM2D_WIDTH; x += 100) {
        for (int y = 0; y < IMM2D_HEIGHT; y += 100) {

            int tono = 48 + ((x + y) / 100 % 4) * 3;

            DrawRectangle(
                x, y, 100, 100,
                MakeColor(tono, tono + 5, tono + 2),
                giunture
            );

            // Bulloni dei pannelli
            DrawCircle(x + 7, y + 7, 2, metallo);
            DrawCircle(x + 93, y + 93, 2, metallo);
        }
    }

    // Crepe del pavimento
    for (int i = 0; i < 18; i++) {

        int px = 40 + (i * 173) % (IMM2D_WIDTH - 80);
        int py = 40 + (i * 127) % (IMM2D_HEIGHT - 80);

        DrawLine(px, py, px + 13, py + 7,
            1, giunture);

        DrawLine(px + 13, py + 7, px + 20, py + 3,
            1, giunture);

        DrawLine(px + 20, py + 3, px + 29, py + 12,
            1, giunture);
    }

    // Cornice metallica dell'arena
    DrawRectangle(0, 0, IMM2D_WIDTH, 12, metallo);

    DrawRectangle(0, IMM2D_HEIGHT - 12,
        IMM2D_WIDTH, 12, metallo);

    DrawRectangle(0, 0, 12, IMM2D_HEIGHT, metallo);

    DrawRectangle(IMM2D_WIDTH - 12, 0,
        12, IMM2D_HEIGHT, metallo);

    // Segnaletica industriale
    for (int i = 20; i < IMM2D_WIDTH - 25; i += 35) {

        DrawLine(i, 2, i + 12, 10,
            5, gialloIndustriale);

        DrawLine(i, IMM2D_HEIGHT - 10,
            i + 12, IMM2D_HEIGHT - 2,
            5, gialloIndustriale);
    }

    // Marcatura centrale dell'arena
    DrawCircle(IMM2D_WIDTH / 2,
        IMM2D_HEIGHT / 2,
        90, Transparent, metallo);

    DrawCircle(IMM2D_WIDTH / 2,
        IMM2D_HEIGHT / 2,
        100, Transparent, metallo);
}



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
    
    

    //=========================================== D a n n i   F l u t t u a n t i =================================================================================================================
    
    std::vector<DannoVisivo> danniVisivi;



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
        //==================================== disegno della mappa ===================================
        DisegnaArena();

        // ============ Grafica giocatore =========
        if (PlayerVivo) {

            int cx = x + lato / 2;
            int cy = y + lato / 2;

            // Direzione verso il mouse
            double miraX = MouseX() - cx;
            double miraY = MouseY() - cy;

            double distMira = sqrt(miraX * miraX +
                miraY * miraY);

            if (distMira > 0) {
                miraX /= distMira;
                miraY /= distMira;
            }
            else {
                miraX = 1;
                miraY = 0;
            }

            // Ombra del personaggio
            DrawCircle(cx + 2, cy + 3, 11, Black);

            // Corpo
            DrawCircle(cx, cy, 10, DarkGray);
            DrawCircle(cx, cy, 8, LightGreen);

            // Spalle
            DrawCircle(
                cx + (int)(-miraY * 8),
                cy + (int)(miraX * 8),
                4, DarkGray
            );

            DrawCircle(
                cx + (int)(miraY * 8),
                cy + (int)(-miraX * 8),
                4, DarkGray
            );

            // Arma orientata verso il mouse
            for (int k = 7; k <= 20; k++) {

                int armaX = cx + (int)(miraX * k);
                int armaY = cy + (int)(miraY * k);

                DrawCircle(armaX, armaY, 3, Black);
                DrawCircle(armaX, armaY, 2, DarkGray);
            }

            // Casco del giocatore
            DrawCircle(cx, cy, 6, Black);
            DrawCircle(cx, cy, 4, LightGreen);
        }

        // ========== Grafica proiettili ================
        for (int i = 0; i < (int)proiettili.size(); i++) {

            float vx = proiettili[i].vx;
            float vy = proiettili[i].vy;

            float dist = sqrt(vx * vx + vy * vy);

            if (dist > 0) {

                vx /= dist;
                vy /= dist;

                // Scia del proiettile
                for (int k = 14; k > 0; k -= 2) {

                    int sciaX = (int)(proiettili[i].x - vx * k);
                    int sciaY = (int)(proiettili[i].y - vy * k);

                    int raggio = 1;

                    if (k < 8) {
                        raggio = 2;
                    }

                    DrawCircle(sciaX, sciaY, raggio, Yellow);
                }
            }

            // Corpo del proiettile
            DrawCircle(
                (int)proiettili[i].x,
                (int)proiettili[i].y,
                4, Yellow
            );

            // Centro luminoso
            DrawCircle(
                (int)proiettili[i].x,
                (int)proiettili[i].y,
                2, White
            );
        }

        //================= Grafica dei nemici ===============
        for (int i = 0; i < (int)nemici.size(); i++) {

            int cx = (int)nemici[i].x + lato / 2;
            int cy = (int)nemici[i].y + lato / 2;

            // Direzione verso il giocatore
            double dx = x + lato / 2 - cx;
            double dy = y + lato / 2 - cy;

            double dist = sqrt(dx * dx + dy * dy);

            if (dist > 0) {
                dx /= dist;
                dy /= dist;
            }

            // Ombra
            DrawCircle(cx + 2, cy + 3, 11, Black);

            // Corpo
            DrawCircle(cx, cy, 10, Black);
            DrawCircle(cx, cy, 8, LightRed);

            // Braccio sinistro
            DrawCircle(
                cx + (int)(dx * 8 - dy * 6),
                cy + (int)(dy * 8 + dx * 6),
                4, LightRed
            );

            // Braccio destro
            DrawCircle(
                cx + (int)(dx * 8 + dy * 6),
                cy + (int)(dy * 8 - dx * 6),
                4, LightRed
            );

            // Testa
            DrawCircle(cx, cy, 6, DarkGray);
            DrawCircle(cx, cy, 4, LightRed);

            // Occhi
            DrawCircle(
                cx + (int)(dx * 3 - dy * 2),
                cy + (int)(dy * 3 + dx * 2),
                1, Black
            );

            DrawCircle(
                cx + (int)(dx * 3 + dy * 2),
                cy + (int)(dy * 3 - dx * 2),
                1, Black
            );

            //Barra della vita
            int barraX = cx - 15;
            int barraY = cy - 19;

            if (barraY < 0) {
                barraY = cy + 14;
            }

            int larghezzaVita = 30 * nemici[i].vita / 100;

            DrawRectangle(barraX, barraY, 30, 5, Black);

            if (nemici[i].vita > 60) {
                DrawRectangle(barraX, barraY, larghezzaVita, 5, LightGreen);
            }
            else if (nemici[i].vita > 30) {
                DrawRectangle(barraX, barraY, larghezzaVita, 5, Yellow);
            }
            else {
                DrawRectangle(barraX, barraY, larghezzaVita, 5, LightRed);
            }
        }

        //============= sagoma health ====================
        DrawRectangle(20, 20, 200, 15, DarkGray, White); 
        if (hpPlayer > 0) {
            DrawRectangle(20, 20, hpPlayer * 2, 15, LightGreen);
        }

        //===================== barra di ricarica dash ===================
        DrawRectangle(20, 40, 200, 8, DarkGray, White);
        int caricaDash = 200 * (attesaDash - ricaricaDash) / attesaDash;
        if (caricaDash > 0) {
            DrawRectangle(20, 40, caricaDash, 8, Yellow);
        }

        //=========================== Disegno medikit ==========================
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

        // =========================== Animazione danni fluttuanti =====================================
        for (int i = (int)danniVisivi.size() - 1; i >= 0; i--) { 

            int numero = danniVisivi[i].valore;

            int px = (int)danniVisivi[i].x - 7;
            int py = (int)danniVisivi[i].y;

            // Disegno delle decine
            DisegnaCifra(numero / 10, px, py);

            // Disegno delle unita
            DisegnaCifra(numero % 10, px + 8, py);

            // Il numero sale verso l'alto
            danniVisivi[i].y -= 0.6f;

            danniVisivi[i].durata--;

            // Eliminazione del numero
            if (danniVisivi[i].durata <= 0) {
                danniVisivi.erase(danniVisivi.begin() + i);
            }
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

                    // Creazione danno fluttuante
                    DannoVisivo danno;

                    danno.x = (float)nemici[j].x + lato / 2;
                    danno.y = (float)nemici[j].y - 15;

                    if (danno.y < 35) {
                        danno.y = 35;
                    }

                    danno.valore = dannoProiettile;
                    danno.durata = 45;

                    danniVisivi.push_back(danno);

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