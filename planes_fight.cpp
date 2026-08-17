#define _CRT_SECURE_NO_WARNINGS
#include<stdio.h>
#include<easyx.h>
#include<time.h>
#include<stdlib.h>
#include<math.h>
#include<windows.h>
#include<conio.h>
#pragma comment(lib,"Winmm.lib")

#define SCREEN_WIDTH 400
#define SCREEN_HEIGHT 800

#define PLANE_SIZE 50

#define ENEMY_NUM 8

#define ENEMY_SPEED 1.0

#define BULLET_NUM 10

typedef struct pos
{
	int x;
	int y;
}POS;

typedef struct plane
{
	POS planePos;
	POS planeBullets[BULLET_NUM];
	int bulletLen;
	int bulletSpeed;
}PLANE;

PLANE myPlane;
PLANE enemyPlanes[ENEMY_NUM];
int enemyPlanesLen;
static time_t startTime, endTime;
IMAGE img[3];
int score = 0;
int spaceLast = 0;

void initGame();
void drawGame();
void updateGame();
void initEnemyPlane();
int areInierSecting(POS c1, POS c2, int radius);
void destoryEnemyPlane();
void destoryBullet();
int main()
{

	loadimage(&img[0], "ground.png",SCREEN_WIDTH,SCREEN_HEIGHT);
	loadimage(&img[1], "enemyPlane.png", PLANE_SIZE, PLANE_SIZE);
	loadimage(&img[2], "myPlane.png", PLANE_SIZE, PLANE_SIZE);

	initGame();
	while (1)
	{
		updateGame();
		drawGame();
		initEnemyPlane();
		destoryEnemyPlane();
	    destoryBullet();
		Sleep(1000 / 60);
	}
	getchar();

	return 0;
}

void initGame()
{
	initgraph(SCREEN_WIDTH, SCREEN_HEIGHT);
	score = 0;

	srand((unsigned)time(NULL));    //随机数种子

	myPlane.bulletLen = 0;
	myPlane.bulletSpeed = 3;
	myPlane.planePos = { SCREEN_WIDTH / 2 - PLANE_SIZE / 2,SCREEN_HEIGHT-PLANE_SIZE };

	enemyPlanesLen = 0;

	startTime = time(NULL);
}

void drawGame()
{
	BeginBatchDraw();//开始批量贴图
	putimage(0, 0, &img[0]);
	putimage(myPlane.planePos.x - PLANE_SIZE / 2, myPlane.planePos.y - PLANE_SIZE / 2, &img[2],SRCCOPY);
	
	for (int i = 0;i < enemyPlanesLen;i++)
	{
		putimage(enemyPlanes[i].planePos.x - PLANE_SIZE / 2, enemyPlanes[i].planePos.y - PLANE_SIZE / 2, &img[1],SRCAND);	
	}
	for (int i = 0;i < myPlane.bulletLen;i++)
	{
		setfillcolor(RED);
		solidcircle(myPlane.planeBullets[i].x, myPlane.planeBullets[i].y, PLANE_SIZE / 5);
	}
	RECT rect = { 0,PLANE_SIZE,SCREEN_WIDTH,SCREEN_HEIGHT };
	setbkmode(TRANSPARENT); //文字背景透明
	char str [30];
	sprintf(str, "分数：%d", score);
	drawtext(str, &rect, DT_TOP|DT_CENTER);
	EndBatchDraw();
}

void updateGame()
{
	if (GetAsyncKeyState('W') & 0x8000)
	{
		myPlane.planePos.y -= 4;
	}
	if (GetAsyncKeyState('S') & 0x8000)
	{
		myPlane.planePos.y += 4;
	}
	if (GetAsyncKeyState('A') & 0x8000)
	{
		myPlane.planePos.x -= 4;
	} 
	if (GetAsyncKeyState('D') & 0x8000)
	{
		myPlane.planePos.x += 4;
	}
	
	int spaceNow = GetAsyncKeyState(VK_SPACE) & 0x8000;
	if(spaceNow&&!spaceLast)
	{
			if (myPlane.bulletLen < BULLET_NUM)
			{
				myPlane.planeBullets[myPlane.bulletLen].x = myPlane.planePos.x;
				myPlane.planeBullets[myPlane.bulletLen].y = myPlane.planePos.y-PLANE_SIZE/2;
				PlaySound("shoot.wav", NULL, SND_FILENAME | SND_ASYNC | SND_NOWAIT);
				myPlane.bulletLen++;
			}
		}
	for (int i = 0;i < myPlane.bulletLen;i++)
	{
		myPlane.planeBullets[i].y -= myPlane.bulletSpeed;
	}
	for (int i = 0;i < enemyPlanesLen;i++)
	{
		enemyPlanes[i].planePos.y += myPlane.bulletSpeed;
	}
	spaceLast = spaceNow;
	
}

void initEnemyPlane()
{
	endTime = time(NULL);
	double elapsedTime = difftime(endTime, startTime);
	if (elapsedTime >= ENEMY_SPEED)
	{
		if (enemyPlanesLen < ENEMY_NUM)
		{
			int x = (rand() % (SCREEN_WIDTH - 2 * PLANE_SIZE)) + PLANE_SIZE;
			int y = -PLANE_SIZE;
			enemyPlanes[enemyPlanesLen].planePos.x = x;
			enemyPlanes[enemyPlanesLen].planePos.y = y;
			enemyPlanesLen++;
		}
		startTime = endTime;
	}
}

void destoryEnemyPlane()
{
	for (int i = 0;i < enemyPlanesLen;i++)
	{
		if (areInierSecting(myPlane.planePos, enemyPlanes[i].planePos, PLANE_SIZE))
		{
			if (IDYES == MessageBox(GetHWnd(), "游戏结束，是否重新开始游戏","提示",MB_YESNO))
			{
				initGame();
			}
			else
			{
				exit(0);
			}
		}
		if (enemyPlanes[i].planePos.y > SCREEN_HEIGHT)
		{
			for (int j = i;j < enemyPlanesLen-1;j++)
			{
				enemyPlanes[j] = enemyPlanes[j + 1];
			}
			enemyPlanesLen--;
			i--;
		}
	}
}

int areInierSecting(POS c1, POS c2, int radius)
{
	return abs(c1.x - c2.x) <= radius && abs(c1.y - c2.y) <= radius;
}

void destoryBullet()
{
	for (int i = 0;i < enemyPlanesLen;i++)
	{
		for (int j = 0;j < myPlane.bulletLen;j++)
		{
			if (areInierSecting(enemyPlanes[i].planePos, myPlane.planeBullets[j], PLANE_SIZE))
			{
				for (int x = i;x < enemyPlanesLen - 1;x++)
				{
					enemyPlanes[x] = enemyPlanes[x + 1];
				}
				enemyPlanesLen--;
				i--;
				for (int y = j;y < myPlane.bulletLen - 1;y++)
				{
					myPlane.planeBullets[y] = myPlane.planeBullets[y + 1];
				}
				myPlane.bulletLen--;
				j--;
				break;
				score += 10;
			}
		}
	}
	for (int i = 0;i < myPlane.bulletLen;i++)
	{
		if (myPlane.planeBullets[i].y < 0)
		{
			for (int j = i;j < myPlane.bulletLen - 1;j++)
			{
				myPlane.planeBullets[j] = myPlane.planeBullets[j + 1];
			}
			myPlane.bulletLen--;
			i--;
		}
	}

}


