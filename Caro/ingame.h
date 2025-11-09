#pragma once
#include "utility.h"

#define BOARD_SIZE 12 // Kích thước của bảng caro
#define LEFT 3       // Tọa độ x bắt đầu
#define TOP 2        // Tọa độ y bắt đầu

// Cấu trúc để đại diện cho từng điểm trên bảng caro
struct _POINT {
    int x, y, c;  // x, y là tọa độ, c đại diện cho dấu (X, O hoặc ô trống)
};

// Biến toàn cục
extern _POINT _A[BOARD_SIZE][BOARD_SIZE]; // Mảng lưu trữ các điểm trên bảng
extern bool _TURN;                        // Biến đánh dấu lượt chơi: true là người chơi 1 (X), false là người chơi 2 (O)
extern int _COMMAND;                      // Lệnh người chơi nhập
extern int _X, _Y;                        // Tọa độ hiện tại của con trỏ
extern int Areyousureyounew;

void ResetData();
void DrawBoard(int pSize);
void displayBoardName(const string& name);
void veSo(int pos, int k);
void StartGame(const string& name, pair<string, string> nhanvat);
void ExitGame();
int CheckBoard(int pX, int pY);
bool CheckWin(int player, vector<pair<int, int>>& winningCoords);
bool CheckFull();
void BlinkWinningLine(const vector<pair<int, int>>& winningCoords, int player);
void GameLoop(const string name, int a, pair<string, string> nhanvat);
int CheckWinBot(int player);
vector<pair<int, int>> getPotentialMoves();
int evaluateMove(int x, int y);
int evaluateLine(int x, int y, int dx, int dy);
int evaluate();
int minimax(int depth, bool isMaximizer, int alpha, int beta);
pair<int, int> findBestMove();
void GameLoopBot(const string name, int a, pair<string, string> nhanvat);