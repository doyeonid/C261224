#include <iostream>
#include <conio.h>

using namespace std;

#define MAX_Y_SIZE		10
#define MAX_X_SIZE		10


int main(int argc, char* argv[])
{

	int Map[MAX_Y_SIZE][MAX_X_SIZE] =
	{
		{1, 1, 1, 1, 1, 1, 1, 1, 1, 1},
		{1, 0, 0, 0, 0, 0, 0, 0, 0, 1},
		{1, 0, 0, 0, 1, 0, 0, 0, 0, 1},
		{1, 0, 0, 0, 1, 0, 0, 0, 0, 1},
		{1, 0, 0, 0, 1, 0, 0, 0, 0, 1},
		{1, 0, 0, 0, 1, 0, 0, 0, 0, 1},
		{1, 0, 0, 0, 1, 0, 0, 0, 0, 1},
		{1, 0, 0, 0, 0, 0, 0, 0, 0, 1},
		{1, 0, 0, 0, 0, 0, 0, 0, 0, 1},
		{1, 1, 1, 1, 1, 1, 1, 1, 1, 1}
	};

	char MapData[10] = { ' ', '#', };

	bool bRunning = true;

	int PlayerX = 1;
	int PlayerY = 1;
	char PlayerShape = 'P';

	int MonsterX = 8;
	int MonsterY = 8;
	char MonsterShape = 'M';

	srand(unsigned int(time(nullptr)));

	while (bRunning)
	{
		//Input
		int Key = 0;
		int NextPlayerX = PlayerX;
		int NextPlayerY = PlayerY;

		int NextMonsterX = MonsterX;
		int NextMonsterY = MonsterY;

		int MonsterRand = rand() % 4;


		if (_kbhit())
		{
			Key = _getch();
			Key = tolower(Key);
		}

		//Tick
		if (Key == 'w')
		{
			NextPlayerY--;
		}
		if (Key == 's')
		{
			NextPlayerY++;
		}
		if (Key == 'a')
		{
			NextPlayerX--;
		}
		if (Key == 'd')
		{
			NextPlayerX++;
		}
		if (Key == 27) //esc
		{
			bRunning = false;
		}

		if (MonsterRand == 0)
		{
			NextMonsterY--;
		}
		if (MonsterRand == 1)
		{
			NextMonsterY++;
		}
		if (MonsterRand == 2)
		{
			NextMonsterX--;
		}
		if (MonsterRand == 3)
		{
			NextMonsterX++;
		}



		//Predict
		if (0 == Map[NextPlayerY][NextPlayerX])
		{
			PlayerX = NextPlayerX;
			PlayerY = NextPlayerY;
		}


		if (0 == Map[NextMonsterY][NextMonsterX])
		{
			MonsterX = NextMonsterX;
			MonsterY = NextMonsterY;
		}


		//Render
		system("cls");
		for (int Y = 0; Y < MAX_Y_SIZE; ++Y)
		{
			for (int X = 0; X < MAX_X_SIZE; ++X)
			{
				if (PlayerX == X && PlayerY == Y)
				{
					cout << PlayerShape << " ";
				}
				else if (MonsterX == X && MonsterY == Y)
				{
					cout << MonsterShape << " ";
				}
				else
				{
					cout << MapData[Map[Y][X]] << " ";
				}
			}
			cout << endl;
		}
	}


	return 0;
}

/*
	int Inventory[10] = { 0, };

	//숫자로 모양이던, 그림, 문자 맵핑(사상)
	int Map[3][3] = {
		{1, 2, 3},
		{4, 5, 6},
		{7, 8, 9}
	};

	for (int i = 0; i < 10; i++) {
		cout << Inventory[i];
	}

	cout << endl;

	//다중 반복문
	for (int Y = 0; Y < 3; Y++) {
		for (int X = 0; X < 3; X++) {
			cout << Map[Y][X] << ", ";
		}
		cout << endl;
	}
*/



/*
	int Map[10] = { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10}; //전부 0으로 초기화

	cout << Map << endl;
	cout << &Map[0] << endl; //위랑 같음
	cout << Map[1] << endl;
	cout << *(Map+1) << endl;

	int* MapPointer = Map;

	cout << MapPointer[0] << endl; //Map[0]
	cout << *MapPointer << endl;

	cout << *(MapPointer + 1) << endl;
	cout << MapPointer[1] << endl; //위랑 같음

	cout << *(MapPointer++) << endl; //1 -> 가리키고 후위연산
	cout << *MapPointer << endl; //2

	for (; *MapPointer < 11; MapPointer++) {
		cout << *MapPointer << endl;
	}
*/

/* 261223 복습
	메모리 저장되는 공간을 어떻게 사용할지 정의
	datatype =>  int, float, bool, char
	-> 한글이나 다른언어는 지원안함
	-> 지금 나오는 건 OS지원(C언어 기준)
	-> unicode
*/