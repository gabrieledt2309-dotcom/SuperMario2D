using namespace std;

#define IMM2D_IMPLEMENTATION

#define IMM2D_WIDTH 1920
#define IMM2D_HEIGHT 1080
#define IMM2D_SCALE 1

const int altezzaSchermo = IMM2D_HEIGHT;
const int larghezzaSchermo = IMM2D_WIDTH;
const int MAXEL = 100;
const int altezzaPavimento = 135;
const int larghezzaPavimento = larghezzaSchermo;
int ALTEZZABLOCCHI = 60;
int LARGHEZZABLOCCHI = 60;

#include "immediate2d.h"

//--------------------------------------------------------------------------------------------------------------------------------------------
// prototipo funzioni
//--------------------------------------------------------------------------------------------------------------------------------------------

bool IsPlayerHitSomething(int xOggetto, int yOggetto, int larghezzaOggetto, int altezzaOggetto, int& bloccoColpito);
void movment(float& velocitaSalto, bool& isTerra, bool& sinstra1Destra0);
void shoot(int& xProiettileIniziale, bool& isfire, bool& direzioneProiettile);
void drawLife();
void viteMario();
void boss();
bool isBulletHitSomething();
void drawMap();






//--------------------------------------------------------------------------------------------------------------------------------------------
//variabili globali(cosi da non doverle passare come parametri alle funzioni) 
//--------------------------------------------------------------------------------------------------------------------------------------------
Color c = Green;
Color c2 = Red;
int x = 80;
int y = 200;
int altezzaRettangolo = 32;
int larghezzaRettangolo = 32;
int velocitaMario = 4;
int forzaSalto = -18;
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
int altezzaBoss = 60;
int larghezzaBoss = 60;
bool isTerra = true;
float velocitaSalto = 0;
float velocitaBoss = 0;
bool sinstra1Destra0 = false;
bool bossIsTerra = false;
int blocchiMappa = 12;

int xBlocchi[MAXEL] = { 100, 160, 220, 340, 340, 340, 400, 400, 400, 460, 460, 460 };
int yBlocchi[MAXEL] = { 765, 765, 765, 765, 825 ,885, 765, 825 ,885, 765, 825 ,885 };

//--------------------------------------------------------------------------------------------------------------------------------------------
// run
//--------------------------------------------------------------------------------------------------------------------------------------------

void run() {

	bool isfire = false;
	int xProiettileIniziale = 0;
	bool direzioneProiettile;



	while (true)
	{
		drawMap();
		DrawRectangle(x, y, larghezzaRettangolo, altezzaRettangolo, Blue);

		movment(velocitaSalto, isTerra, sinstra1Destra0);
		shoot(xProiettileIniziale, isfire, direzioneProiettile);
		//drawLife();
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
	int bloccoColpito = 0;
	// Movimento verso destra
	if (KeyDown('D') && x + larghezzaRettangolo < larghezzaSchermo)
	{
		x += velocitaMario;
		sinstra1Destra0 = false;

		if (IsPlayerHitSomething(xBoss, yBoss - altezzaBoss, larghezzaBoss, altezzaBoss, bloccoColpito))
		{
			x -= velocitaMario;
		}
	}

	// Movimento verso sinistra
	if (KeyDown('A') && x > 0)
	{
		x -= velocitaMario;
		sinstra1Destra0 = true;

		if (IsPlayerHitSomething(xBoss, yBoss - altezzaBoss, larghezzaBoss, altezzaBoss, bloccoColpito))
		{
			x += velocitaMario;
		}

	}

	bool sopraBoss = y + altezzaRettangolo >= yBoss - altezzaBoss && x + larghezzaRettangolo > xBoss && x < xBoss + larghezzaBoss;
	bool sopraTerreno = y + altezzaRettangolo >= altezzaSchermo - altezzaPavimento;
	bool sopraBlocco = false;

	for (int i = 0; i < blocchiMappa; i++)
	{
		if (y + altezzaRettangolo >= yBlocchi[i] && x + larghezzaRettangolo >= xBlocchi[i] &&x <= xBlocchi[i] + LARGHEZZABLOCCHI)
		{
			sopraBlocco = true;
		}
	}

	if (isTerra && !sopraBoss && !sopraTerreno && !sopraBlocco)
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

	if (IsPlayerHitSomething(xBoss, yBoss - altezzaBoss, larghezzaBoss, altezzaBoss, bloccoColpito))
	{
		if (bloccoColpito==-1)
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
		else
		{
			if (velocitaSalto > 0)
			{
				y = yBlocchi[bloccoColpito]-altezzaRettangolo;
				isTerra = true;
			}
			else if (velocitaSalto < 0)
			{
				y = yBlocchi[bloccoColpito]+ALTEZZABLOCCHI;
				isTerra = false;
			}

			velocitaSalto = 0;
		}
	}

	if (y + altezzaRettangolo >= altezzaSchermo - altezzaPavimento)
	{
		y = altezzaSchermo - altezzaPavimento - altezzaRettangolo;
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
	DrawRectangle(xBoss, yBoss - altezzaBoss, larghezzaBoss, altezzaBoss, Green);
	if (!bossIsTerra)
	{
		velocitaBoss += gravita;
		yBoss += velocitaBoss;
	}
	if (yBoss >= altezzaSchermo - altezzaPavimento)
	{
		yBoss = altezzaSchermo - altezzaPavimento;
		velocitaBoss = 0;
		bossIsTerra = true;
	}
}

bool IsPlayerHitSomething(int xOggetto, int yOggetto, int larghezzaOggetto, int altezzaOggetto, int& bloccoColpito)
{
	// Verifica sovrapposizione

	bloccoColpito = -1;

	if (x + larghezzaRettangolo > xOggetto && x < xOggetto + larghezzaOggetto && y + altezzaRettangolo > yOggetto && y < yOggetto + altezzaOggetto)
	{
		return true;
	}

	for (int i = 0; i < blocchiMappa; i++)
	{
		if (x + larghezzaRettangolo > xBlocchi[i] && x < xBlocchi[i] + LARGHEZZABLOCCHI && y + altezzaRettangolo > yBlocchi[i] && y < yBlocchi[i] + ALTEZZABLOCCHI)
		{
			bloccoColpito = i;
			return true;
		}
	}

	return false;
}

bool isBulletHitSomething()
{
	return false;
}

void drawMap()
{
	DrawRectangle(0, altezzaSchermo - altezzaPavimento, larghezzaPavimento, altezzaPavimento, Brown);
	for (int i = 0; i < blocchiMappa; i++)
	{
		DrawRectangle(xBlocchi[i], yBlocchi[i], ALTEZZABLOCCHI, LARGHEZZABLOCCHI, Brown);
	}
}

