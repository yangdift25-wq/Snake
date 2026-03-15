#define _CRT_SECURE_NO_WARNINGS
#include "snake.h"

// 设置光标位置
void SetPos(short x, short y)
{
	HANDLE houtput = GetStdHandle(STD_OUTPUT_HANDLE);
	COORD pos = { x, y };
	SetConsoleCursorPosition(houtput, pos);
}

// 欢迎界面
void WelcomeToGame()
{
	SetPos(34, 12);
	wprintf(L"欢迎来到贪吃蛇小游戏 ╰(*°▽°*)╯");

	SetPos(28, 14);
	wprintf(L"使用 W S A D 控制方向，J 加速，K 减速");

	SetPos(32, 16);
	wprintf(L"按 空格 暂停，按 ESC 退出游戏");

	SetPos(38, 20);
	system("pause");
	system("cls");
}

// 创建地图
void CreateMap()
{
	// 上边界
	for (int i = 0; i < 29; i++)
	{
		SetPos(i * 2, 0);
		wprintf(L"%lc", wall);
	}

	// 下边界
	for (int i = 0; i < 29; i++)
	{
		SetPos(i * 2, 26);
		wprintf(L"%lc", wall);
	}

	// 左边界
	for (int i = 1; i <= 25; i++)
	{
		SetPos(0, i);
		wprintf(L"%lc", wall);
	}

	// 右边界
	for (int i = 1; i <= 25; i++)
	{
		SetPos(56, i);
		wprintf(L"%lc", wall);
	}
}

// 初始化蛇
void InitSnake(pSnake ps)
{
	pSnakeNode cur = NULL;

	for (int i = 0; i < 5; i++)
	{
		cur = (pSnakeNode)malloc(sizeof(SnakeNode));
		if (cur == NULL)
		{
			perror("InitSnake()::malloc()");
			return;
		}

		cur->x = POS_X + 2 * i;
		cur->y = POS_Y;
		cur->next = NULL;

		// 头插
		if (ps->_pSnake == NULL)
		{
			ps->_pSnake = cur;
		}
		else
		{
			cur->next = ps->_pSnake;
			ps->_pSnake = cur;
		}
	}

	// 打印蛇
	cur = ps->_pSnake;
	while (cur)
	{
		SetPos(cur->x, cur->y);
		wprintf(L"%lc", BODY);
		cur = cur->next;
	}

	// 初始化属性
	ps->_dir = RIGHT;
	ps->_score = 0;
	ps->_food_weight = 10;
	ps->_sleep_time = 200;
	ps->_status = OK;
}

// 创建食物
void CreateFood(pSnake ps)
{
	int x = 0;
	int y = 0;

again:
	do
	{
		x = rand() % 53 + 2;   // 2~54
		y = rand() % 25 + 1;   // 1~25
	} while (x % 2 != 0);

	// 不能和蛇身重合
	pSnakeNode cur = ps->_pSnake;
	while (cur)
	{
		if (x == cur->x && y == cur->y)
		{
			goto again;
		}
		cur = cur->next;
	}

	pSnakeNode pFood = (pSnakeNode)malloc(sizeof(SnakeNode));
	if (pFood == NULL)
	{
		perror("CreateFood()::malloc()");
		return;
	}

	pFood->x = x;
	pFood->y = y;
	pFood->next = NULL;

	SetPos(x, y);
	wprintf(L"%lc", FOOD);

	ps->_pFood = pFood;
}

// 游戏开始
void GameStart(pSnake ps)
{
	system("mode con cols=100 lines=30");
	system("title 贪吃蛇");

	// 隐藏光标
	HANDLE houtput = GetStdHandle(STD_OUTPUT_HANDLE);
	CONSOLE_CURSOR_INFO cursorInfo;
	GetConsoleCursorInfo(houtput, &cursorInfo);
	cursorInfo.bVisible = false;
	SetConsoleCursorInfo(houtput, &cursorInfo);

	WelcomeToGame();
	CreateMap();
	InitSnake(ps);
	CreateFood(ps);
}

// 帮助信息
void PrintHelpInfo()
{
	SetPos(64, 10);
	wprintf(L"规则：不能撞墙，不能咬到自己");
	SetPos(64, 11);
	wprintf(L"控制：W S A D");
	SetPos(64, 12);
	wprintf(L"加速：J   减速：K");
	SetPos(64, 13);
	wprintf(L"暂停：空格");
	SetPos(64, 14);
	wprintf(L"退出：ESC");
	SetPos(64, 16);
	wprintf(L"@ Y X K 制作");
}

#define KEY_PRESS(vk) ((GetAsyncKeyState(vk) & 1) ? 1 : 0)

// 暂停
void Pause()
{
	SetPos(64, 22);
	printf("游戏暂停中，按空格继续...");

	while (1)
	{
		Sleep(200);
		if (KEY_PRESS(VK_SPACE))
		{
			SetPos(64, 22);
			printf("                        ");
			break;
		}
	}
}

// 判断下一格是否是食物
int NextIsFood(pSnakeNode psn, pSnake ps)
{
	return (psn->x == ps->_pFood->x) && (psn->y == ps->_pFood->y);
}

// 吃食物
void EatFood(pSnakeNode psn, pSnake ps)
{
	psn->next = ps->_pSnake;
	ps->_pSnake = psn;

	pSnakeNode cur = ps->_pSnake;
	while (cur)
	{
		SetPos(cur->x, cur->y);
		wprintf(L"%lc", BODY);
		cur = cur->next;
	}

	ps->_score += ps->_food_weight;

	free(ps->_pFood);
	ps->_pFood = NULL;
	CreateFood(ps);
}

// 不吃食物
void NoFood(pSnakeNode psn, pSnake ps)
{
	psn->next = ps->_pSnake;
	ps->_pSnake = psn;

	pSnakeNode cur = ps->_pSnake;
	while (cur->next && cur->next->next)
	{
		SetPos(cur->x, cur->y);
		wprintf(L"%lc", BODY);
		cur = cur->next;
	}

	if (cur->next)
	{
		SetPos(cur->next->x, cur->next->y);
		wprintf(L" ");

		free(cur->next);
		cur->next = NULL;
	}
}

// 撞墙检测
int KillByWall(pSnake ps)
{
	if (ps->_pSnake->x == 0 ||
		ps->_pSnake->x == 56 ||
		ps->_pSnake->y == 0 ||
		ps->_pSnake->y == 26)
	{
		ps->_status = KILL_BY_WALL;
		return 1;
	}
	return 0;
}

// 撞自己检测
int KillBySelf(pSnake ps)
{
	pSnakeNode cur = ps->_pSnake->next;
	while (cur)
	{
		if (ps->_pSnake->x == cur->x &&
			ps->_pSnake->y == cur->y)
		{
			ps->_status = KILL_BY_SELF;
			return 1;
		}
		cur = cur->next;
	}
	return 0;
}

// 蛇移动
void SnakeMove(pSnake ps)
{
	pSnakeNode pNextNode = (pSnakeNode)malloc(sizeof(SnakeNode));
	if (pNextNode == NULL)
	{
		perror("SnakeMove()::malloc()");
		return;
	}

	switch (ps->_dir)
	{
	case UP:
		pNextNode->x = ps->_pSnake->x;
		pNextNode->y = ps->_pSnake->y - 1;
		break;
	case DOWN:
		pNextNode->x = ps->_pSnake->x;
		pNextNode->y = ps->_pSnake->y + 1;
		break;
	case LEFT:
		pNextNode->x = ps->_pSnake->x - 2;
		pNextNode->y = ps->_pSnake->y;
		break;
	case RIGHT:
		pNextNode->x = ps->_pSnake->x + 2;
		pNextNode->y = ps->_pSnake->y;
		break;
	default:
		break;
	}
	pNextNode->next = NULL;

	if (NextIsFood(pNextNode, ps))
	{
		EatFood(pNextNode, ps);
	}
	else
	{
		NoFood(pNextNode, ps);
	}

	KillByWall(ps);
	KillBySelf(ps);
}

// 游戏运行
void GameRun(pSnake ps)
{
	PrintHelpInfo();

	do
	{
		SetPos(64, 18);
		printf("总分数：%d   ", ps->_score);

		SetPos(64, 19);
		printf("当前食物分数：%d   ", ps->_food_weight);

		if ((KEY_PRESS('W') || KEY_PRESS('w')) && ps->_dir != DOWN)
		{
			ps->_dir = UP;
		}
		else if ((KEY_PRESS('S') || KEY_PRESS('s')) && ps->_dir != UP)
		{
			ps->_dir = DOWN;
		}
		else if ((KEY_PRESS('A') || KEY_PRESS('a')) && ps->_dir != RIGHT)
		{
			ps->_dir = LEFT;
		}
		else if ((KEY_PRESS('D') || KEY_PRESS('d')) && ps->_dir != LEFT)
		{
			ps->_dir = RIGHT;
		}
		else if (KEY_PRESS(VK_SPACE))
		{
			Pause();
		}
		else if (KEY_PRESS(VK_ESCAPE))
		{
			ps->_status = END_NORMAL;
		}
		else if (KEY_PRESS('J') || KEY_PRESS('j'))
		{
			if (ps->_sleep_time > 80)
			{
				ps->_sleep_time -= 30;
				ps->_food_weight += 2;
			}
		}
		else if (KEY_PRESS('K') || KEY_PRESS('k'))
		{
			if (ps->_food_weight > 2)
			{
				ps->_sleep_time += 30;
				ps->_food_weight -= 2;
			}
		}

		SnakeMove(ps);
		Sleep(ps->_sleep_time);

	} while (ps->_status == OK);
}

// 游戏结束
void GameEnd(pSnake ps)
{
	pSnakeNode cur = ps->_pSnake;

	SetPos(24, 12);
	switch (ps->_status)
	{
	case END_NORMAL:
		printf("您主动退出游戏\n");
		break;
	case KILL_BY_SELF:
		printf("您撞到自己了，游戏结束！\n");
		break;
	case KILL_BY_WALL:
		printf("您撞墙了，游戏结束！\n");
		break;
	default:
		break;
	}

	// 释放蛇身
	while (cur)
	{
		pSnakeNode del = cur;
		cur = cur->next;
		free(del);
	}

	// 释放食物
	if (ps->_pFood)
	{
		free(ps->_pFood);
		ps->_pFood = NULL;
	}

	SetPos(24, 14);
	system("pause");
}
