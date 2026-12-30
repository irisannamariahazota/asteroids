#define IMM2D_IMPLEMENTATION
#define IMM2D_WIDTH 1000
#define IMM2D_HEIGHT 1000
#define IMM2D_SCALE 1
#include "immediate2d.h"
#include <Windows.h>
#include <cmath>

//funzione delle stelle che ruotano
void StellaRuotante(int origX, int origY, int raggio, Color colore, float angolo) {
    int ampiezzaGiro = 25;

    // 1. Punto di partenza diverso basato sulla posizione della stella
    float sfasamento = (origX + origY) * 0.05f;

    // 2. Direzione diversa: alcune girano in senso orario (+1), altre antiorario (-1)
    int direzione = (origX % 2 == 0) ? 1 : -1;

    float angoloFinale = (angolo * direzione) + sfasamento;
    int x = origX + (ampiezzaGiro * cos(angoloFinale));
    int y = origY + (ampiezzaGiro * sin(angoloFinale));
    DrawCircle(x, y, raggio, colore);
}


void titolo(int origX, int origY, int dimensione, Color colore, float angolo) {
    //movimento della scritta titolo



    // Ombra del titolo
    DrawString(origX + 5, origY + 5, "ASTEROIDS", "Arial", dimensione,MakeColor(120, 45, 0), true);

    // Effetto luminoso arancione
    DrawString(origX, origY + 2,"ASTEROIDS", "Arial", dimensione, MakeColor(255, 165, 0), true);

    // Titolo principale
    DrawString(origX, origY, "ASTEROIDS", "Arial", dimensione, colore, true);

}


void run() {
    bool menu = true;
    int livello = 0;
    // 1. La variabile parte da 0 FUORI dal while
    float angolo = 0.0f;


    while (true) {
        Clear();
        // 2. L'angolo aumenta DENTRO il while (così si aggiorna ad ogni frame!)
        angolo += 0.08f;

        // Stelle che girano sul posto
        StellaRuotante(100, 150, 4, MakeColor(255, 165, 0), angolo);
        StellaRuotante(850, 200, 2, Yellow, angolo);
        StellaRuotante(200, 750, 4, MakeColor(255, 165, 0), angolo);
        StellaRuotante(400, 300, 4, Yellow, angolo);
        StellaRuotante(250, 756, 2, Yellow, angolo);
        StellaRuotante(750, 145, 4, MakeColor(255, 165, 0), angolo);
        StellaRuotante(530, 150, 4, Yellow, angolo);
        StellaRuotante(482, 284, 2, MakeColor(255, 165, 0), angolo);
        StellaRuotante(242, 912, 4, Red, angolo);
        StellaRuotante(485, 598, 4, Yellow, angolo);
        StellaRuotante(921, 900, 2, MakeColor(255, 165, 0), angolo);
        StellaRuotante(284, 624, 4, Red, angolo);
        StellaRuotante(805, 798, 4, MakeColor(255, 165, 0), angolo);
        StellaRuotante(821, 600, 2, Yellow, angolo);
        StellaRuotante(674, 824, 4, Red, angolo);
        // ALTRE STELLE ANIMATE
        StellaRuotante(50, 250, 2, Yellow, angolo);
        StellaRuotante(180, 350, 4, Red, angolo);
        StellaRuotante(320, 80, 3, MakeColor(255, 165, 0), angolo);
        StellaRuotante(450, 180, 2, White, angolo);
        StellaRuotante(600, 90, 4, Yellow, angolo);
        StellaRuotante(720, 280, 3, Red, angolo);
        StellaRuotante(940, 350, 2, MakeColor(255, 165, 0), angolo);
        StellaRuotante(80, 480, 4, Yellow, angolo);
        StellaRuotante(170, 580, 2, Red, angolo);
        StellaRuotante(350, 650, 3, White, angolo);
        StellaRuotante(550, 750, 4, MakeColor(255, 165, 0), angolo);
        StellaRuotante(700, 500, 2, Yellow, angolo);
        StellaRuotante(920, 680, 4, Red, angolo);
        StellaRuotante(60, 850, 3, White, angolo);
        StellaRuotante(200, 930, 2, Yellow, angolo);
        StellaRuotante(380, 820, 4, Red, angolo);
        StellaRuotante(520, 950, 2, MakeColor(255, 165, 0), angolo);
        StellaRuotante(760, 920, 3, White, angolo);
        StellaRuotante(950, 850, 4, Yellow, angolo);
        DrawCircle(130, 230, 3, Yellow);
        DrawCircle(350, 220, 3, White);
        DrawCircle(570, 190, 3, MakeColor(255, 165, 0));
        DrawCircle(820, 260, 3, White);
        DrawCircle(950, 550, 3, Yellow);
        DrawCircle(150, 720, 3, MakeColor(255, 165, 0));
        DrawCircle(480, 700, 3, Yellow);
        DrawCircle(720, 620, 3, White);
        // Stelle più grandi
        DrawCircle(280, 100, 4, MakeColor(255, 165, 0));
        DrawCircle(740, 350, 4, Yellow);
        DrawCircle(550, 500, 4, White);
        DrawCircle(100, 900, 4, Red);


        if (menu == true) {
            int mx = MouseX();
            int my = MouseY();
            // Titolo
            titolo(500, 100, 85, White, angolo);

            // Titolo

            DrawString(500, 220,"SELEZIONA LIVELLO", "Arial", 24, Red, true);

            // Pulsante 1 (Livello 1)
            DrawRectangle(220, 375, 560, 90, MakeColor(100, 65, 0));
            DrawRectangle(225, 380, 550, 80, Yellow);
            DrawRectangle(232, 387, 536, 66, Black);
            DrawLine(250, 390, 750, 390, 2, Red);
            DrawString(500, 402, "LIVELLO 1", "Arial", 30, Yellow, true);

            // Pulsante 2 (Livello 2)
            DrawRectangle(220, 495, 560, 90, MakeColor(100, 0, 0));
            DrawRectangle(225, 500, 550, 80, Yellow);
            DrawRectangle(232, 507, 536, 66, Black);
            DrawLine(250, 510, 750, 510, 2, Red);
            DrawString(500, 522, "LIVELLO 1", "Arial", 30, Red, true);

            // Pulsante 3 (Livello 3)
            DrawRectangle(220, 615, 560, 90, MakeColor(100, 65, 0));
            DrawRectangle(225, 620, 550, 80, Yellow);
            DrawRectangle(232, 627, 536, 66, Black);
            DrawLine(250, 630, 750, 630, 2, Red);
            DrawString(500, 642, "LIVELLO 3", "Arial", 30, Yellow, true);

            // se clicco col tasto sinistro, tra 220 e 780 in orizzontale
            if (LeftMousePressed() && MouseX() > 220 && MouseX() < 780) {

                // l'altezza del mouse dice quale pulsante ho cliccato
                if (MouseY() > 375 && MouseY() < 465) { livello = 1; menu = false; }
                if (MouseY() > 495 && MouseY() < 585) { livello = 2; menu = false; }
                if (MouseY() > 615 && MouseY() < 705) { livello = 3; menu = false; }
            }
        }

        Wait(33);
    }
}
