using namespace std;

#define IMM2D_IMPLEMENTATION

#define IMM2D_WIDTH 200
#define IMM2D_HEIGHT 200

const int altezzaSchermo = IMM2D_HEIGHT;
const int larghezzaSchermo = IMM2D_WIDTH;

#include "immediate2d.h"
#include "keycredmgr.h"

//--------------------------------------------------------------------------------------------------------------------------------------------
// prototipo funzioni
//--------------------------------------------------------------------------------------------------------------------------------------------

void movment(float& velocitaSalto);
void shoot(int xProiettileIniziale);
void drawLife();
void animazioneMorte(int vita);

//--------------------------------------------------------------------------------------------------------------------------------------------
//variabili globali(cosi da non doverle passare come parametri alle funzioni) 
//--------------------------------------------------------------------------------------------------------------------------------------------
int x = 80;
int y = 200;
int altezzaRettangolo = 20;
int larghezzaRettangolo = 20;
int forzaSalto = -8;
int DistanzaProiettile = 50;
int xProiettile = x + larghezzaRettangolo / 2;
int yProiettile = y - altezzaRettangolo / 2;
int raggioProiettile = 5;
int xVita = 180;
int yVita = 20;
int raggioVita = 8;
int nVite = 2;
bool isTerra = true;
float gravita = 0.5f;
bool isfire = false;

//--------------------------------------------------------------------------------------------------------------------------------------------
// run
//--------------------------------------------------------------------------------------------------------------------------------------------

void run() {
	
	int xProiettileIniziale = 0;
	float velocitaSalto = 0;
	int vita = 100;

	while (true)
	{
		Clear();

		movment(velocitaSalto);
		shoot(xProiettileIniziale);
		drawLife();
		animazioneMorte(vita);

		DrawRectangle(x, y, larghezzaRettangolo, altezzaRettangolo, Blue);

		Wait(16);

	}
}

//--------------------------------------------------------------------------------------------------------------------------------------------
// dichiarazione funzioni
//--------------------------------------------------------------------------------------------------------------------------------------------

void movment(float& velocitaSalto)
{
	if (KeyDown('D') && x + larghezzaRettangolo < larghezzaSchermo)
	{
		x+=2;
	}
	if (KeyDown('A') && x > 0)
	{
		x-=2;
	}

	if (KeyDown(' ') && isTerra == true)
	{
		velocitaSalto = forzaSalto;
		isTerra = false;
	}

	velocitaSalto += gravita;

	y += velocitaSalto;

	if (y >= altezzaSchermo - altezzaRettangolo)
	{
		y = altezzaSchermo - altezzaRettangolo;
		velocitaSalto = 0;
		isTerra = true;
	}
}

void shoot(int xProiettileIniziale)
{
	if (KeyDown('K') && isfire == false)
	{
		xProiettileIniziale = x + larghezzaRettangolo / 2;
		xProiettile = x + larghezzaRettangolo / 2;
		yProiettile = y + altezzaRettangolo / 2;
		isfire = true;
	}

	if (xProiettile != (xProiettileIniziale + DistanzaProiettile) && isfire == true)
	{
		DrawCircle(xProiettile, yProiettile, raggioProiettile, Red, LightRed);
		xProiettile += 3;
		if (xProiettile>= xProiettileIniziale + DistanzaProiettile)
		{
			isfire = false;
		}
	}
}

void drawLife()
{
	DrawCircle(xVita, yVita, raggioVita, White, LightRed); 
	DrawString(xVita - 4, yVita - 8, to_string(nVite).c_str(), "Arial", 10, Black);
}

void animazioneMorte(int vita)
{
	if (KeyDown('P'))
	{
		vita = 0;
	}
	if (vita <= 0)
	{
		nVite--;
		vita = 100;
		if (nVite == 1)
		{
			altezzaRettangolo -= 10;
			larghezzaRettangolo -= 10;
		}
		if (nVite == 0)
		{
			/////////
		}
	}
}

