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
void shoot(int& xProiettileIniziale, bool& isfire, bool& direzioneProiettile);
void drawLife();
void viteMario();
void boss();






//--------------------------------------------------------------------------------------------------------------------------------------------
//variabili globali(cosi da non doverle passare come parametri alle funzioni) 
//--------------------------------------------------------------------------------------------------------------------------------------------
Color c = Green;
Color c2 = Red;
int x = 80;
int y = 200;
int altezzaRettangolo = 15;
int larghezzaRettangolo = 15;
int forzaSalto = -9;
int DistanzaProiettile = 70;
int xProiettile = x + larghezzaRettangolo / 2;
int yProiettile = y - altezzaRettangolo / 2;
int raggioProiettile = 3;
int xVita = 180;
int yVita = 20;
int raggioVita = 8;
int nVite = 1;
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
	bool direzioneProiettile;
	


	while (true)
	{
		DrawRectangle(x, y, larghezzaRettangolo, altezzaRettangolo, Blue);

		movment(velocitaSalto, isTerra, sinstra1Destra0);
		shoot(xProiettileIniziale, isfire, direzioneProiettile);
		drawLife();
		viteMario();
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
		sinstra1Destra0 = false;

		if (IsPlayerHitSomething(xBoss, yBoss - altezzaBoss, larghezzaBoss, altezzaBoss))
		{
			x -= 2;
		}
	}

	// Movimento verso sinistra
	if (KeyDown('A') && x > 0)
	{
		x -= 2;
		sinstra1Destra0 = true;

		if (IsPlayerHitSomething(xBoss, yBoss - altezzaBoss, larghezzaBoss, altezzaBoss))
		{
			x += 2;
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

void shoot(int& xProiettileIniziale, bool& isfire, bool& direzioneProiettile)
{
	if (KeyDown('K') && isfire == false)
	{
		direzioneProiettile = sinstra1Destra0;
		xProiettileIniziale = x + larghezzaRettangolo / 2;
		xProiettile = x + larghezzaRettangolo / 2;
		yProiettile = y + altezzaRettangolo / 2;
		isfire = true;
	}

	if (isfire == true)
	{
		DrawCircle(xProiettile, yProiettile, raggioProiettile, Red, LightRed);

		if (direzioneProiettile == false)
		{
			xProiettile += 4;
		}
		else
		{
			xProiettile -= 4;
		}
		if (xProiettile >= xProiettileIniziale + DistanzaProiettile || xProiettile <= xProiettileIniziale - DistanzaProiettile)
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

void viteMario()
{
	if (LastKey() == 'p')
	{
		nVite--;
	}
	if (nVite == 0)
	{
		////////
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