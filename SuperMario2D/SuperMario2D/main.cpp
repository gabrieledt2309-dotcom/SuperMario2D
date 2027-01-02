using namespace std;
#include <cstdlib>
#include <ctime>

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
bool IsPlayerOrEnemisHitBlock(int xPE, int yPE, int larghezzaPE, int altezzaPE, int& bloccoColpito, int xB[], int yB[], int nEl);
void movment(float& velocitaSalto, bool& isTerra, bool& sinstra1Destra0);
void shoot(int& xProiettileIniziale, bool& isfire, bool& direzioneProiettile);
void drawLife();
void viteMario();
void boss(Image bossImage, Image bowserOpposto);
void bossAttack();
void bossMovment();
bool isBulletHitBlock(int xp, int yp, int r, int xB[], int yB[], int nEl);
void drawMap(Image blocchi, Image pavimento);
void dannoMario();
bool death();
void drawMario(Image marioImage, Image marioOppostoImage, Image marioSaltoImage, Image marioSaltoOppostoImage, Image marioCorsaFrame1, Image marioCorsaFrame2, Image marioCorsaFrame1Opposto, Image marioCorsaFrame2Opposto);
void misteryBlock(int powerUp[], Image mistery, Image misteryUsato);
void drawCoin();







//--------------------------------------------------------------------------------------------------------------------------------------------
//variabili globali(cosi da non doverle passare come parametri alle funzioni) 
//--------------------------------------------------------------------------------------------------------------------------------------------
int x = 80;
int y = 200;
int altezzaRettangolo = 48;
int larghezzaRettangolo = 48;
int velocitaMario = 4;
int forzaSalto = -15;
int DistanzaProiettile = 200;
int xProiettile = x + larghezzaRettangolo / 2;
int yProiettile = y - altezzaRettangolo / 2;
int raggioProiettile = 10;
int xVita = larghezzaSchermo - 100;
int yVita = 80;
int raggioVita = 30;
int nVite = 2;
float gravita = 0.5f;
int xBoss = 1800;
int yBoss = altezzaSchermo - altezzaPavimento;
int altezzaBoss = 120;
int larghezzaBoss = 120;
bool isTerra = true;
float velocitaSalto = 0;
float velocitaBoss = 0;
bool sinstra1Destra0 = false;
bool bossIsTerra = false;
int vitaBoss = 600;
int xProiettileBoss = xBoss + larghezzaBoss / 2;
int yProiettileBoss = yBoss - altezzaBoss / 2;
bool isBossFire = false;
int distanzaProiettileBoss = 400;
int xProiettileBossIniziale = 0;
int raggioProiettileBoss = 30;
bool direzioneProiettileBossSinistra1Destra0 = true;
bool direzioneBossSinistra1Destra0 = true;
int altezzaSaltoBoss = false;
int forzaSaltoBoss = -12;
int attesaSaltoBoss = 0;
int attesaSparoBoss = 0;
int invulnerabilitaMario = 0;
bool isMarioDead = false;
int attesaMovimentoBoss = 0;
int centroMarioattesa = x + larghezzaRettangolo / 2;
int attesaCambioFrame = 8;
bool frameCorsa = false;
bool bloccoMisteryColpito = false;
int xDrawMonete = larghezzaSchermo - 200;
int yDrawMonete = 80;
int raggioDrawMonete = 30;

int blocchiMappa = 40;
int xBlocchi[MAXEL] = { 160, 220, 280, 400, 460, 460, 520, 520, 520, 640, 700, 840, 840, 840, 840, 900, 900, 900, 1080, 1140, 1140, 1200, 1200, 1380, 1440, 1500, 1560, 1620, 1620, 1680, 100, 160, 280, 340, 460, 520, 640,  1080, 1260, 1440 };
int yBlocchi[MAXEL] = { 825, 825, 825, 885, 885, 825, 885, 825, 765, 645, 645, 705, 765, 825, 885, 765, 825, 885, 885, 885, 825, 885, 825, 885, 885, 705, 705, 705, 885, 885, 645, 645, 465, 465, 285, 285, 405,  645, 525, 405 };
int xMisteryBlocchi[MAXEL] = { 520, 700 };
int yMisteryBlocchi[MAXEL] = { 105, 405 };
bool misteryColpito[MAXEL] = { false, false };
int blocchiMistery = 2;
bool superMario = false;

int xOggetti;
int yOggetti;
int larghezzaOggetti = 20;
int altezzaOggetti = 20;
int nMonete = 0;

//--------------------------------------------------------------------------------------------------------------------------------------------
// run
//--------------------------------------------------------------------------------------------------------------------------------------------

void run() {
	srand(time(NULL));
	int powerUp[2] = { (rand() % 3) + 1, (rand() % 3) + 1};
	bool isfire = false;
	int xProiettileIniziale = 0;
	bool direzioneProiettile;
	Image mario = LoadImage("mario.png");
	Image marioOpposto = LoadImage("marioOpposto.png");
	Image marioSalto = LoadImage("marioSalto.png");
	Image marioSaltoOpposto = LoadImage("marioSaltoOpposto.png");
	Image bowser = LoadImage("bowser.png");
	Image bowserOpposto = LoadImage("bowserOpposto.png");
	Image marioCorsaFrame1 = LoadImage("marioCorsaFrame1.png");
	Image marioCorsaFrame2 = LoadImage("marioCorsaFrame2.png");
	Image marioCorsaFrame1Opposto = LoadImage("marioCorsaFrame1Opposto.png");
	Image marioCorsaFrame2Opposto = LoadImage("marioCorsaFrame2Opposto.png");
	Image blocchi = LoadImage("blocchi.png");
	Image pavimento = LoadImage("pavimento.png");
	Image mistery = LoadImage("mistery.png");
	Image misteryUsato = LoadImage("misteryUsato.png");


	while (true)
	{
		if (!death())
		{
			drawMap(blocchi, pavimento);
			misteryBlock(powerUp, mistery, misteryUsato);
			drawCoin();
			drawLife();

			viteMario();
			drawMario(mario, marioOpposto, marioSalto, marioSaltoOpposto, marioCorsaFrame1, marioCorsaFrame2, marioCorsaFrame1Opposto, marioCorsaFrame2Opposto);
			movment(velocitaSalto, isTerra, sinstra1Destra0);
			shoot(xProiettileIniziale, isfire, direzioneProiettile);
			boss(bowser, bowserOpposto);

		}
		else
		{
			DrawRectangle(0, 0, larghezzaSchermo, altezzaSchermo, Black);
			DrawString(larghezzaSchermo / 2 - 200, altezzaSchermo / 2, "GAME OVER", "Arial", 50, Red);
		}

		Wait(16);

		Clear(Cyan);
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

		if (IsPlayerOrEnemisHitBlock(x, y, larghezzaRettangolo, altezzaRettangolo, bloccoColpito, xBlocchi, yBlocchi, blocchiMappa)||IsPlayerOrEnemisHitBlock(x, y, larghezzaRettangolo, altezzaRettangolo, bloccoColpito, xMisteryBlocchi, yMisteryBlocchi, blocchiMappa))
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

		if (IsPlayerOrEnemisHitBlock(x, y, larghezzaRettangolo, altezzaRettangolo, bloccoColpito, xBlocchi, yBlocchi, blocchiMappa)||IsPlayerOrEnemisHitBlock(x, y, larghezzaRettangolo, altezzaRettangolo, bloccoColpito, xMisteryBlocchi, yMisteryBlocchi, blocchiMappa))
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
		if (y + altezzaRettangolo >= yBlocchi[i] && x + larghezzaRettangolo >= xBlocchi[i] && x <= xBlocchi[i] + LARGHEZZABLOCCHI)
		{
			sopraBlocco = true;
		}
	}

	for (int i = 0; i < blocchiMistery; i++)
	{
		if (y + altezzaRettangolo >= yMisteryBlocchi[i] && x + larghezzaRettangolo >= xMisteryBlocchi[i] && x <= xMisteryBlocchi[i] + LARGHEZZABLOCCHI)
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

	if (IsPlayerOrEnemisHitBlock(x, y, larghezzaRettangolo, altezzaRettangolo, bloccoColpito, xBlocchi, yBlocchi, blocchiMappa))
	{
		if (velocitaSalto > 0)
		{
			y = yBlocchi[bloccoColpito] - altezzaRettangolo;
			isTerra = true;
		}
		else if (velocitaSalto < 0)
		{
			y = yBlocchi[bloccoColpito] + ALTEZZABLOCCHI;
			isTerra = false;
		}

		velocitaSalto = 0;
	}
	else if (IsPlayerOrEnemisHitBlock(x, y, larghezzaRettangolo,altezzaRettangolo, bloccoColpito,xMisteryBlocchi, yMisteryBlocchi, blocchiMistery))
	{
		if (velocitaSalto > 0)
		{
			y = yMisteryBlocchi[bloccoColpito] - altezzaRettangolo;
			isTerra = true;
		}
		else if (velocitaSalto < 0)
		{
			y = yMisteryBlocchi[bloccoColpito] + ALTEZZABLOCCHI;
			isTerra = false;
			bloccoMisteryColpito = true;
			misteryColpito[bloccoColpito] = true;
		}

		velocitaSalto = 0;
	}
	else if (isPlayerHitBoss(xBoss, yBoss - altezzaBoss, larghezzaBoss, altezzaBoss))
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
		else if (isBulletHitBlock(xProiettile, yProiettile, raggioProiettile, xBlocchi, yBlocchi, blocchiMappa)||isBulletHitBlock(xProiettile, yProiettile, raggioProiettile, xMisteryBlocchi, yMisteryBlocchi, blocchiMistery))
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
	DrawString(xVita - 16, yVita - 22, to_string(nVite).c_str(), "Arial", 30, Black);
}

void viteMario()
{
	if (invulnerabilitaMario > 0)
	{
		DrawRectangle(x - 2, y - 2, larghezzaRettangolo + 5, altezzaRettangolo + 5, Yellow);
		invulnerabilitaMario--;
	}
}

void boss(Image bossImage, Image bowserOpposto) {
	if (vitaBoss>0)
	{
		DrawRectangle(larghezzaSchermo / 2 - 300, 40, vitaBoss, 20, Red);
		DrawRectangle(larghezzaSchermo / 2 - 300, 40, 600, 20, Transparent, LightRed);
		DrawString(larghezzaSchermo / 2 - 20, 35, to_string(vitaBoss).c_str(), "Arial", 20, White);
		if (direzioneBossSinistra1Destra0)
		{
			DrawImage(xBoss, yBoss - altezzaBoss, bossImage);
		}
		else
		{
			DrawImage(xBoss, yBoss - altezzaBoss, bowserOpposto);
		}
		bossAttack();
		bossMovment();
	}
}

bool IsPlayerOrEnemisHitBlock(int xPE, int yPE, int larghezzaPE, int altezzaPE, int& bloccoColpito, int xB[], int yB[], int nEl)
{
	// Verifica sovrapposizione

	bloccoColpito = -1;

	for (int i = 0; i < nEl; i++)
	{
		if (xPE + larghezzaPE > xB[i] && xPE < xB[i] + LARGHEZZABLOCCHI && yPE + altezzaPE > yB[i] && yPE < yB[i] + ALTEZZABLOCCHI)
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

bool isBulletHitBlock(int xp, int yp, int r, int xB[], int yB[], int nEl)
{
	for (int i = 0; i < nEl; i++)
	{
		if (xp + r > xB[i] && xp - r < xB[i] + LARGHEZZABLOCCHI && yp + r > yB[i] && yp - r < yB[i] + ALTEZZABLOCCHI)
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

void drawMap(Image blocchi, Image pavimento)
{
	DrawImage(0, altezzaSchermo - altezzaPavimento, pavimento);
	for (int i = 0; i < blocchiMappa; i++)
	{
		DrawImage(xBlocchi[i], yBlocchi[i], blocchi);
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
	bool direzionePlayer;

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

	if (isBulletHitBlock(xProiettileBoss, yProiettileBoss, raggioProiettileBoss, xBlocchi, yBlocchi, blocchiMappa)||isBulletHitBlock(xProiettileBoss, yProiettileBoss, raggioProiettileBoss, xMisteryBlocchi, yMisteryBlocchi, blocchiMistery))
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

	attesaMovimentoBoss++;

	if (attesaMovimentoBoss >= 33)
	{
		centroMarioattesa = x + larghezzaRettangolo / 2;
		attesaMovimentoBoss = 0;
	}

	int centroMario = centroMarioattesa;
	int centroBoss = xBoss + larghezzaBoss / 2;
	int distanzaPlayerBoss = centroMario - centroBoss;
	int bloccoColpito = 0;

	if (xBoss - 300 <= x + larghezzaRettangolo && x + larghezzaRettangolo <= xBoss + larghezzaBoss + 300)
	{
		if (distanzaPlayerBoss <= 0)
		{
			xBoss -= 2;
			direzioneBossSinistra1Destra0 = true;
			if (IsPlayerOrEnemisHitBlock(xBoss, yBoss - altezzaBoss, larghezzaBoss, altezzaBoss, bloccoColpito, xBlocchi, yBlocchi, blocchiMappa))
			{
				xBoss += 2;
			}
		}
		else if (distanzaPlayerBoss >= 0)
		{
			xBoss += 2;
			direzioneBossSinistra1Destra0 = false;
			if (IsPlayerOrEnemisHitBlock(xBoss, yBoss - altezzaBoss, larghezzaBoss, altezzaBoss, bloccoColpito, xBlocchi, yBlocchi, blocchiMappa))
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

	if (sopraBlocco == false && sopraTerreno == false)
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

		if (IsPlayerOrEnemisHitBlock(xBoss, yBoss - altezzaBoss, larghezzaBoss, altezzaBoss, bloccoColpito, xBlocchi, yBlocchi, blocchiMappa))
		{
			if (velocitaBoss > 0)
			{
				yBoss = yBlocchi[bloccoColpito];
				bossIsTerra = true;
			}
			else if (velocitaBoss < 0)
			{
				yBoss = yBlocchi[bloccoColpito] + ALTEZZABLOCCHI + altezzaBoss;
				bossIsTerra = false;
			}
			velocitaBoss = 0;
		}
	}

	if (yBoss >= altezzaSchermo - altezzaPavimento)
	{
		yBoss = altezzaSchermo - altezzaPavimento;
		velocitaBoss = 0;
		bossIsTerra = true;
	}
}

bool death() {

	if (nVite > 0)
	{
		return false;
	}

	if (nVite <= 0)
	{
		isMarioDead = true;
	}

	if (isMarioDead)
	{
		return true;
	}

}

void drawMario(Image marioImage, Image marioOppostoImage, Image marioSaltoImage, Image marioSaltoOppostoImage, Image marioCorsaFrame1, Image marioCorsaFrame2, Image marioCorsaFrame1Opposto, Image marioCorsaFrame2Opposto) {
	bool isInMovimento = KeyDown('A') || KeyDown('D');
	if (!isTerra)
	{
		if (sinstra1Destra0)
		{
			DrawImage(x, y, marioSaltoOppostoImage);
		}
		else
		{
			DrawImage(x, y, marioSaltoImage);
		}
	}
	else if (isInMovimento)
	{
		attesaCambioFrame--;
		if (attesaCambioFrame <= 0)
		{
			frameCorsa = !frameCorsa;
			attesaCambioFrame = 8;
		}

		if (sinstra1Destra0)
		{
			if (frameCorsa)
			{
				DrawImage(x, y, marioCorsaFrame1Opposto);
			}
			else
			{
				DrawImage(x, y, marioCorsaFrame2Opposto);
			}
		}
		else
		{
			if (frameCorsa)
			{
				DrawImage(x, y, marioCorsaFrame1);
			}
			else
			{
				DrawImage(x, y, marioCorsaFrame2);
			}
		}
	}
	else
	{
		if (sinstra1Destra0)
		{
			DrawImage(x, y, marioOppostoImage);
		}
		else
		{
			DrawImage(x, y, marioImage);
		}
	}
}

void misteryBlock(int powerUp[], Image mistery, Image misteryUsato) {

	for (int i = 0; i < blocchiMistery; i++)
	{
		if (misteryColpito[i] == true)
		{
			xOggetti = xMisteryBlocchi[i] + 20;
			yOggetti = yMisteryBlocchi[i] - 20;
			DrawImage(xMisteryBlocchi[i], yMisteryBlocchi[i], misteryUsato);
			if (powerUp[i] == 1)
			{
				DrawRectangle(xOggetti, yOggetti, larghezzaOggetti, altezzaOggetti, Red);
			}
			if (powerUp[i] == 2 || powerUp[i] == 3)
			{
				DrawRectangle(xOggetti, yOggetti, larghezzaOggetti, altezzaOggetti, Yellow);
			}

			if (powerUp[i] != 0 && x + larghezzaRettangolo > xOggetti && x < xOggetti + larghezzaOggetti && y + altezzaRettangolo > yOggetti && y < yOggetti + altezzaOggetti)
			{
				if (powerUp[i] == 1)
				{
					superMario = true;
				}
				else if (powerUp[i] == 2 || powerUp[i] == 3)
				{
					nMonete++;
				}
				powerUp[i] = 0;
			}
		}
		else
		{
			DrawImage(xMisteryBlocchi[i], yMisteryBlocchi[i], mistery);
		}
	}
}

void drawCoin(){
	DrawCircle(xDrawMonete, yDrawMonete, raggioDrawMonete, Yellow, Brown);
	DrawString(xDrawMonete - 16, yDrawMonete - 22, to_string(nMonete).c_str(), "Arial", 30, Black);
}