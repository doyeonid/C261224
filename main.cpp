#include "Engine.h"


int main(int argc, char* argv[])
{

	while (bRunning)
	{
		Input();
		Tick();
		Render();
	}

	return 0;
}





/* 배틀 함수 추가
	#include <iostream>
	#include <conio.h>

	using namespace std;

	#define MAX_Y_SIZE		10
	#define MAX_X_SIZE		10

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

	//M
	char MapData[10] = { ' ', '#', };

	bool bRunning = true;

	//C++ compiler�� ������.
	struct FVector2D
	{
		int X;
		int Y;
	};

	//c style struct ����
	typedef struct _CharacterInfo
	{
		FVector2D Location;
		char Shape;
		int Attack;
		int HP;
		int Defence;
	} FCharacterInfo;

	FCharacterInfo PlayerInfo{ 1, 1, 'P', 30, 100, 10 };
	FCharacterInfo MonsterInfo{ 8, 8, 'M', 30, 50, 5 };

	int Key = 0;

	//int PlayerX = 1;
	//int PlayerY = 1;
	//char PlayerShape = 'P';
	//
	//int MonsterX = 8;
	//int MonsterY = 8;
	//char MonsterShape = 'M';
	int MonterExcuteMoveTick = 15;
	int MonsterTickCount = 1;

	int NextPlayerX = 0;
	int NextPlayerY = 0;
	int NextMonsterX = 0;
	int NextMonsterY = 0;


	//Declare
	void Input();
	void Render();
	void Tick();

	bool Battle();


	int main(int argc, char* argv[])
	{

		while (bRunning)
		{
			Input();
			Tick();
			Render();
		}

		return 0;
	}

	//Implementaion, Define
	void Input()
	{
		Key = 0;

		if (_kbhit())
		{
			Key = _getch();
			//Tick
			Key = tolower(Key);
		}
	}

	void Render()
	{
		//Render
		system("cls");
		for (int Y = 0; Y < MAX_Y_SIZE; ++Y)
		{
			for (int X = 0; X < MAX_X_SIZE; ++X)
			{
				if (PlayerInfo.Location.X == X &&
					PlayerInfo.Location.Y == Y)
				{
					cout << PlayerInfo.Shape << " ";
				}
				else if (MonsterInfo.Location.X == X &&
					MonsterInfo.Location.Y == Y)
				{
					cout << MonsterInfo.Shape << " ";
				}
				else
				{
					cout << MapData[Map[Y][X]] << " ";
				}
			}
			cout << endl;
		}

		cout << MonsterInfo.Location.X << ", "
			<< MonsterInfo.Location.Y << endl;
	}

	void Tick()
	{
		NextPlayerX = PlayerInfo.Location.X;
		NextPlayerY = PlayerInfo.Location.Y;
		NextMonsterX = MonsterInfo.Location.X;
		NextMonsterY = MonsterInfo.Location.Y;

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

		if (MonsterTickCount % MonterExcuteMoveTick == 0)
		{
			MonsterTickCount = 0;
			int Direction = rand() % 4; // 0 ~ 3

			if (Direction == 0)
			{
				NextMonsterY--;
			}
			else if (Direction == 1)
			{
				NextMonsterY++;
			}
			else if (Direction == 2)
			{
				NextMonsterX--;
			}
			else if (Direction == 3)
			{
				NextMonsterX++;
			}
		}

		//Predict
		if (0 == Map[NextPlayerY][NextPlayerX])
		{
			PlayerInfo.Location.X = NextPlayerX;
			PlayerInfo.Location.Y = NextPlayerY;
		}

		if (0 == Map[NextMonsterY][NextMonsterX])
		{
			MonsterInfo.Location.X = NextMonsterX;
			MonsterInfo.Location.Y = NextMonsterY;
		}

		//�浹 ����
		if (MonsterInfo.Location.X == PlayerInfo.Location.X &&
			MonsterInfo.Location.Y == PlayerInfo.Location.Y)
		{
			if (Battle())
			{
				//Respawn
			}
			else
			{
				bRunning = false;
			}
			//�״���?
			//bRunning = false;
		}

		MonsterTickCount++;
	}


	void BattleInput();
	bool BattleTick();
	void BattleRender();
	bool BattleEndPlay();

	void Respawn()
	{
		MonsterInfo.Location.X = rand() % 8 + 1;
		MonsterInfo.Location.Y = rand() % 8 + 1;
		MonsterInfo.HP = 50;

	}


	bool Battle()
	{
		int Type = 0;

		//���� �ߴ� ���� ����
		while (PlayerInfo.HP > 0 && MonsterInfo.HP > 0)
		{
			BattleInput();
			BattleTick();
			BattleRender();
		}

		return BattleEndPlay();
	}

	void BattleInput()
	{
		Key = 0;
		//Input
		Key = _getch();
	}

	bool BattleTick()
	{
		float AddtiveEffect = 0.0f;

		if (Key == '1')
		{

		}
		else if (Key == '2')
		{
			AddtiveEffect = 0.3f;
		}
		else
		{
			return false;
		}


		float PlayerPecent = (float)(rand() % 100 + 1) / 100.0f;
		float MonsterPecent = (float)(rand() % 100 + 1) / 100.0f;

		//Tick
		float RealPercent = (1.0f - AddtiveEffect);
		float MonsterDamage = (PlayerInfo.Attack * PlayerPecent) * RealPercent;
		float PlayerDamage = (MonsterInfo.Attack * MonsterPecent) * RealPercent;

		MonsterInfo.HP -= (int)PlayerDamage;
		PlayerInfo.HP -= (int)MonsterDamage;


		PlayerInfo.HP = PlayerInfo.HP < 0 ? 0 : PlayerInfo.HP;
		MonsterInfo.HP = MonsterInfo.HP < 0 ? 0 : MonsterInfo.HP;

		return true;

	}

	void BattleRender()
	{
		//Render
		system("cls");
		cout << "Player HP :" << PlayerInfo.HP << endl;
		cout << "Monster HP : " << MonsterInfo.HP << endl;
		cout << "1 : ����, 2 : ��� ?" << endl;
	}

	bool BattleEndPlay()
	{
		bool bResult = false;
		if (PlayerInfo.HP == 0 && MonsterInfo.HP == 0)
		{
			cout << "You die." << endl;
		}
		else if (MonsterInfo.HP == 0)
		{
			cout << "Victory" << endl;
			bResult = true;
			Respawn();
		}
		else //PlayerHP = 0;
		{
			cout << "You die." << endl;
		}

		_getch();

		return bResult;
	}
*/

/* 배틀 추가
	#include <iostream>
	#include <conio.h>

	using namespace std;

	#define MAX_Y_SIZE		10
	#define MAX_X_SIZE		10

	//전역변수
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

	//C++ compiler라서 지원됨.
	struct FVector2D
	{
		int X;
		int Y;
	};

	//c style struct 선언
	typedef struct _CharacterInfo {
		FVector2D Location;
		char Shape;
		int HP;
		int Attack;
		int Defence;
		float Percent;
	}FCharacterInfo;

	FCharacterInfo PlayerInfo { 1, 1, 'P', 100, 30, 10, 0.0f }; //초기화 //main에서 해도 됨
	FCharacterInfo MonsterInfo { 8, 8, 'M', 50, 20, 5, 0.0f};

	//PlayerInfo
	//int PlayerX = 1;
	//int PlayerY = 1;
	//char PlayerShape = 'P';
	//
	//MonsterInfo
	//int MonsterX = 8;
	//int MonsterY = 8;
	//char MonsterShape = 'M';

	int MonsterExcuteMoveTick = 10;
	int MonsterTickCount = 1;

	int NextPlayerX = 0;
	int NextPlayerY = 0;

	int NextMonsterX = 0;
	int NextMonsterY = 0;

	int Key = 0;

	//Declare
	//선언만 먼저해줌
	//Alt+Enter
	void Input();
	void Tick();
	void Render();

	bool Battle();


	int main(int argc, char* argv[])
	{
		//PlayerInfo.X = 1;
		//PlayerInfo.Y = 1;
		//PlayerInfo.Shape = 'P';

		while (bRunning)
		{
			Input();
			Tick();
			Render();
		}

		return 0;
	}


	//Implementation,Define
	void Input()
	{
		Key = 0;

		if (_kbhit())
		{
			Key = _getch();

			Key = tolower(Key);
		}
	}

	void Tick()
	{
		int NextPlayerX = PlayerInfo.Location.X;
		int NextPlayerY = PlayerInfo.Location.Y;

		int NextMonsterX = MonsterInfo.Location.X;
		int NextMonsterY = MonsterInfo.Location.Y;

		if(Key == 'w')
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


		if (MonsterTickCount % MonsterExcuteMoveTick == 0)
		{
			MonsterTickCount = 0;
			int Direction = rand() % 4; // 0 ~ 3

			if (Direction == 0)
			{
				NextMonsterY--;
			}
			else if (Direction == 1)
			{
				NextMonsterY++;
			}
			else if (Direction == 2)
			{
				NextMonsterX--;
			}
			else if (Direction == 3)
			{
				NextMonsterX++;
			}
		}

		//Predict
		if (0 == Map[NextPlayerY][NextPlayerX])
		{
			PlayerInfo.Location.X = NextPlayerX;
			PlayerInfo.Location.Y = NextPlayerY;
		}

		if (0 == Map[NextMonsterY][NextMonsterX])
		{
			MonsterInfo.Location.X = NextMonsterX;
			MonsterInfo.Location.Y = NextMonsterY;
		}

		//충돌 판정
		if (MonsterInfo.Location.X == PlayerInfo.Location.X
			&& MonsterInfo.Location.Y == PlayerInfo.Location.Y)
		{
			//Battle
			//bRunning = false;

			if (Battle())
			{
				MonsterInfo.HP = 50;
				MonsterInfo.Location.X = rand() % 8 + 1;
				MonsterInfo.Location.Y = rand() % 8 + 1;
			}
			else
			{
				bRunning = false;
			}
		}

		MonsterTickCount++;
	}

	void Render()
	{
		//Render
		system("cls");
		for (int Y = 0; Y < MAX_Y_SIZE; ++Y)
		{
			for (int X = 0; X < MAX_X_SIZE; ++X)
			{
				if (PlayerInfo.Location.X == X
					&& PlayerInfo.Location.Y == Y)
				{
					cout << PlayerInfo.Shape << " ";
				}
				else if (MonsterInfo.Location.X == X
					&& MonsterInfo.Location.Y == Y)
				{
					cout << MonsterInfo.Shape << " ";
				}
				else
				{
					cout << MapData[Map[Y][X]] << " ";
				}
			}
			cout << endl;
		}
	}

	bool Battle()
	{
		srand((unsigned int)time(nullptr));

		int Type = 0;
		while (PlayerInfo.HP > 0 && MonsterInfo.HP > 0)
		{
			cout << "PlayerHP는 " << PlayerInfo.HP << "입니다" << endl;
			cout << "MonsterHP는 " << MonsterInfo.HP << "입니다" << endl;

			cout << "1: 공격, 2: 방어" << endl;

			cin >> Type;

			PlayerInfo.Percent = (float)(rand() % 100 + 1) / 100.0f;
			MonsterInfo.Percent = (float)(rand() % 100 + 1) / 100.0f;

			if (Type == 1)
			{
				PlayerInfo.HP -= MonsterInfo.Attack * MonsterInfo.Percent;
				MonsterInfo.HP -= PlayerInfo.Attack * PlayerInfo.Percent;
			}
			else if (Type == 2)
			{
				PlayerInfo.HP -= MonsterInfo.Defence * MonsterInfo.Percent;
				MonsterInfo.HP -= PlayerInfo.Defence * PlayerInfo.Percent;
			}
			else
			{
				cout << "다시" << endl;
			}

		}

		PlayerInfo.HP = PlayerInfo.HP > 0 ? PlayerInfo.HP : 0;
		MonsterInfo.HP = MonsterInfo.HP > 0 ? MonsterInfo.HP : 0;

		cout << "PlayerHP는 " << PlayerInfo.HP << "입니다" << endl;
		cout << "MonsterHP는 " << MonsterInfo.HP << "입니다" << endl;

		if (PlayerInfo.HP == 0 && MonsterInfo.HP == 0) {
			cout << "Draw" << endl;
			return false;
		}
		else if (MonsterInfo.HP == 0) {
			cout << "Win" << endl;
			return true;
		}
		else {
			cout << "Lose" << endl;
			return false;
		}

		return false;
	}
*/

/* 구조체 구현
	#include <iostream>
	#include <conio.h>

	using namespace std;

	#define MAX_Y_SIZE		10
	#define MAX_X_SIZE		10

	//전역변수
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

	//C++ compiler라서 지원됨.
	struct FVector2D
	{
		int X;
		int Y;
	};

	//c style struct 선언
	typedef struct _CharacterInfo {
		FVector2D Location;
		char Shape;
	}FCharacterInfo;

	FCharacterInfo PlayerInfo { 1, 1, 'P'}; //초기화 //main에서 해도 됨
	FCharacterInfo MonsterInfo { 8, 8, 'M'};

	//PlayerInfo
	//int PlayerX = 1;
	//int PlayerY = 1;
	//char PlayerShape = 'P';
	//
	//MonsterInfo
	//int MonsterX = 8;
	//int MonsterY = 8;
	//char MonsterShape = 'M';

	int MonsterExcuteMoveTick = 10;
	int MonsterTickCount = 1;

	int NextPlayerX = 0;
	int NextPlayerY = 0;

	int NextMonsterX = 0;
	int NextMonsterY = 0;

	int Key = 0;

	// srand(unsigned int(time(nullptr)));

	//Declare
	//선언만 먼저해줌
	//Alt+Enter
	void Input();
	void Tick();
	void Render();


	int main(int argc, char* argv[])
	{
		//PlayerInfo.X = 1;
		//PlayerInfo.Y = 1;
		//PlayerInfo.Shape = 'P';

		while (bRunning)
		{
			Input();
			Tick();
			Render();
		}

		return 0;
	}


	//Implementation,Define
	void Input()
	{
		Key = 0;

		if (_kbhit())
		{
			Key = _getch();

			Key = tolower(Key);
		}
	}

	void Tick()
	{
		int NextPlayerX = PlayerInfo.Location.X;
		int NextPlayerY = PlayerInfo.Location.Y;

		int NextMonsterX = MonsterInfo.Location.X;
		int NextMonsterY = MonsterInfo.Location.Y;

		if(Key == 'w')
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


		if (MonsterTickCount % MonsterExcuteMoveTick == 0)
		{
			MonsterTickCount = 0;
			int Direction = rand() % 4; // 0 ~ 3

			if (Direction == 0)
			{
				NextMonsterY--;
			}
			else if (Direction == 1)
			{
				NextMonsterY++;
			}
			else if (Direction == 2)
			{
				NextMonsterX--;
			}
			else if (Direction == 3)
			{
				NextMonsterX++;
			}
		}

		//Predict
		if (0 == Map[NextPlayerY][NextPlayerX])
		{
			PlayerInfo.Location.X = NextPlayerX;
			PlayerInfo.Location.Y = NextPlayerY;
		}

		if (0 == Map[NextMonsterY][NextMonsterX])
		{
			MonsterInfo.Location.X = NextMonsterX;
			MonsterInfo.Location.Y = NextMonsterY;
		}

		//충돌 판정
		if (MonsterInfo.Location.X == PlayerInfo.Location.X
			&& MonsterInfo.Location.Y == PlayerInfo.Location.Y)
		{
			//Battle
			bRunning = false;
		}

		MonsterTickCount++;
	}

	void Render()
	{
		//Render
		system("cls");
		for (int Y = 0; Y < MAX_Y_SIZE; ++Y)
		{
			for (int X = 0; X < MAX_X_SIZE; ++X)
			{
				if (PlayerInfo.Location.X == X
					&& PlayerInfo.Location.Y == Y)
				{
					cout << PlayerInfo.Shape << " ";
				}
				else if (MonsterInfo.Location.X == X
					&& MonsterInfo.Location.Y == Y)
				{
					cout << MonsterInfo.Shape << " ";
				}
				else
				{
					cout << MapData[Map[Y][X]] << " ";
				}
			}
			cout << endl;
		}
	}
*/

/* 함수 생성
	#include <iostream>
	#include <conio.h>

	using namespace std;

	#define MAX_Y_SIZE		10
	#define MAX_X_SIZE		10

	//전역변수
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

	//PlayerInfo
	int PlayerX = 1;
	int PlayerY = 1;
	char PlayerShape = 'P';

	int MonsterX = 8;
	int MonsterY = 8;
	char MonsterShape = 'M';

	int MonsterExcuteMoveTick = 10;
	int MonsterTickCount = 1;

	int NextPlayerX = PlayerX;
	int NextPlayerY = PlayerY;

	int NextMonsterX = MonsterX;
	int NextMonsterY = MonsterY;

	// srand(unsigned int(time(nullptr)));

	//Declare
	//선언만 먼저해줌
	//Alt+Enter
	void Input();
	void Tick();
	void Render();


	int main(int argc, char* argv[])
	{
		while (bRunning)
		{
			Input();
			Tick();
			Render();
		}

		return 0;
	}


	//Implementation,Define
	void Input()
	{
		int Key = 0;

		if (_kbhit())
		{
			Key = _getch();

			Key = tolower(Key);
		}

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
	}

	void Tick()
	{
		if (MonsterTickCount % MonsterExcuteMoveTick == 0)
		{
			MonsterTickCount = 0;
			int Direction = rand() % 4; // 0 ~ 3

			if (Direction == 0)
			{
				NextMonsterY--;
			}
			else if (Direction == 1)
			{
				NextMonsterY++;
			}
			else if (Direction == 2)
			{
				NextMonsterX--;
			}
			else if (Direction == 3)
			{
				NextMonsterX++;
			}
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

		//충돌 판정
		if (MonsterX == PlayerX && MonsterY == PlayerY)
		{
			//Battle
			//죽던가?
			bRunning = false;
		}

		MonsterTickCount++;
	}

	void Render()
	{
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
*/

/*
* 함수로 만들기 전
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

		//M
		char MapData[10] = { ' ', '#', };

		bool bRunning = true;

		int PlayerX = 1;
		int PlayerY = 1;
		char PlayerShape = 'P';

		int MonsterX = 8;
		int MonsterY = 8;
		char MonsterShape = 'M';

		int MonsterExcuteMoveTick = 10;
		int MonsterTickCount = 1;

		while (bRunning)
		{
			//Input
			int Key = 0;
			int NextPlayerX = PlayerX;
			int NextPlayerY = PlayerY;
			int NextMonsterX = MonsterX;
			int NextMonsterY = MonsterY;

			if (_kbhit())
			{
				Key = _getch();
				//Tick
				Key = tolower(Key);
			}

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

			if (MonsterTickCount % MonsterExcuteMoveTick == 0)
			{
				MonsterTickCount = 0;
				int Direction = rand() % 4; // 0 ~ 3

				if (Direction == 0)
				{
					NextMonsterY--;
				}
				else if (Direction == 1)
				{
					NextMonsterY++;
				}
				else if (Direction == 2)
				{
					NextMonsterX--;
				}
				else if (Direction == 3)
				{
					NextMonsterX++;
				}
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

			//충돌판정
			if (MonsterX == PlayerX && MonsterY == PlayerY)
			{
				bRunning = false;
			}

			MonsterTickCount++;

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

*/
	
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

