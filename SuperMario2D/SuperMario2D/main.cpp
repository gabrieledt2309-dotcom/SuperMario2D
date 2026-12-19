using namespace std;

#define IMM2D_IMPLEMENTATION

#define IMM2D_WIDTH 200
#define IMM2D_HEIGHT 200
//#define IMM2D_SCALE 1

const int altezzaSchermo = IMM2D_HEIGHT;
const int larghezzaSchermo = IMM2D_WIDTH;

#include "immediate2d.h"

//--------------------------------------------------------------------------------------------------------------------------------------------
// prototipo funzioni
//--------------------------------------------------------------------------------------------------------------------------------------------

bool IsPlayerHitSomething(int xOggetto, int yOggetto, int larghezzaOggetto, int altezzaOggetto);
void movment(float& velocitaSalto, bool& isTerra, bool& sinstra1Destra0);
void shoot(int& xProiettileIniziale, bool& isfire);
void drawLife();
void animazioneMorte(int vita);
void boss();






//--------------------------------------------------------------------------------------------------------------------------------------------
//variabili globali(cosi da non doverle passare come parametri alle funzioni) 
//--------------------------------------------------------------------------------------------------------------------------------------------
Color c = Green;
Color c2 = Red;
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
float gravita = 0.5f;
int xBoss = 150;
int yBoss = 200;
int altezzaBoss = 30;
int larghezzaBoss = 30;

bool isTerra = true;
float velocitaSalto = 0;
bool sinstra1Destra0 = false;




//--------------------------------------------------------------------------------------------------------------------------------------------
// run
//--------------------------------------------------------------------------------------------------------------------------------------------

void run() {
	
	bool isfire = false;
	int xProiettileIniziale = 0;
	int vita = 100;
	
	


	while (true)
	{
		DrawRectangle(x, y, larghezzaRettangolo, altezzaRettangolo, Blue);

		movment(velocitaSalto, isTerra, sinstra1Destra0);
		shoot(xProiettileIniziale, isfire);
		drawLife();
		animazioneMorte(vita);
		boss();

		Wait(16);

		Clear();



	}
}






//--------------------------------------------------------------------------------------------------------------------------------------------
// dichiarazione funzioni
//--------------------------------------------------------------------------------------------------------------------------------------------

void movment(float& velocitaSalto, bool& isTerra, bool& sinstra1Destra0)
{
	// Movimento verso destra
	if (KeyDown('D') && x + larghezzaRettangolo < larghezzaSchermo)
	{
		x += 2;

		if (IsPlayerHitSomething(xBoss, yBoss - altezzaBoss, larghezzaBoss, altezzaBoss))
		{
			x -= 2;
		}
		else
		{
			sinstra1Destra0 = false;
		}
	}

	// Movimento verso sinistra
	if (KeyDown('A') && x > 0)
	{
		x -= 2;

		if (IsPlayerHitSomething(xBoss, yBoss - altezzaBoss, larghezzaBoss, altezzaBoss))
		{
			x += 2;
		}
		else
		{
			sinstra1Destra0 = true;
		}
	}

	bool sopraBoss = y + altezzaRettangolo == yBoss - altezzaBoss && x + larghezzaRettangolo > xBoss && x < xBoss + larghezzaBoss;
	bool sopraTerreno = y >= altezzaSchermo - altezzaRettangolo;

	if (isTerra && !sopraBoss && !sopraTerreno)
	{
		isTerra = false;
	}

	if (KeyDown(' ') && isTerra == true)
	{
		velocitaSalto = forzaSalto;
		isTerra = false;
	}

	velocitaSalto += gravita;
	y += velocitaSalto;

	if (IsPlayerHitSomething(xBoss, yBoss - altezzaBoss, larghezzaBoss, altezzaBoss))
	{
		if (velocitaSalto > 0)
		{
			y = yBoss - altezzaBoss - altezzaRettangolo;
			isTerra = true;
		}
		else if (velocitaSalto < 0)
		{
			y = yBoss;
			isTerra = false;
		}

		velocitaSalto = 0;
	}

	if (y >= altezzaSchermo - altezzaRettangolo)
	{
		y = altezzaSchermo - altezzaRettangolo;
		velocitaSalto = 0;
		isTerra = true;
	}

	if (y < 0)
	{
		y = 0;
		velocitaSalto = 0;
	}
}

void shoot(int& xProiettileIniziale, bool& isfire)
{
	if (KeyDown('K') && isfire == false)
	{
		xProiettileIniziale = x + larghezzaRettangolo / 2;
		xProiettile = x + larghezzaRettangolo / 2;
		yProiettile = y + altezzaRettangolo / 2;
		isfire = true;
	}

	if (isfire == true)
	{
		DrawCircle(xProiettile, yProiettile, raggioProiettile, Red, LightRed);
		xProiettile += 3;
		if (xProiettile >= xProiettileIniziale + DistanzaProiettile)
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
void boss() {
	DrawRectangle(xBoss, yBoss-altezzaBoss, larghezzaBoss, altezzaBoss, Green);

}
bool IsPlayerHitSomething(int xOggetto, int yOggetto, int larghezzaOggetto, int altezzaOggetto)
{
	// Verifica sovrapposizione
	if (x + larghezzaRettangolo > xOggetto && x < xOggetto + larghezzaOggetto && y + altezzaRettangolo > yOggetto && y < yOggetto + altezzaOggetto)
	{
		return true;
	}

	return false;
}