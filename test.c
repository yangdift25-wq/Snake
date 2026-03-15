#define _CRT_SECURE_NO_WARNINGS

#include <locale.h>
#include "snake.h"

void test()
{
	Snake snake = { 0 };

	GameStart(&snake);
	GameRun(&snake);
	GameEnd(&snake);
}

int main()
{
	setlocale(LC_ALL, "");
	srand((unsigned int)time(NULL));

	test();

	return 0;
}