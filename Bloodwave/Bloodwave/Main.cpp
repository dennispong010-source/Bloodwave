#define IMM2D_WIDTH 1020
#define IMM2D_HEIGHT 750
#define IMM2D_SCALE 1
#define IMM2D_IMPLEMENTATION
#include "immediate2d.h"
#include <vector>
#include <cmath>
#include <cstdlib>
#include <ctime>
#include <string>

// ==================== STRUTTURE ====================

struct Proiettile {
    float x = 0;
    float y = 0;
    float vx = 0;
    float vy = 0;
    int raggio = 4;
    int bonusDanno = 0;
};

struct Nemico {
    double x = 0;
    double y = 0;
    int vita = 100;
    int ricaricaDanno = 0;
};

struct DannoVisivo {
    float x = 0;
    float y = 0;
    int valore = 0;
    int durata = 0;
};

// ==================== FUNZIONI DI GIOCO ====================

// Controlla se due rettangoli si sovrappongono.
bool Collisione(double x1, double y1, int lato1,
    double x2, double y2, int lato2) {
    return x1 < x2 + lato2 && x1 + lato1 > x2 &&
        y1 < y2 + lato2 && y1 + lato1 > y2;
}

// Cerca il punto del rettangolo piu vicino al proiettile.
bool ColpisceNemico(const Proiettile& p, const Nemico& n, int lato) {
    double vicinoX = p.x;
    double vicinoY = p.y;

    if (vicinoX < n.x) vicinoX = n.x;
    if (vicinoX > n.x + lato) vicinoX = n.x + lato;
    if (vicinoY < n.y) vicinoY = n.y;
    if (vicinoY > n.y + lato) vicinoY = n.y + lato;

    double dx = p.x - vicinoX;
    double dy = p.y - vicinoY;

    return dx * dx + dy * dy <= p.raggio * p.raggio;
}

// Genera un nemico su uno dei quattro bordi dell'arena.
Nemico GeneraNemico(int lato) {
    Nemico n;
    int bordo = std::rand() % 4;

    if (bordo == 0) {
        n.x = std::rand() % (IMM2D_WIDTH - lato + 1);
        n.y = 0;
    }
    else if (bordo == 1) {
        n.x = std::rand() % (IMM2D_WIDTH - lato + 1);
        n.y = IMM2D_HEIGHT - lato;
    }
    else if (bordo == 2) {
        n.x = 0;
        n.y = std::rand() % (IMM2D_HEIGHT - lato + 1);
    }
    else {
        n.x = IMM2D_WIDTH - lato;
        n.y = std::rand() % (IMM2D_HEIGHT - lato + 1);
    }

    return n;
}

// Attesa casuale da 480 a 900 frame (circa 8-15 secondi a 60 FPS).
int AttesaPowerUp() {
    return 480 + std::rand() % 421;
}

// ==================== GRAFICA ARENA ====================

void DisegnaArena() {
    constexpr Color pavimento = MakeColor(48, 53, 50);
    constexpr Color giunture = MakeColor(30, 35, 33);
    constexpr Color metallo = MakeColor(66, 72, 68);
    constexpr Color gialloIndustriale = MakeColor(180, 145, 45);

    Clear(pavimento);

    // Pannelli e bulloni
    for (int x = 0; x < IMM2D_WIDTH; x += 100) {
        for (int y = 0; y < IMM2D_HEIGHT; y += 100) {
            int tono = 48 + ((x + y) / 100 % 4) * 3;

            DrawRectangle(x, y, 100, 100,
                MakeColor(tono, tono + 5, tono + 2), giunture);
            DrawCircle(x + 7, y + 7, 2, metallo);
            DrawCircle(x + 93, y + 93, 2, metallo);
        }
    }

    // Crepe
    for (int i = 0; i < 18; i++) {
        int px = 40 + (i * 173) % (IMM2D_WIDTH - 80);
        int py = 40 + (i * 127) % (IMM2D_HEIGHT - 80);

        DrawLine(px, py, px + 13, py + 7, 1, giunture);
        DrawLine(px + 13, py + 7, px + 20, py + 3, 1, giunture);
        DrawLine(px + 20, py + 3, px + 29, py + 12, 1, giunture);
    }

    // Cornice metallica
    DrawRectangle(0, 0, IMM2D_WIDTH, 12, metallo);
    DrawRectangle(0, IMM2D_HEIGHT - 12, IMM2D_WIDTH, 12, metallo);
    DrawRectangle(0, 0, 12, IMM2D_HEIGHT, metallo);
    DrawRectangle(IMM2D_WIDTH - 12, 0, 12, IMM2D_HEIGHT, metallo);

    // Segnaletica gialla
    for (int i = 20; i < IMM2D_WIDTH - 25; i += 35) {
        DrawLine(i, 2, i + 12, 10, 5, gialloIndustriale);
        DrawLine(i, IMM2D_HEIGHT - 10, i + 12,
            IMM2D_HEIGHT - 2, 5, gialloIndustriale);
    }

    // Cerchi centrali
    DrawCircle(IMM2D_WIDTH / 2, IMM2D_HEIGHT / 2, 90, Transparent, metallo);
    DrawCircle(IMM2D_WIDTH / 2, IMM2D_HEIGHT / 2, 100, Transparent, metallo);
}

// ==================== GRAFICA GIOCATORE ====================

void DisegnaGiocatore(int x, int y, int lato) {
    int cx = x + lato / 2;
    int cy = y + lato / 2;

    double miraX = MouseX() - cx;
    double miraY = MouseY() - cy;
    double distanza = std::sqrt(miraX * miraX + miraY * miraY);

    if (distanza > 0) {
        miraX /= distanza;
        miraY /= distanza;
    }
    else {
        miraX = 1;
        miraY = 0;
    }

    // Ombra e corpo
    DrawCircle(cx + 2, cy + 3, 11, Black);
    DrawCircle(cx, cy, 10, DarkGray);
    DrawCircle(cx, cy, 8, LightGreen);

    // Spalle
    DrawCircle(cx + (int)(-miraY * 8), cy + (int)(miraX * 8), 4, DarkGray);
    DrawCircle(cx + (int)(miraY * 8), cy + (int)(-miraX * 8), 4, DarkGray);

    // Arma
    for (int k = 7; k <= 20; k++) {
        int armaX = cx + (int)(miraX * k);
        int armaY = cy + (int)(miraY * k);

        DrawCircle(armaX, armaY, 3, Black);
        DrawCircle(armaX, armaY, 2, DarkGray);
    }

    // Casco
    DrawCircle(cx, cy, 6, Black);
    DrawCircle(cx, cy, 4, LightGreen);
}

// ==================== GRAFICA NEMICI ====================

void DisegnaNemici(const std::vector<Nemico>& nemici, int x, int y, int lato) {
    for (int i = 0; i < (int)nemici.size(); i++) {
        int cx = (int)nemici[i].x + lato / 2;
        int cy = (int)nemici[i].y + lato / 2;

        double dx = x + lato / 2 - cx;
        double dy = y + lato / 2 - cy;
        double distanza = std::sqrt(dx * dx + dy * dy);

        if (distanza > 0) {
            dx /= distanza;
            dy /= distanza;
        }

        // Ombra e corpo
        DrawCircle(cx + 2, cy + 3, 11, Black);
        DrawCircle(cx, cy, 10, Black);
        DrawCircle(cx, cy, 8, LightRed);

        // Braccia rivolte verso il giocatore
        DrawCircle(cx + (int)(dx * 8 - dy * 6),
            cy + (int)(dy * 8 + dx * 6), 4, LightRed);
        DrawCircle(cx + (int)(dx * 8 + dy * 6),
            cy + (int)(dy * 8 - dx * 6), 4, LightRed);

        // Testa e occhi
        DrawCircle(cx, cy, 6, DarkGray);
        DrawCircle(cx, cy, 4, LightRed);
        DrawCircle(cx + (int)(dx * 3 - dy * 2),
            cy + (int)(dy * 3 + dx * 2), 1, Black);
        DrawCircle(cx + (int)(dx * 3 + dy * 2),
            cy + (int)(dy * 3 - dx * 2), 1, Black);

        // Barra della vita
        int barraX = cx - 15;
        int barraY = cy - 19;

        if (barraX < 0) barraX = 0;
        if (barraX > IMM2D_WIDTH - 30) barraX = IMM2D_WIDTH - 30;
        if (barraY < 0) barraY = cy + 14;

        int larghezzaVita = 30 * nemici[i].vita / 100;
        Color coloreVita = LightRed;

        if (nemici[i].vita > 60) coloreVita = LightGreen;
        else if (nemici[i].vita > 30) coloreVita = Yellow;

        DrawRectangle(barraX, barraY, 30, 5, Black);
        if (larghezzaVita > 0) {
            DrawRectangle(barraX, barraY, larghezzaVita, 5, coloreVita);
        }
    }
}

// ==================== GRAFICA PROIETTILI ====================

void DisegnaProiettili(const std::vector<Proiettile>& proiettili) {
    for (int i = 0; i < (int)proiettili.size(); i++) {
        const Proiettile& p = proiettili[i];
        float vx = p.vx;
        float vy = p.vy;
        float distanza = std::sqrt(vx * vx + vy * vy);

        Color colore = Yellow;
        if (p.bonusDanno > 0) colore = MakeColor(255, 155, 55);

        if (distanza > 0) {
            vx /= distanza;
            vy /= distanza;

            // Scia del proiettile
            int lunghezzaScia = 14;
            if (p.bonusDanno > 0) lunghezzaScia = 22;

            for (int k = lunghezzaScia; k > 0; k -= 2) {
                int sciaX = (int)(p.x - vx * (float)k);
                int sciaY = (int)(p.y - vy * (float)k);
                int raggio = 1;
                if (k < 8) raggio = p.raggio / 2;

                DrawCircle(sciaX, sciaY, raggio, colore);
            }
        }

        // Corpo e centro luminoso
        DrawCircle((int)p.x, (int)p.y, p.raggio, colore);
        DrawCircle((int)p.x, (int)p.y, p.raggio / 2, White);
    }
}

// ==================== GRAFICA OGGETTI ====================

void DisegnaMedikit(int x, int y, int lato) {
    DrawRectangle(x, y, lato, lato, White);
    DrawRectangle(x + 6, y + 3, 6, 12, LightRed);
    DrawRectangle(x + 3, y + 6, 12, 6, LightRed);
}

void DisegnaPowerUp(int x, int y, int lato, int tipo) {

    int cx = x + lato / 2;
    int cy = y + lato / 2;

    DrawCircle(cx, cy, 13, Black);

    if (tipo == 1) {

        // Rapid Fire - fulmine
        DrawCircle(cx, cy, 11, Yellow);

        DrawLine(cx + 2, cy - 8,
            cx - 4, cy, 3, Black);

        DrawLine(cx - 4, cy,
            cx + 3, cy, 3, Black);

        DrawLine(cx + 3, cy,
            cx - 2, cy + 8, 3, Black);
    }
    else {

        // Power Shot - proiettile
        DrawCircle(cx, cy, 11, LightRed);

        DrawLine(cx - 7, cy + 7,
            cx + 4, cy - 4, 4, Yellow);

        DrawCircle(cx + 4, cy - 4, 5, White);
    }
}

// ==================== DANNI FLUTTUANTI ====================

// Ogni cifra viene disegnata con una matrice di 3 colonne e 5 righe.
void DisegnaCifra(int cifra, int x, int y) {
    constexpr const char* numeri[10] = {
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
                DrawRectangle(x + c * 2, y + r * 2, 2, 2, White);
            }
        }
    }
}

void DisegnaDanni(const std::vector<DannoVisivo>& danniVisivi) {
    for (int i = 0; i < (int)danniVisivi.size(); i++) {
        int numero = danniVisivi[i].valore;
        int px = (int)danniVisivi[i].x - 7;
        int py = (int)danniVisivi[i].y;

        // I danni attuali sono sempre composti da due cifre.
        DisegnaCifra(numero / 10, px, py);
        DisegnaCifra(numero % 10, px + 8, py);
    }
}

// ==================== HUD ====================

void DisegnaHUD(int hpPlayer, int ricaricaDash, int attesaDash,
    int ondata, int numeroNemici, int eliminazioni,
    bool playerVivo, int attesaOndata, int pausaOndata,
    int powerUpAttivo, int durataPowerUp) {
    constexpr Color sfondoHUD = MakeColor(22, 26, 24);

    // Vita
    DrawRectangle(15, 20, 230, 85, sfondoHUD);
    std::string testoVita = "HP: " + std::to_string(hpPlayer) + " / 100";
    DrawString(25, 23, testoVita.c_str(), "Arial", 12, White);

    DrawRectangle(25, 45, 210, 12, DarkGray);
    if (hpPlayer > 0) {
        DrawRectangle(25, 45, hpPlayer * 210 / 100, 12, LightGreen);
    }

    // Dash
    if (ricaricaDash == 0) {
        DrawString(25, 61, "DASH PRONTO", "Arial", 10, Yellow);
    }
    else {
        DrawString(25, 61, "RICARICA DASH", "Arial", 10, White);
    }

    DrawRectangle(25, 83, 210, 7, DarkGray);
    int caricaDash = 210 * (attesaDash - ricaricaDash) / attesaDash;
    if (caricaDash > 0) {
        DrawRectangle(25, 83, caricaDash, 7, Yellow);
    }

    // Ondata e nemici rimasti
    std::string testoOndata = "ONDATA " + std::to_string(ondata);
    DrawString(IMM2D_WIDTH / 2, 20, testoOndata.c_str(), "Arial", 22, White, true);

    std::string testoNemici = "Nemici rimasti: " + std::to_string(numeroNemici);
    DrawString(IMM2D_WIDTH / 2, 55, testoNemici.c_str(), "Arial", 12, LightGray, true);

    // Punteggio
    DrawRectangle(IMM2D_WIDTH - 225, 20, 210, 65, sfondoHUD);
    std::string testoPunti = "SCORE: " + std::to_string(eliminazioni * 100);
    DrawString(IMM2D_WIDTH - 120, 25, testoPunti.c_str(), "Arial", 16, Yellow, true);

    std::string testoEliminazioni = "Eliminazioni: " + std::to_string(eliminazioni);
    DrawString(IMM2D_WIDTH - 120, 55, testoEliminazioni.c_str(), "Arial", 11, White, true);

    // Pausa tra le ondate
    if (playerVivo && numeroNemici == 0) {
        int secondi = (pausaOndata - attesaOndata + 59) / 60;
        std::string countdown = "Prossima ondata tra " + std::to_string(secondi);

        DrawString(IMM2D_WIDTH / 2, IMM2D_HEIGHT / 2 - 60,
            countdown.c_str(), "Arial", 24, White, true);
    }

    // Durata del power-up attivo
    if (playerVivo && powerUpAttivo != 0) {
        std::string nomePowerUp;
        if (powerUpAttivo == 1) nomePowerUp = "RAPID FIRE";
        else nomePowerUp = "POWER SHOT";

        int secondi = (durataPowerUp + 59) / 60;
        std::string testo = nomePowerUp + " - " + std::to_string(secondi) + "s";

        DrawString(IMM2D_WIDTH / 2, IMM2D_HEIGHT - 40,
            testo.c_str(), "Arial", 18, Yellow, true);
    }
}


// ==================== MENU PRINCIPALE ====================

bool PulsanteMenu(int x, int y, int larghezza,
    int altezza, const char* testo) {

    bool mouseSopra =
        MouseX() >= x &&
        MouseX() <= x + larghezza &&
        MouseY() >= y &&
        MouseY() <= y + altezza;

    Color colore = MakeColor(40, 45, 43);

    if (mouseSopra) {
        colore = MakeColor(150, 40, 40);
    }

    DrawRectangle(x, y, larghezza, altezza,
        colore, LightGray);

    DrawString(x + larghezza / 2, y + 13,
        testo, "Arial", 20, White, true);

    return mouseSopra;
}
//============ MELODIA MENù ======
void MusicaMenu() {

    PlayMusic(45, 300);
    PlayMusic(52, 150);
    PlayMusic(48, 300);
    PlayMusic(51, 150);

    PlayMusic(43, 300);
    PlayMusic(50, 150);
    PlayMusic(46, 300);
    PlayMusic(40, 450);

    PlayMusic(0, 200);
}
//======= MELODIA PARTITA =========
void MusicaPartita() {

    int note[40] = {
        40, 0, 47, 43, 0, 46, 0, 0,
        38, 0, 45, 41, 0, 43, 0, 0,
        36, 0, 43, 48, 0, 46, 43, 0,
        35, 0, 42, 45, 0, 47, 0, 0,
        40, 43, 47, 0, 43, 40, 0, 0
    };

    for (int i = 0; i < 40; i++) {
        PlayMusic(note[i], 400);
    }
}
//==================================
bool MenuPrincipale() {

    bool mostraControlli = false;
    bool clickPrima = LeftMousePressed();

    unsigned long long prossimaMusica = 0;

    while (true) {

        // Ripetizione musica del menu
        if (GetTickCount64() >= prossimaMusica) {
            MusicaMenu();
            prossimaMusica = GetTickCount64() + 2400;
        }

        DisegnaArena();

        // Pannello centrale
        DrawRectangle(260, 100, 500, 550,
            MakeColor(20, 24, 22),
            DarkGray);

        // Titolo
        DrawString(IMM2D_WIDTH / 2, 145,
            "BLOOD", "Arial", 60,
            MakeColor(210, 45, 45), true);

        DrawString(IMM2D_WIDTH / 2, 240,
            "WAVE", "Arial", 60,
            White, true);

        bool click = LeftMousePressed();
        bool nuovoClick = click && !clickPrima;

        if (!mostraControlli) {

            bool play = PulsanteMenu(
                350, 360, 320, 55, "PLAY");

            bool controlli = PulsanteMenu(
                350, 435, 320, 55, "CONTROLLI");

            bool esci = PulsanteMenu(
                350, 510, 320, 55, "ESCI");

            if (nuovoClick && play) {

                ResetMusic();

                // Aspetta il rilascio del mouse.
                while (LeftMousePressed()) {
                    Wait(16);
                }

                return true;
            }

            if (nuovoClick && controlli) {
                mostraControlli = true;
            }

            if (nuovoClick && esci) {
                return false;
            }
        }
        else {

            DrawString(510, 355, "WASD - Movimento",
                "Arial", 18, White, true);

            DrawString(510, 395, "Mouse - Mira e sparo",
                "Arial", 18, White, true);

            DrawString(510, 435, "SPAZIO - Dash",
                "Arial", 18, White, true);

            bool indietro = PulsanteMenu(
                350, 510, 320, 55, "INDIETRO");

            if (nuovoClick && indietro) {
                mostraControlli = false;
            }
        }

        clickPrima = click;

        Present();
        Wait(16);
    }
}

// ==================== GAME OVER ====================

bool SchermataGameOver(int eliminazioni, int ondata) {

    ResetMusic();

    bool clickPrima = LeftMousePressed();

    while (true) {

        DisegnaArena();

        DrawRectangle(260, 100, 500, 550,
            MakeColor(20, 24, 22), DarkGray);

        DrawString(510, 145, "GAME OVER",
            "Arial", 42, LightRed, true);

        std::string punteggio =
            "Punteggio: " + std::to_string(eliminazioni * 100);

        std::string testoOndata =
            "Ondata raggiunta: " + std::to_string(ondata);

        std::string testoEliminazioni =
            "Eliminazioni: " + std::to_string(eliminazioni);

        DrawString(510, 260, punteggio.c_str(),
            "Arial", 26, Yellow, true);

        DrawString(510, 320, testoOndata.c_str(),
            "Arial", 20, White, true);

        DrawString(510, 365, testoEliminazioni.c_str(),
            "Arial", 20, White, true);

        bool rigioca = PulsanteMenu(
            350, 440, 320, 55, "RIGIOCA");

        bool menu = PulsanteMenu(
            350, 520, 320, 55, "MENU PRINCIPALE");

        bool click = LeftMousePressed();
        bool nuovoClick = click && !clickPrima;

        if (nuovoClick && (rigioca || menu)) {

            while (LeftMousePressed()) {
                Wait(16);
            }

            return rigioca;
        }

        clickPrima = click;

        Present();
        Wait(16);
    }
}

// ==================== PROGRAMMA PRINCIPALE ====================

bool GiocaPartita() {
    // Giocatore
    bool PlayerVivo = true;
    int x = 510, y = 375;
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

    // Proiettili
    std::vector<Proiettile> proiettili;
    int ricarica = 0;
    const int attesa = 45;
    const int attesaRapidFire = 8;
    const float velocitaProiettili = 20.0f;

    // Nemici
    const double velNemico = 1.5;
    std::vector<Nemico> nemici = {
        { 50, 50, 100 },
        { 900, 50, 100 },
        { 50, 650, 100 }
    };

    // Ondate e punteggio
    int ondata = 1;
    int attesaOndata = 0;
    const int pausaOndata = 300;
    int eliminazioni = 0;

    // Medikit
    bool medikitPresente = false;
    int medikitX = 0;
    int medikitY = 0;
    const int latoMedikit = 18;
    const int curaMedikit = 25;

    // Power-up (0 = nessuno, 1 = Rapid Fire, 2 = Power Shot)
    bool powerUpPresente = false;
    int powerUpX = 0;
    int powerUpY = 0;
    const int latoPowerUp = 22;
    int tipoPowerUp = 0;
    int powerUpAttivo = 0;
    int durataPowerUp = 0;
    int durataPowerUpTerreno = 0;
    const int permanenzaPowerUp = 480;
    int timerPowerUp = AttesaPowerUp();

    // Danni fluttuanti
    std::vector<DannoVisivo> danniVisivi;

    // ==================== CICLO DI GIOCO ====================

    unsigned long long prossimaMusicaPartita = 0;

    while (true) {

        // Musica del combattimento
        if (PlayerVivo && GetTickCount64() >= prossimaMusicaPartita) {
            MusicaPartita();
            prossimaMusicaPartita = GetTickCount64() + 16500;
        }

        //Lettura dei tasti e dash

        int mx = 0;
        int my = 0;

        if (GetAsyncKeyState('W') & 0x8000) my--;
        if (GetAsyncKeyState('S') & 0x8000) my++;
        if (GetAsyncKeyState('A') & 0x8000) mx--;
        if (GetAsyncKeyState('D') & 0x8000) mx++;

        if (ricaricaDash > 0) ricaricaDash--;

        bool spazioPremuto = (GetAsyncKeyState(VK_SPACE) & 0x8000) != 0;

        if (PlayerVivo && spazioPremuto && !spazioPrima && ricaricaDash == 0) {
            dashX = mx;
            dashY = my;

            // Da fermo il dash segue la direzione del mouse.
            if (mx == 0 && my == 0) {
                dashX = MouseX() - (x + lato / 2);
                dashY = MouseY() - (y + lato / 2);
            }

            double distanza = std::sqrt(dashX * dashX + dashY * dashY);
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
                x += (int)std::round(dashX * velocitaDash);
                y += (int)std::round(dashY * velocitaDash);
                durataDash--;
            }
            else {
                x += mx * velocita;
                y += my * velocita;
            }
        }

        // Limiti dell'arena
        if (x < 0) x = 0;
        if (x > IMM2D_WIDTH - lato) x = IMM2D_WIDTH - lato;
        if (y < 0) y = 0;
        if (y > IMM2D_HEIGHT - lato) y = IMM2D_HEIGHT - lato;

        // Movimento dei nemici

        for (int i = 0; i < (int)nemici.size(); i++) {
            double ex = x - nemici[i].x;
            double ey = y - nemici[i].y;
            double distanza = std::sqrt(ex * ex + ey * ey);

            if (distanza > 1) {
                nemici[i].x += ex / distanza * velNemico;
                nemici[i].y += ey / distanza * velNemico;
            }
        }

        // Aggiornamento dei danni fluttuanti

        for (int i = (int)danniVisivi.size() - 1; i >= 0; i--) {
            danniVisivi[i].y -= 0.6f;
            danniVisivi[i].durata--;

            if (danniVisivi[i].durata <= 0) {
                danniVisivi.erase(danniVisivi.begin() + i);
            }
        }

        // Ricarica e creazione dei proiettili

        if (ricarica > 0) ricarica--;

        if (PlayerVivo && LeftMousePressed() && ricarica == 0) {
            Proiettile p;
            p.x = (float)(x + lato / 2);
            p.y = (float)(y + lato / 2);

            // Il proiettile mantiene il bonus anche dopo la fine del power-up.
            if (powerUpAttivo == 2) {
                p.raggio = 8;
                p.bonusDanno = 20;
            }

            float dx = (float)MouseX() - p.x;
            float dy = (float)MouseY() - p.y;
            float distanza = std::sqrt(dx * dx + dy * dy);

            if (distanza > 0) {
                p.vx = dx / distanza * velocitaProiettili;
                p.vy = dy / distanza * velocitaProiettili;

                proiettili.push_back(p);

                if (powerUpAttivo == 1) ricarica = attesaRapidFire;
                else ricarica = attesa;
            }
        }

        // Movimento dei proiettili e collisioni con i nemici

        // Si parte dall'ultimo elemento per poter usare erase senza saltare colpi.
        for (int i = (int)proiettili.size() - 1; i >= 0; i--) {
            proiettili[i].x += proiettili[i].vx;
            proiettili[i].y += proiettili[i].vy;

            // Proiettile fuori dall'arena
            if (proiettili[i].x < 0 || proiettili[i].x > IMM2D_WIDTH ||
                proiettili[i].y < 0 || proiettili[i].y > IMM2D_HEIGHT) {
                proiettili.erase(proiettili.begin() + i);
                continue;
            }

            for (int j = 0; j < (int)nemici.size(); j++) {
                if (ColpisceNemico(proiettili[i], nemici[j], lato)) {
                    int dannoProiettile = 15 + std::rand() % 21
                        + proiettili[i].bonusDanno;

                    nemici[j].vita -= dannoProiettile;

                    // Numero del danno
                    DannoVisivo danno;
                    danno.x = (float)(nemici[j].x + lato / 2);
                    danno.y = (float)(nemici[j].y - 15);
                    if (danno.y < 35.0f) danno.y = 35.0f;

                    danno.valore = dannoProiettile;
                    danno.durata = 45;
                    danniVisivi.push_back(danno);

                    proiettili.erase(proiettili.begin() + i);

                    // Morte del nemico e possibile medikit
                    if (nemici[j].vita <= 0) {
                        if (!medikitPresente && std::rand() % 4 == 0) {
                            medikitX = (int)nemici[j].x;
                            medikitY = (int)nemici[j].y;
                            medikitPresente = true;
                        }

                        eliminazioni++;
                        nemici.erase(nemici.begin() + j);
                    }

                    // Il proiettile non esiste piu: interrompe il ciclo dei nemici.
                    break;
                }
            }
        }

        // Collisioni tra nemici e giocatore

        for (int i = 0; i < (int)nemici.size(); i++) {
            if (nemici[i].ricaricaDanno > 0) {
                nemici[i].ricaricaDanno--;
            }

            if (PlayerVivo && nemici[i].ricaricaDanno == 0 &&
                Collisione(x, y, lato, nemici[i].x, nemici[i].y, lato)) {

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
            Collisione(x, y, lato, medikitX, medikitY, latoMedikit)) {

            if (hpPlayer >= 100 - curaMedikit) hpPlayer = 100;
            else hpPlayer += curaMedikit;

            medikitPresente = false;
        }

        // Generazione, raccolta e durata dei power-up

        if (PlayerVivo) {

            // Durata dell'effetto attivo
            if (durataPowerUp > 0) {
                durataPowerUp--;

                if (durataPowerUp == 0) powerUpAttivo = 0;
            }

            if (powerUpPresente) {
                durataPowerUpTerreno--;

                // Despawn dopo circa 8 secondi
                if (durataPowerUpTerreno <= 0) {
                    powerUpPresente = false;
                    timerPowerUp = AttesaPowerUp();
                }
                // Raccolta: un nuovo bonus sostituisce quello precedente.
                else if (Collisione(x, y, lato, powerUpX, powerUpY, latoPowerUp)) {
                    powerUpAttivo = tipoPowerUp;
                    powerUpPresente = false;

                    if (powerUpAttivo == 1) {
                        durataPowerUp = 480;
                        ricarica = 0;
                    }
                    else {
                        durataPowerUp = 600;
                    }

                    timerPowerUp = AttesaPowerUp();
                }
            }
            else {
                // Spawn garantito quando termina il timer.
                timerPowerUp--;

                if (timerPowerUp <= 0) {
                    powerUpX = 50 + std::rand() % (IMM2D_WIDTH - 100);
                    powerUpY = 50 + std::rand() % (IMM2D_HEIGHT - 100);
                    tipoPowerUp = 1 + std::rand() % 2;
                    durataPowerUpTerreno = permanenzaPowerUp;
                    powerUpPresente = true;
                }
            }
        }

        // Gestione delle ondate

        if (PlayerVivo && nemici.empty()) {
            attesaOndata++;

            if (attesaOndata >= pausaOndata) {
                ondata++;
                attesaOndata = 0;

                int numeroNemici = 3 + (ondata - 1) * 2;

                for (int i = 0; i < numeroNemici; i++) {
                    nemici.push_back(GeneraNemico(lato));
                }
            }
        }

        // Disegno della scena e interfaccia

        DisegnaArena();

        if (medikitPresente) {
            DisegnaMedikit(medikitX, medikitY, latoMedikit);
        }

        if (powerUpPresente) {
            DisegnaPowerUp(powerUpX, powerUpY, latoPowerUp, tipoPowerUp);
        }

        if (PlayerVivo) DisegnaGiocatore(x, y, lato);

        DisegnaProiettili(proiettili);
        DisegnaNemici(nemici, x, y, lato);
        DisegnaDanni(danniVisivi);

        DisegnaHUD(hpPlayer, ricaricaDash, attesaDash,
            ondata, (int)nemici.size(), eliminazioni,
            PlayerVivo, attesaOndata, pausaOndata,
            powerUpAttivo, durataPowerUp);

        Present();

        // Fine partita
        if (!PlayerVivo) {
            return SchermataGameOver(eliminazioni, ondata);
        }

        Wait(16);
    }
}

// ==================== PROGRAMMA PRINCIPALE ====================

void run() {

    MusicaMenu();
    UseDoubleBuffering(true);
    std::srand((unsigned int)std::time(nullptr));

    while (MenuPrincipale()) {

        while (GiocaPartita()) {
            // Inizia una nuova partita
        }
    }

    CloseWindow();
}