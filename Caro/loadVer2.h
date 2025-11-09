#pragma once
#include "utility.h"
#include "ingame.h"
using namespace std;

extern string nameDisplayInBox[9]; // Hàm lưu trạng thái game vào file
void saveGame(int cnto, int cntx, int cntwinx, int cntwino, bool _TURN, _POINT _A[BOARD_SIZE][BOARD_SIZE], int time, pair<string, string> nhanvat, bool key);
void drawRedBox(int i);
void drawBlackBox(int i);
pair<int, string> getNameFile();
void drawLoad();
void showEnterBox();
void loadnameFile();
void savenameFie();