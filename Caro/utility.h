#pragma once
#include <iostream>
#include <stdio.h>
#include <atomic>
#include <windows.h>
#include <conio.h>
#include <iomanip>
#include <cmath>
#include <fstream>
#include <string>
#include <sstream>
#include <thread>
#include <chrono>  
#include <vector>
#include <utility>
#include <algorithm>
#include <mmsystem.h>
#include "about.h"
#include "effectWin.h"
#include "help.h"
#include "ingame.h"
#include "loadVer2.h"
#include "menu.h"
#include "option.h"
#include "selectChar.h"
#include "setting.h"
using namespace std;

extern int amluong;
extern bool isplaying;
void FixConsoleWindow();

int inputKey();

void ShowCur(bool CursorVisibility);

int whereX();
int whereY();
void playSound();
int getConsoleWidth();

void GotoXY(int x, int y);
void gotoXY(int x, int y);

void setColor(int, int);
void setConsoleBackgroundColor(int textColor, int backgroundColor);
void setColor(WORD color);
void textcolor(int x);
void setColorbg(int color);

void drawPixel(ifstream& fi, int baesX, int baseY);
void drawPixel(const string& s, int baseX, int baseY);
void drawBlock(int x, int y, int w, int h);
void drawBlocktrang(int x, int y, int w, int h);
void printCentered(string text);

void MoveUp();
void MoveDown();
void MoveLeft();
void MoveRight();

void blinkAndWaitForKey(const string& text, int x, int y, int textColor, int bgColor);
void setColorRGB(int textR, int textG, int textB, int bgR, int bgG, int bgB);
void setColorRGBdefault();
void drawPixelver2(ifstream& fi, int baseX, int baseY);
void drawPixelver2(const string& s, int baseX, int baseY);
