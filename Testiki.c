#define _CRT_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <conio.h>
#include <stdbool.h>
#include <windows.h>

int x, y;
int height = 20;
int width = 60;
int Xfruit, Yfruit;
bool is_eat = false;
int xbody[100];
int ybody[100];
int body = 0;

void firstplace() {
	x = width / 2;
	y = height / 2;
}

void pole() {
	system("cls");
	for (int i = 0; i < width; i++) {
		printf("-");
	}
	printf("\n");
	for (int i = 1; i < height; i++) {
		printf("|");
		for (int j = 0; j < width-2; j++) {
			int flag = 1;
			if (Xfruit == j && Yfruit == i) {
				printf("@");
				continue;
			}
			else if (x == j && y == i) {
				printf("O");
				continue;
			}
			else {
				for (int k = 0; k < body; k++) {
					if (xbody[k] == j && ybody[k] == i) {
						printf("o");
						flag = 0;
					}
					if (flag == 0) break;
				}
			}
			if(flag == 1){
				printf(" ");

			}
		}
		printf("|\n");
	}
	for (int i = 0; i < width; i++) {
		printf("-");
	}
}

void fruit() {
	Xfruit = 1 + rand() % (width - 3);
	Yfruit = 1 + rand() % (height - 1);
}

void xod(char* key, int*game) {
	int xdo = xbody[0];
	int ydo = ybody[0];
	int xposle, yposle;
	xbody[0] = x;
	ybody[0] = y;
	for (int i = 1; i < body; i++) {
		xposle = xbody[i];
		yposle = ybody[i];
		xbody[i] = xdo;
		ybody[i] = ydo;
		xdo = xposle;
		ydo = yposle;
	}
	if (_kbhit() != 0) {
		*key = _getch();
		switch (*key) {
			case 'W': y--; break;
			case 'w': y--; break;
			case 'D': x++; break;
			case 'd': x++; break;
			case 'S': y++; break;
			case 's': y++; break;
			case 'A': x--; break;
			case 'a': x--; break;
			default: break;
		}
	}
	else {
		switch (*key) {
		case 'W': y--; break;
		case 'w': y--; break;
		case 'D': x++; break;
		case 'd': x++; break;
		case 'S': y++; break;
		case 's': y++; break;
		case 'A': x--; break;
		case 'a': x--; break;
		default: break;
		}
	}
	if (x == Xfruit && y == Yfruit) {
		fruit();
		body++;
		xbody[body] = x;
		ybody[body] = y;
	}
	if (x < 0 || x >= width - 2 || y <= 0 || y >= height)
		*game = 0;
	for (int i = 0; i < body; i++) {
		if (xbody[i] == x && ybody[i] == y)
			*game = 0;
	}
}

int main() {
	srand(time(0));
	char key = 'W';
	int game = 1;
	firstplace();
	fruit();
	while (1) {
		pole();
		xod(&key, &game);
		if (game == 0) break;
		Sleep(100);
	}
	return 0;
}