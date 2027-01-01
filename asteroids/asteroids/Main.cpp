#define IMM2D_IMPLEMENTATION
#define IMM2D_WIDTH 1000
#define IMM2D_HEIGHT 1000
#define IMM2D_SCALE 1
#include "immediate2d.h"
#include <Windows.h>
#include <cmath>
#include <string>
#include <cstdlib> // Per rand(), srand() e RAND_MAX
#include <ctime>   // Per time(NULL)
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

	// Ombra del titolo
	DrawString(origX + 5, origY + 5, "ASTEROIDS", "Arial", dimensione, MakeColor(120, 45, 0), true);

	// Effetto luminoso arancione
	DrawString(origX, origY + 2, "ASTEROIDS", "Arial", dimensione, MakeColor(255, 165, 0), true);

	// Titolo principale
	DrawString(origX, origY, "ASTEROIDS", "Arial", dimensione, colore, true);
}


void TitoloScegliNavicella(int origX, int origY, int dimensione, Color colore, float angolo) {

	// Ombra del titolo
	DrawString(origX + 5, origY + 5, "SCEGLI LA TUA NAVICELLA", "Arial", dimensione, MakeColor(120, 45, 0), true);

	// Effetto luminoso arancione
	DrawString(origX, origY + 2, "SCEGLI LA TUA NAVICELLA", "Arial", dimensione, MakeColor(255, 165, 0), true);

	// Titolo principale
	DrawString(origX, origY, "SCEGLI LA TUA NAVICELLA", "Arial", dimensione, colore, true);
}


// ====================== Menu scelta navicelle=========================== //
Image imgNavi[8];
const char* nomi[8] = {
	"1navicella.png", "2navicella.png", "3navicella.png", "4navicella.png",
	"5navicella.png", "6navicella.png", "7navicella.png", "8navicella.png"
};
Image imgNaviPiccole[8];
const char* nomiNaviPiccole[8] = {
	"1navicella_piccola.png",
	"2navicella_piccola.png",
	"3navicella_piccola.png",
	"4navicella_piccola.png",
	"5navicella_piccola.png",
	"6navicella_piccola.png",
	"7navicella_piccola.png",
	"8navicella_piccola.png"
};

void caricaNavicelle() {
	for (int i = 0; i < 8; i++) {
		imgNavi[i] = LoadImage(nomi[i]);
		imgNaviPiccole[i] = LoadImage(nomiNaviPiccole[i]);
	}
}
// Disegna la navicella
void DisegnaNavicella30(int x, int y, Image i) {
	if (i != InvalidImage) {
		DrawImage(x, y, i);
	}
}

// Memorizza la navicella selezionata
int scelta = 0;


// Mostra tutte le navicelle nella schermata
void schermataNavicelle(bool click, float angolo) {
	// Titolo
	TitoloScegliNavicella(500, 100, 45, White, angolo);

	// Calcola la posizione orizzontale della navicella.
	// L'operatore % permette di disporre 4 navicelle per riga.
	for (int i = 0; i < 8; i++) {
		int x = 200 + (i % 4) * 200;

		// Calcola la posizione verticale della navicella.
		// Quando i arriva a 4, le navicelle vengono disegnate nella seconda riga.
		int y = 350 + (i / 4) * 200;

		// Controlla se la navicella disegnata è quella selezionata.
		if (i == scelta) {
			// Se è selezionata, disegna un riquadro con il bordo giallo.
			DrawRectangle(x - 85, y - 85, 170, 170, MakeColor(80, 45, 0), Yellow);
		}

		// Disegna l'immagine corrispondente alla navicella.
		// imgNavi[i] prende l'immagine nella posizione indicata da i.
		if (imgNavi[i] != InvalidImage) {
			DisegnaNavicella30(x - 75, y - 75, imgNavi[i]);
		}

		// Controlla se il pulsante sinistro del mouse è premuto.
		if (click) {
			// Controlla se le coordinate del mouse si trovano
			// all'interno del riquadro della navicella corrente.
			if (MouseX() > x - 85 && MouseX() < x + 85 &&
				MouseY() > y - 85 && MouseY() < y + 85) {

				// Memorizza nella variabile scelta il numero
				// della navicella sulla quale è stato cliccato.
				scelta = i;
			}
		}
	}
	// Stelle bianche solo negli spazi vuoti
// Stelle bianche distribuite sullo sfondo
	StellaRuotante(65, 110, 3, White, angolo);
	StellaRuotante(270, 160, 2, White, angolo);
	StellaRuotante(480, 190, 3, White, angolo);
	StellaRuotante(730, 130, 2, White, angolo);
	StellaRuotante(930, 100, 3, White, angolo);

	StellaRuotante(90, 280, 2, White, angolo);
	StellaRuotante(490, 280, 2, White, angolo);
	StellaRuotante(910, 300, 3, White, angolo);

	StellaRuotante(65, 490, 3, White, angolo);
	StellaRuotante(490, 470, 2, White, angolo);
	StellaRuotante(940, 510, 3, White, angolo);

	StellaRuotante(120, 690, 2, White, angolo);
	StellaRuotante(310, 730, 3, White, angolo);
	StellaRuotante(510, 700, 2, White, angolo);
	StellaRuotante(720, 740, 3, White, angolo);
	StellaRuotante(890, 690, 2, White, angolo);

	StellaRuotante(80, 900, 3, White, angolo);
	StellaRuotante(280, 940, 2, White, angolo);
	StellaRuotante(500, 920, 3, White, angolo);
	StellaRuotante(750, 900, 2, White, angolo);
	StellaRuotante(940, 940, 3, White, angolo);
	// Disegna il pulsante che permette di tornare al menu principale.
	DrawRectangle(350, 790, 300, 65,
		MakeColor(100, 55, 0), Yellow);

	// Scrive il testo all'interno del pulsante.
	DrawString(500, 807, "TORNA AL MENU",
		"Arial", 25, White, true);
}
//-----------------------------------MODALITA 1------------------------------------
//1)carico delle immagini degli asteoridi
Image imgAsteroidi[9];
//immagini navicelle nella modalita 1
const char* nomiAsteroidi[9] = {
	"1asteroide.png",
	"2asteroide.png",
	"3asteroide.png",
	"4asteroide.png",
	"5asteroide.png",
	"6asteroide.png",
	"7asteroide.png",
	"8asteroide.png",
	"9asteroide.png"
};
//funzione per caricare le immagini degli asteoridi
void caricaAsteroidi() {
	for (int i = 0;i < 9;i++) {
		imgAsteroidi[i] = LoadImage(nomiAsteroidi[i]);
	}
}
//numero massimo di asteroidi presenti contemporaneamente mentre si sta giocando
const int NUM_ASTEROIDI = 40;
//struttura che contiene tutte le infromazioni di un asteroide
float posizioneX[NUM_ASTEROIDI];
float posizioneY[NUM_ASTEROIDI];
float velocitaX[NUM_ASTEROIDI]; //velocita orizzontale e verticale
float velocitaY[NUM_ASTEROIDI]; //velocita orizzontale e verticale
int immagini[NUM_ASTEROIDI];//indice dell immagine da usare
int grandezze[NUM_ASTEROIDI];// 3 = grande , 2= medio , 1=piccolo per gli asteroidi in totale sono 9 immagini
bool attivi[NUM_ASTEROIDI]; // indica de lasteroide e ancora presente o se e stato eliminato
// Posizione della navicella
float xNavicella = 500;
float yNavicella = 810;
// Angolo verso cui è rivolta la navicella
float angoloNavicella = 0;
// Angoli delle 8 direzioni possibili
float direzioni[8] = {
	0.0f,
	0.785f,
	1.60f,
	2.355f,
	3.15f,
	3.925f,
	4.70f,
	5.495f
};
// Indice della direzione scelta
int direzioneScelta = 0;

// Controlla se la partita è già stata iniziata
bool partitaInizializzata = false;
//funzione che inizializza gli asteroidi/che crea gli asteroidi 
int numeroAsteroidi = 0;
void inizializzaAsteroidi() {
	numeroAsteroidi = 10;

	for (int i = 0; i < numeroAsteroidi; i++) {

		// Scelgo una posizione casuale
		posizioneX[i] = rand() % (IMM2D_WIDTH - 90 + 1);
		posizioneY[i] = rand() % 201;

		// Assegno una velocità casuale
		velocitaX[i] = -2 + rand() % 3;
		velocitaY[i] = 1 + rand() % 2;



		// Scelgo il tipo di asteroide
		if (i < 7) {
			// I primi 10 sono grandi
			immagini[i] = rand() % 3;
			grandezze[i] = 3;
		}
		else {
			// Gli altri  sono medi
			immagini[i] = 3 + rand() % 3;
			grandezze[i] = 2;
		}

		// Attivo l'asteroide
		attivi[i] = true;
	}
}

// Disegna la navicella selezionata al centro dello schermo
// Disegna la navicella selezionata al centro dello schermo
void DisegnaNave() {

	xNavicella = (IMM2D_WIDTH - 40) / 2;
	yNavicella = IMM2D_HEIGHT - 40 - 400;

	Image immagineNave = imgNaviPiccole[scelta];
	int larghezzaNave = ImageWidth(immagineNave);
	int altezzaNave = ImageHeight(immagineNave);
	float angoloRotazione = angoloNavicella + 1.57f;   //la punta del png guarda in alto

	DrawImage(0, 0, immagineNave);   //disegno la nave nell'angolo

	for (int colonna = 0; colonna < larghezzaNave; colonna++) {
		for (int riga = 0; riga < altezzaNave; riga++) {
			Color colorePixel = ReadPixel(colonna, riga);
			if (colorePixel != Black) {
				//quanto il pixel e' lontano dal centro della nave
				int distanzaX = colonna - larghezzaNave / 2;
				int distanzaY = riga - altezzaNave / 2;
				//giro il pixel con cos e sin
				int nuovaX = xNavicella + distanzaX * cos(angoloRotazione) - distanzaY * sin(angoloRotazione);
				int nuovaY = yNavicella + distanzaX * sin(angoloRotazione) + distanzaY * cos(angoloRotazione);
				DrawRectangle(nuovaX, nuovaY, 2, 2, colorePixel);
			}
		}
	}
	DrawRectangle(0, 0, larghezzaNave, altezzaNave, Black); //cancello la nave nell'angolo
}
void DisegnaNavicellaGiocatore() {
	
	 xNavicella = (IMM2D_WIDTH - 40) / 2;
	 yNavicella = IMM2D_HEIGHT - 40 - 400;

	DrawImage(xNavicella + 20, yNavicella + 20, angoloNavicella + 1.57f);
}
//funzione che calcola la direzione della navicella verso il mouse
void aggiornaDirezioneNavicella() {

	//legge la posizione attuale del mouse
	float mouseX = MouseX();
	float mouseY = MouseY();

	//calcola la differenza tra mouse e navicella
	float differenzaX = mouseX - xNavicella;
	float differenzaY = mouseY - yNavicella;

	//calcola la distanza tra mouse e navicella
	float distanza = sqrt(differenzaX * differenzaX + differenzaY * differenzaY);

	//evita la divisione per zero
	if (distanza == 0) {
		return;
	}

	//calcola le componenti della direzione verso il mouse
	float componenteX = differenzaX / distanza;
	float componenteY = differenzaY / distanza;

	//memorizza la differenza minore
	float differenzaMinima = 2.0f;

	//controlla tutte le 8 direzioni disponibili
	for (int i = 0; i < 8; i++) {

		//calcola le componenti della direzione corrente
		float direzioneX = cos(direzioni[i]);
		float direzioneY = sin(direzioni[i]);

		//calcola quanto la direzione corrente è diversa da quella del mouse
		float differenza = (componenteX - direzioneX) * (componenteX - direzioneX) +
			(componenteY - direzioneY) * (componenteY - direzioneY);

		//se questa direzione è la più vicina, la memorizza
		if (differenza < differenzaMinima) {
			differenzaMinima = differenza;
			direzioneScelta = i;
		}
	}

	//imposta l'angolo della navicella
	angoloNavicella = direzioni[direzioneScelta];
}
void run() {
	UseDoubleBuffering(true);
	srand(time(NULL)); // inizializza il generatore casuale usando il tempo attuale

	bool menu = true;
	int modalita = 0;
	// 1. La variabile parte da 0 FUORI dal while
	float angolo = 0.0f;
	//menu navicelle 
	caricaNavicelle();
	//Carica tutte le immagini degli asteroidi per la modalita 1 
	caricaAsteroidi();

	bool mousePrima = false;

	while (true) {


		Clear();
		// 2. L'angolo aumenta DENTRO il while (così si aggiorna ad ogni frame!)
		angolo += 0.08f;
		bool mouseOra = LeftMousePressed();
		bool click = mouseOra && !mousePrima;
		mousePrima = mouseOra;

		if (menu == true) {
			// Pulsante per scegliere la navicella
			DrawRectangle(350, 760, 300, 65,
				MakeColor(100, 55, 0), Yellow);

			DrawString(500, 777, "SCEGLI NAVICELLA",
				"Arial", 23, White, true);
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


			
			// Titolo
			titolo(500, 100, 85, White, angolo);

			// Titolo

			DrawString(500, 220, "SELEZIONA LIVELLO", "Arial", 24, Red, true);

			// Pulsante 1 (Livello 1)
			DrawRectangle(220, 375, 560, 90, MakeColor(100, 65, 0));
			DrawRectangle(225, 380, 550, 80, Yellow);
			DrawRectangle(232, 387, 536, 66, Black);
			DrawLine(250, 390, 750, 390, 2, Red);
			DrawString(500, 402, "MODALITA' 1", "Arial", 30, Yellow, true);

			// Pulsante 2 (Livello 2)
			DrawRectangle(220, 495, 560, 90, MakeColor(100, 0, 0));
			DrawRectangle(225, 500, 550, 80, Yellow);
			DrawRectangle(232, 507, 536, 66, Black);
			DrawLine(250, 510, 750, 510, 2, Red);
			DrawString(500, 522, "MODALITA' 2", "Arial", 30, Red, true);

			// Pulsante 3 (Livello 3)
			DrawRectangle(220, 615, 560, 90, MakeColor(100, 65, 0));
			DrawRectangle(225, 620, 550, 80, Yellow);
			DrawRectangle(232, 627, 536, 66, Black);
			DrawLine(250, 630, 750, 630, 2, Red);
			DrawString(500, 642, "MODALITA' 3", "Arial", 30, Yellow, true);



			// Controlla se è stato fatto un nuovo clic del mouse.
		}

		else if (modalita == 1) { //modalita 1
			//aggiunta della direzioen della navicella in base al mouse
			aggiornaDirezioneNavicella();

			DisegnaNave(); 
			// Inizializzo gli asteroidi solo la prima volta che entro nella partita
			if (partitaInizializzata == false) { //controlla se la partita non è ancora stata inizializzata.
				inizializzaAsteroidi(); //richiama la funzione che crea gli asteroidi e assegna loro posizione, velocità e immagine.
				partitaInizializzata = true; //registra che gli asteroidi sono stati inizializzati, così non vengono ricreati a ogni fotogramma
			}
			// Movimento e disegno degli asteroidi
			for (int i = 0; i < numeroAsteroidi; i++) {
				//il for apre le istruzione per tutti gli asteroidi presenti nella partita mentre
				//l indice gli identifica

				if (attivi[i] == true) {
					// Aggiorno la posizione
					posizioneX[i] += velocitaX[i];
					posizioneY[i] += velocitaY[i];
					// Disegno l'immagine dell'asteroide
					DrawImage((int)posizioneX[i],
						(int)posizioneY[i],
						imgAsteroidi[immagini[i]]);
				}
			}
		}

		// Schermata di scelta delle navicelle
		else if (modalita == 4) {
			schermataNavicelle(click, angolo);

			// Controlla se è stato premuto il pulsante per tornare al menu.
			if (click &&
				MouseX() >= 350 && MouseX() <= 650 &&
				MouseY() >= 790 && MouseY() <= 855) {

				menu = true;
				modalita = 0;
				click = false;
			}
		}
		// Controllo dei pulsanti del menu
		if (menu == true && click) {

			if (MouseX() > 220 && MouseX() < 780 &&
				MouseY() > 375 && MouseY() < 465) {
				modalita = 1;
				menu = false;
			}

			if (MouseX() > 220 && MouseX() < 780 &&
				MouseY() > 495 && MouseY() < 585) {
				modalita = 2;
				menu = false;
				DisegnaNavicellaGiocatore();
			}

			if (MouseX() > 220 && MouseX() < 780 &&
				MouseY() > 615 && MouseY() < 705) {
				modalita = 3;
				menu = false;
			}

			if (MouseX() > 350 && MouseX() < 650 &&
				MouseY() > 760 && MouseY() < 825) {
				modalita = 4;
				menu = false;
			}
		}
		Present();
		Wait(33);
	}
}