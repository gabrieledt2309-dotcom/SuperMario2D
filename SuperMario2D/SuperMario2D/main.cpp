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
const int DURATAINVULNERABILITA = 120;
const int ALTEZZABLOCCHI = 60;
const int LARGHEZZABLOCCHI = 60;

#include "immediate2d.h"

//--------------------------------------------------------------------------------------------------------------------------------------------
// prototipo funzioni
//--------------------------------------------------------------------------------------------------------------------------------------------

bool isBulletHitPlayerOrEnemis(int xp, int yp, int r, int xPE, int yPE, int larghezzaPE, int altezzaPE);
bool isPlayerHitBoss(int xOggetto, int yOggetto, int larghezzaOggetto, int altezzaOggetto);
bool IsPlayerOrEnemisHitBlock(int xPE, int yPE, int larghezzaPE, int altezzaPE, int& bloccoColpito);
void movment(float& velocitaSalto, bool& isTerra, bool& sinstra1Destra0);
void shoot(int& xProiettileIniziale, bool& isfire, bool& direzioneProiettile);
void drawLife();
void viteMario();
void boss();
void bossAttack();
void bossMovment();
bool isBulletHitBlock(int xp, int yp, int r);
void drawMap();
void dannoMario();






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
int nVite = 2;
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
int attesaSparoBoss = 0;
int invulnerabilitaMario = 0;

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

		viteMario();
		DrawRectangle(x, y, larghezzaRettangolo, altezzaRettangolo, Blue);
		movment(velocitaSalto, isTerra, sinstra1Destra0);
		shoot(xProiettileIniziale, isfire, direzioneProiettile);
		//drawLife();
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

		if (IsPlayerOrEnemisHitBlock(x, y, larghezzaRettangolo, altezzaRettangolo, bloccoColpito))
		{
			x -= velocitaMario;
		}
		else if (isPlayerHitBoss(xBoss, yBoss - altezzaBoss, larghezzaBoss, altezzaBoss))
		{
			dannoMario();
			x -= velocitaMario;
		}
	}

	// Movimento verso sinistra
	if (KeyDown('A') && x > 0)
	{
		x -= velocitaMario;
		sinstra1Destra0 = true;

		if (IsPlayerOrEnemisHitBlock(x, y, larghezzaRettangolo, altezzaRettangolo, bloccoColpito))
		{
			x += velocitaMario;
		}
		else if (isPlayerHitBoss(xBoss, yBoss - altezzaBoss, larghezzaBoss, altezzaBoss))
		{
			dannoMario();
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

	if (IsPlayerOrEnemisHitBlock(x, y, larghezzaRettangolo, altezzaRettangolo, bloccoColpito) || isPlayerHitBoss(xBoss, yBoss-altezzaBoss, larghezzaBoss, altezzaBoss))
	{
		if (bloccoColpito==-1)
		{
			dannoMario();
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
	if (invulnerabilitaMario>0)
	{
		DrawRectangle(x-2, y-2, larghezzaRettangolo + 5, altezzaRettangolo + 5, Yellow);
		invulnerabilitaMario--;	
	}

	if (nVite<=0)
	{
		DrawRectangle(0, 0, larghezzaSchermo, altezzaSchermo, White);
	}
}

void boss() {
	//DrawString(xBoss+larghezzaBoss/2-25, yBoss-100, to_string(vitaBoss).c_str(), "Arial", 20, White);
	DrawRectangle(xBoss, yBoss - altezzaBoss, larghezzaBoss, altezzaBoss, Green);
	bossAttack();
	bossMovment();
}

bool IsPlayerOrEnemisHitBlock(int xPE, int yPE, int larghezzaPE, int altezzaPE, int& bloccoColpito)
{
	// Verifica sovrapposizione

	bloccoColpito = -1;

	for (int i = 0; i < blocchiMappa; i++)
	{
		if (xPE + larghezzaPE > xBlocchi[i] && xPE < xBlocchi[i] + LARGHEZZABLOCCHI && yPE + altezzaPE > yBlocchi[i] && yPE < yBlocchi[i] + ALTEZZABLOCCHI)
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

void dannoMario()
{
	if (invulnerabilitaMario == 0 && nVite > 0)
	{
		nVite--;
		invulnerabilitaMario = DURATAINVULNERABILITA;
	}
}

void bossAttack()
{
	bool playerInRange = xBoss - 300 <= x + larghezzaRettangolo && x + larghezzaRettangolo <= xBoss + larghezzaBoss + 300;

	if (attesaSparoBoss > 0)
	{
		attesaSparoBoss--;
	}

	if (playerInRange && !isBossFire && attesaSparoBoss == 0)
	{
		xProiettileBoss = xBoss + larghezzaBoss / 2;
		yProiettileBoss = yBoss - altezzaBoss / 2;
		xProiettileBossIniziale = xProiettileBoss;
		isBossFire = true;
		direzioneProiettileBossSinistra1Destra0 = x + larghezzaRettangolo / 2 < xBoss + larghezzaBoss / 2;
		attesaSparoBoss = 150;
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
		dannoMario();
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
	int bloccoColpito = 0;

	if (xBoss - 300 <= x + larghezzaRettangolo && x + larghezzaRettangolo <= xBoss + larghezzaBoss + 300)
	{
		if (distanzaPlayerBoss <= 0)
		{
			xBoss -= 2;
			if (IsPlayerOrEnemisHitBlock(xBoss, yBoss-altezzaBoss, larghezzaBoss, altezzaBoss, bloccoColpito))
			{
				xBoss += 2;
			}
		}
		else if (distanzaPlayerBoss >= 0)
		{
			xBoss += 2;
			if (IsPlayerOrEnemisHitBlock(xBoss, yBoss-altezzaBoss, larghezzaBoss, altezzaBoss, bloccoColpito))
			{
				xBoss -= 2;
			}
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

	bool sopraBlocco = false;

	for (int i = 0; i < blocchiMappa; i++)
	{
		if (yBoss == yBlocchi[i] && xBoss + larghezzaBoss >= xBlocchi[i] && xBoss <= xBlocchi[i] + LARGHEZZABLOCCHI)
		{
			sopraBlocco = true;
			break;
		}
	}

	bool sopraTerreno = yBoss >= altezzaSchermo - altezzaPavimento;

	if (sopraBlocco==false && sopraTerreno == false)
	{
		bossIsTerra = false;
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

		if (IsPlayerOrEnemisHitBlock(xBoss, yBoss - altezzaBoss, larghezzaBoss, altezzaBoss, bloccoColpito))
		{
			if (velocitaBoss>0)
			{
				yBoss = yBlocchi[bloccoColpito];
				bossIsTerra = true;
			}
			else if (velocitaBoss<0)
			{
				yBoss = yBlocchi[bloccoColpito] + ALTEZZABLOCCHI + altezzaBoss;
				bossIsTerra = false;
			}
			velocitaBoss = 0;
		}
	}

	if (yBoss>=altezzaSchermo-altezzaPavimento)
	{
		yBoss = altezzaSchermo - altezzaPavimento;
		velocitaBoss = 0;
		bossIsTerra = true;
	}
}
