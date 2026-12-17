#define IMM2D_IMPLEMENTATION
#define IMM2D_WIDTH 1000
#define IMM2D_HEIGHT 1000
#define IMM2D_SCALE 1
#include "immediate2d.h"
#include <Windows.h>

void run() {
    bool menu = true;
    int livello = 0;

    while (true) {
        Clear();

        // Qualche stella fissa per lo sfondo
        DrawCircle(100, 150, 2, White);
        DrawCircle(850, 200, 2, White);
        DrawCircle(200, 750, 2, White);
        DrawCircle(900, 800, 2, White);
        DrawCircle(500, 100, 2, White);
        DrawCircle(150, 450, 2, White);
        DrawCircle(780, 600, 2, White);
        DrawCircle(400, 880, 2, White);

        if (menu == true) {
            int mx = MouseX();
            int my = MouseY();

            // Titolo
            DrawString(300, 160, "ASTEROIDS", "Arial", 65, White, true);
            DrawString(355, 245, "SELEZIONA LIVELLO", "Arial", 24, Cyan, true);

            // Pulsante 1 (Livello 1)
            DrawRectangle(325, 380, 350, 80, Green);
            DrawRectangle(330, 385, 340, 70, Black);
            DrawString(415, 405, "LIVELLO 1", "Arial", 28, Green, true);

            // Pulsante 2 (Livello 2)
            DrawRectangle(325, 500, 350, 80, Yellow);
            DrawRectangle(330, 505, 340, 70, Black);
            DrawString(415, 525, "LIVELLO 2", "Arial", 28, Yellow, true);

            // Pulsante 3 (Livello 3)
            DrawRectangle(325, 620, 350, 80, Red);
            DrawRectangle(330, 625, 340, 70, Black);
            DrawString(415, 645, "LIVELLO 3", "Arial", 28, Red, true);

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
