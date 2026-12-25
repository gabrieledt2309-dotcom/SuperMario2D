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

bool isBulletHitPlayerOrEnemis(int xp, int yp, int r, int xPE, int yPE, int larghezzaPE, int altezzaPE);
bool isPlayerHitBoss(int xOggetto, int yOggetto, int larghezzaOggetto, int altezzaOggetto);
bool IsPlayerHitBlock(int xOggetto, int yOggetto, int larghezzaOggetto, int altezzaOggetto, int& bloccoColpito);
void movment(float& velocitaSalto, bool& isTerra, bool& sinstra1Destra0);
void shoot(int& xProiettileIniziale, bool& isfire, bool& direzioneProiettile);
void drawLife();
void viteMario();
void boss();
void bossAttack();
void bossMovment();
bool isBulletHitBlock(int xp, int yp, int r);
void drawMap();






//--------------------------------------------------------------------------------------------------------------------------------------------
//variabili globali(cosi da non doverle passare come parametri alle funzioni) 
//--------------------------------------------------------------------------------------------------------------------------------------------
Color c = Green;
Color c2 = Red;
int x = 80;
int y = 200;
int altezzaRettangolo = 40;
int larghezzaRettangolo = 40;
int velocitaMario = 4;
int forzaSalto = -18;
int DistanzaProiettile = 200;
int xProiettile = x + larghezzaRettangolo / 2;
int yProiettile = y - altezzaRettangolo / 2;
int raggioProiettile = 10;
int xVita = 180;
int yVita = 20;
int raggioVita = 8;
int nVite = 1;
float gravita = 0.5f;
int xBoss = 800;
int yBoss = 200;
int altezzaBoss = 120;
int larghezzaBoss = 120;
bool isTerra = true;
float velocitaSalto = 0;
float velocitaBoss = 0;
bool sinstra1Destra0 = false;
bool bossIsTerra = false;
int blocchiMappa = 12;
int vitaBoss = 600;
int xProiettileBoss = xBoss + larghezzaBoss / 2;
int yProiettileBoss = yBoss - altezzaBoss / 2;
bool isBossFire = false;
int distanzaProiettileBoss = 400;
int xProiettileBossIniziale = 0;
int raggioProiettileBoss = 30;
bool direzioneProiettileBossSinistra1Destra0 = true;
int altezzaSaltoBoss = false;
int forzaSaltoBoss = -12;
int attesaSaltoBoss = 0;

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

		if (IsPlayerHitBlock(xBoss, yBoss - altezzaBoss, larghezzaBoss, altezzaBoss, bloccoColpito)||isPlayerHitBoss(xBoss, yBoss-altezzaBoss, larghezzaBoss, altezzaBoss))
		{
			x -= velocitaMario;
		}
	}

	// Movimento verso sinistra
	if (KeyDown('A') && x > 0)
	{
		x -= velocitaMario;
		sinstra1Destra0 = true;

		if (IsPlayerHitBlock(xBoss, yBoss - altezzaBoss, larghezzaBoss, altezzaBoss, bloccoColpito) || isPlayerHitBoss(xBoss, yBoss-altezzaBoss, larghezzaBoss, altezzaBoss))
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

	if (IsPlayerHitBlock(xBoss, yBoss - altezzaBoss, larghezzaBoss, altezzaBoss, bloccoColpito) || isPlayerHitBoss(xBoss, yBoss-altezzaBoss, larghezzaBoss, altezzaBoss))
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
		if (isBulletHitPlayerOrEnemis(xProiettile, yProiettile, raggioProiettile, xBoss, yBoss - altezzaBoss, larghezzaBoss, altezzaBoss))
		{
			vitaBoss -= 10;
			isfire = false;
		}
		else if (isBulletHitBlock(xProiettile, yProiettile, raggioProiettile))
		{
			isfire = false;
		}
		else
		{
			DrawCircle(xProiettile, yProiettile, raggioProiettile, Red, LightRed);

			if (direzioneProiettile == false)
			{
				xProiettile += 8;
			}
			else
			{
				xProiettile -= 8;
			}
			if (xProiettile >= xProiettileIniziale + DistanzaProiettile || xProiettile <= xProiettileIniziale - DistanzaProiettile)
			{
				isfire = false;
			}
		}
	}
	else
	{
		isfire = false;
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
	//DrawString(xBoss+larghezzaBoss/2-25, yBoss-100, to_string(vitaBoss).c_str(), "Arial", 20, White);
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
	bossAttack();
	bossMovment();
}

bool IsPlayerHitBlock(int xOggetto, int yOggetto, int larghezzaOggetto, int altezzaOggetto, int& bloccoColpito)
{
	// Verifica sovrapposizione

	bloccoColpito = -1;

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

bool isPlayerHitBoss(int xOggetto, int yOggetto, int larghezzaOggetto, int altezzaOggetto) {

	if (x + larghezzaRettangolo > xOggetto && x < xOggetto + larghezzaOggetto && y + altezzaRettangolo > yOggetto && y < yOggetto + altezzaOggetto)
	{
		return true;
	}
	return false;
}

bool isBulletHitBlock(int xp, int yp, int r)
{
	for (int i = 0; i < blocchiMappa; i++)
	{
		if (xp + r > xBlocchi[i] && xp - r < xBlocchi[i] + LARGHEZZABLOCCHI && yp + r > yBlocchi[i] && yp - r < yBlocchi[i] + ALTEZZABLOCCHI)
		{
			return true;
		}
	}
	return false;
}

bool isBulletHitPlayerOrEnemis(int xp, int yp, int r, int xPE, int yPE, int larghezzaPE, int altezzaPE)
{
	if (xp + r > xPE && xp - r < xPE + larghezzaPE && yp + r > yPE && yp - r < yPE + altezzaPE)
	{
		return true;
	}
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

void bossAttack()
{
	bool playerInRange = xBoss - 300 <= x + larghezzaRettangolo && x + larghezzaRettangolo <= xBoss + larghezzaBoss + 300;
	if (playerInRange && !isBossFire)
	{
		xProiettileBoss = xBoss + larghezzaBoss / 2;
		yProiettileBoss = yBoss - altezzaBoss / 2;
		xProiettileBossIniziale = xProiettileBoss;
		isBossFire = true;
		direzioneProiettileBossSinistra1Destra0 = x + larghezzaRettangolo <= xBoss + larghezzaBoss;
	}

	if (!isBossFire)
	{
		return;
	}

	if (isBulletHitBlock(xProiettileBoss, yProiettileBoss, raggioProiettileBoss))
	{
		isBossFire = false;
		return;
	}

	if (isBulletHitPlayerOrEnemis(xProiettileBoss, yProiettileBoss, raggioProiettileBoss, x, y, larghezzaRettangolo, altezzaRettangolo))
	{
		isBossFire = false;
		return;
	}

	DrawCircle(xProiettileBoss, yProiettileBoss, raggioProiettileBoss, Yellow, LightRed);

	if (direzioneProiettileBossSinistra1Destra0)
	{
		xProiettileBoss -= 5;
	}
	else
	{
		xProiettileBoss += 5;
	}

	if (xProiettileBoss <= xProiettileBossIniziale - distanzaProiettileBoss || xProiettileBoss >= xProiettileBossIniziale + distanzaProiettileBoss)
	{
		isBossFire = false;
	}
}

void bossMovment() {
	int centroMario = x + larghezzaRettangolo / 2;
	int centroBoss = xBoss + larghezzaBoss / 2;
	int distanzaPlayerBoss = centroMario - centroBoss;

	if (xBoss - 300 <= x + larghezzaRettangolo && x + larghezzaRettangolo <= xBoss + larghezzaBoss + 300)
	{
		if (distanzaPlayerBoss <= 0)
		{
			xBoss -= 2;
		}
		else if (distanzaPlayerBoss >= 0)
		{
			xBoss += 2;
		}

		if (xBoss <= 0)
		{
			xBoss = 0;
		}

		if (xBoss + larghezzaBoss >= larghezzaSchermo)
		{
			xBoss = larghezzaSchermo - larghezzaBoss;
		}
	}

	if (attesaSaltoBoss > 0)
	{
		attesaSaltoBoss--;
	}

	if (bossIsTerra && attesaSaltoBoss == 0 && xBoss - 300 <= x + larghezzaRettangolo && x + larghezzaRettangolo <= xBoss + larghezzaBoss + 300)
	{
		velocitaBoss = forzaSaltoBoss;
		bossIsTerra = false;
		attesaSaltoBoss = 120;
	}

	if (!bossIsTerra)
	{
		velocitaBoss += gravita;
		yBoss += velocitaBoss;
	}

	if (yBoss>=altezzaSchermo-altezzaPavimento)
	{
		yBoss = altezzaSchermo - altezzaPavimento;
		velocitaBoss = 0;
		bossIsTerra = true;
	}
}
