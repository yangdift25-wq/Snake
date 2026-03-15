#pragma once
#include <windows.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>
#include <time.h>

#define POS_X 24
#define POS_Y 5

#define wall L'□'
#define FOOD L'▲'
#define BODY L'●'

// 蛇的方向
enum DIRECTION
{
	UP = 1,
	DOWN,
	LEFT,
	RIGHT
};

// 蛇的状态
enum GAME_STATUS
{
	OK,             // 正常
	KILL_BY_WALL,   // 撞墙
	KILL_BY_SELF,   // 撞到自己
	END_NORMAL      // 正常退出
};

// 蛇身节点类型
typedef struct SnakeNode
{
	int x;
	int y;
	struct SnakeNode* next;
} SnakeNode;

typedef struct SnakeNode* pSnakeNode;

// 贪吃蛇
typedef struct Snake
{
	pSnakeNode _pSnake;        // 蛇头
	pSnakeNode _pFood;         // 食物
	enum DIRECTION _dir;       // 方向
	enum GAME_STATUS _status;  // 状态
	int _food_weight;          // 当前食物分值
	int _score;                // 总分
	int _sleep_time;           // 速度控制
} Snake, * pSnake;

// 函数声明
void GameStart(pSnake ps);
void GameRun(pSnake ps);
void GameEnd(pSnake ps);

void SetPos(short x, short y);
void WelcomeToGame();
void PrintHelpInfo();
void CreateMap();
void InitSnake(pSnake ps);
void CreateFood(pSnake ps);
void Pause();

int NextIsFood(pSnakeNode psn, pSnake ps);
void EatFood(pSnakeNode psn, pSnake ps);
void NoFood(pSnakeNode psn, pSnake ps);

int KillByWall(pSnake ps);
int KillBySelf(pSnake ps);
void SnakeMove(pSnake ps);
