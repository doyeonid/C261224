#pragma once //다른 곳에서 한번 호출했으면 더이상 실행하지 마라.

#define MAX_Y_SIZE		10
#define MAX_X_SIZE		10

extern int Map[MAX_Y_SIZE][MAX_X_SIZE];

extern char MapData[10];

extern bool bRunning;

struct FVector2D
{
	int X;
	int Y;
};

typedef struct _CharacterInfo
{
	FVector2D Location;
	char Shape;
	int Attack;
	int HP;
	int Defence;
} FCharacterInfo;

extern FCharacterInfo PlayerInfo;
extern FCharacterInfo MonsterInfo;

extern int Key;

extern int MonterExcuteMoveTick;
extern int MonsterTickCount;

extern int NextPlayerX;
extern int NextPlayerY;
extern int NextMonsterX;
extern int NextMonsterY;


void Input();
void Render();
void Tick();