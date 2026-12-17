#define IMM2D_IMPLEMENTATION
#define IMM2D_WIDTH 1000
#define IMM2D_HEIGHT 1000
#define IMM2D_SCALE 1
#include "immediate2d.h"
#include <Windows.h>
#include <cmath>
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
void titoloruotante(int origX, int origY, int dimensione, Color colore, float angolo) {
    int spostamento = 40; // Di quanti pixel va a destra e a sinistra

    // Si muove solo in orizzontale (X) usando sin(angolo)
    int x = origX + (spostamento * sin(angolo));

    DrawString(x, origY, "ASTEROIDS", "Arial", dimensione, colore, true);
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

        if (menu == true) {
            int mx = MouseX();
            int my = MouseY();
            // Titolo
            titoloruotante(300, 160, 65, White, angolo);

            // Titolo
           
            DrawString(355, 245, "SELEZIONA LIVELLO", "Arial", 24, Cyan, true);

            // Pulsante 1 (Livello 1)
            DrawRectangle(325, 380, 350, 80, Green);
            DrawRectangle(330, 385, 340, 70, Black);
            DrawString(500, 405, "LIVELLO 1", "Arial", 28, Green, true);

            // Pulsante 2 (Livello 2)
            DrawRectangle(325, 500, 350, 80, Yellow);
            DrawRectangle(330, 505, 340, 70, Black);
            DrawString(500, 525, "LIVELLO 2", "Arial", 28, Yellow, true);

            // Pulsante 3 (Livello 3)
            DrawRectangle(325, 620, 350, 80, Red);
            DrawRectangle(330, 625, 340, 70, Black);
            DrawString(500, 645, "LIVELLO 3", "Arial", 28, Red, true);

            // Controllo click del mouse
            if (LeftMousePressed() == true) {
                if (mx > 325 && mx < 675 && my > 380 && my < 460) {
                    livello = 1;
                    menu = false;
                }
                if (mx > 325 && mx < 675 && my > 500 && my < 580) {
                    livello = 2;
                    menu = false;
                }
                if (mx > 325 && mx < 675 && my > 620 && my < 700) {
                    livello = 3;
                    menu = false;
                }
            }
        }
        else {
            // Schermata dopo aver scelto il livello
            if (livello == 1) {
                DrawString(330, 480, "HAI SCELTO LIVELLO 1", "Arial", 30, Green, true);
            }
            if (livello == 2) {
                DrawString(330, 480, "HAI SCELTO LIVELLO 2", "Arial", 30, Yellow, true);
            }
            if (livello == 3) {
                DrawString(330, 480, "HAI SCELTO LIVELLO 3", "Arial", 30, Red, true);
            }

            DrawString(340, 540, "Premi ESC per tornare al menu", "Arial", 20, White, true);

            if (GetKeyState(VK_ESCAPE) & 0x8000) {
                menu = true;
            }
        }

        Wait(33);
    }
}
