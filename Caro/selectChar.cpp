#include "utility.h"
using namespace std;
void veChar() {
	drawPixel("robot1.txt", 3, 2);
	drawPixel("robot2.txt", 31, 2);
	drawPixel("robot3.txt", 63, 2);
	drawPixel("robot4.txt", 88, 1);
	drawPixel("robot5.txt", 3, 15);
	drawPixel("robot6.txt", 33, 16);
	drawPixel("robot7.txt", 63, 16);
	drawPixel("robot8.txt", 91, 16);
}
void vehopDen(int k) {
	setColor(0, 15);
	if (k == 1) {
		drawBlocktrang(0, 1, 28, 13);
	}
	else if (k == 2) {
		drawBlocktrang(29, 1, 28, 13);
	}
	else if (k == 3) {
		drawBlocktrang(58, 1, 28, 13);
	}
	else if (k == 4) {
		drawBlocktrang(87, 0, 28, 15);
	}
	else if (k == 5) {
		drawBlocktrang(0, 14, 28, 14);
	}
	else if (k == 6) {
		drawBlocktrang(29, 14, 28, 14);
	}
	else if (k == 7) {
		drawBlocktrang(58, 14, 28, 14);
	}
	else if (k == 8) {
		drawBlocktrang(87, 14, 28, 14);
	}
	setColor(0, 15);
}
void vehopXanhDo(int k, int color) {
	setColor(color, 15);
	if (k == 1) {
		drawBlock(0, 1, 28, 13);
	}
	else if (k == 2) {
		drawBlock(29, 1, 28, 13);
	}
	else if (k == 3) {
		drawBlock(58, 1, 28, 13);
	}
	else if (k == 4) {
		drawBlock(87, 0, 28, 15);
	}
	else if (k == 5) {
		drawBlock(0, 14, 28, 14);
	}
	else if (k == 6) {
		drawBlock(29, 14, 28, 14);
	}
	else if (k == 7) {
		drawBlock(58, 14, 28, 14);
	}
	else if (k == 8) {
		drawBlock(87, 14, 28, 14);
	}
	setColor(0, 15);
}
pair<string, string> getChar() {
	ShowCur(0);
	veChar();
	string s1, s2;
	bool key = true;
	int i = 1;
	int lenh = 0;
	while (true) {
		if (key) {
			vehopXanhDo(i, 4);
		}
		else {
			vehopXanhDo(i, 1);
		}
		lenh = tolower(_getch());
		playSound();
		if (lenh == 'w' && i>=5) {
			vehopDen(i);
			i -= 4;
		}
		else if (lenh == 's' && i<=4) {
			vehopDen(i);
			i += 4;
		}
		else if (lenh == 'd' && i < 8) {
			vehopDen(i);
			i++;
		}
		else if (lenh == 'a' && i > 1) {
			vehopDen(i);
			i--;
		}
		else if (lenh == 13){
			if (key) {
				s1 = "robot" + to_string(i) + ".txt";
				key = false;
			}
			else {
				s2 = "robot" + to_string(i) + ".txt";
				break;
			}
		}
		//cout << "robot" + to_string(i) + ".txt" << endl;
	}
	ShowCur(1);
	return { s1, s2 };
}
