#pragma once
#include "utility.h"

using namespace std;

#define KEY_NONE -1

void box(int x, int y, int w, int h, int t_color, int b_color, const string& nd);
void n_box(int x, int y, int w, int h, int t_color, int b_color, int sl);
void menu(int kk);
void thanh_sang(int x, int y, int w, int h, int t_color, int b_color, string nd);
void menu_tinh(int c);
void doc(ifstream& in, int a[][200], int n, int m);
void an_ve(int x,int y,ifstream & in);
void ShowBlinkingCursor(bool isVisible);
void option();
void HELP();
void an_ve(int x, int y, ifstream& in);