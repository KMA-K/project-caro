#include "utility.h"
using namespace std;

bool isplaying = true;
int amluong = 333;
void playSound() {
	if (!isplaying) {
		// Dừng âm thanh đang phát
		PlaySound(NULL, 0, SND_PURGE);
		return;
	}

	// Phát âm thanh mới
	PlaySound(TEXT("move (1).wav"), NULL, SND_FILENAME | SND_ASYNC);
}

void FixConsoleWindow() {
    HWND consoleWindow = GetConsoleWindow();
    LONG style = GetWindowLong(consoleWindow, GWL_STYLE);
    style = style & ~(WS_MAXIMIZEBOX) & ~(WS_THICKFRAME);
    SetWindowLong(consoleWindow, GWL_STYLE, style);
}// Để cố định console

int inputKey()

{

	if (_kbhit()) //true

	{

		int key = _getch();


		if (key == 224)

		{

			key = _getch();

			return key + 1000;

		}


		return key;

	}

	else

	{

		return KEY_NONE;

	}

	return KEY_NONE;

}

void ShowCur(bool CursorVisibility)
{
	HANDLE handle = GetStdHandle(STD_OUTPUT_HANDLE);

	CONSOLE_CURSOR_INFO cursor = { 1, CursorVisibility };

	SetConsoleCursorInfo(handle, &cursor);

}

int whereX()

{

	CONSOLE_SCREEN_BUFFER_INFO csbi;

	if (GetConsoleScreenBufferInfo(GetStdHandle(STD_OUTPUT_HANDLE), &csbi))

		return csbi.dwCursorPosition.X;

	return -1;

}
int whereY()
{
	CONSOLE_SCREEN_BUFFER_INFO csbi;

	if (GetConsoleScreenBufferInfo(GetStdHandle(STD_OUTPUT_HANDLE), &csbi))

		return csbi.dwCursorPosition.Y;

	return -1;
}

int getConsoleWidth() {
	CONSOLE_SCREEN_BUFFER_INFO csbi;
	int width;
	GetConsoleScreenBufferInfo(GetStdHandle(STD_OUTPUT_HANDLE), &csbi);
	width = csbi.srWindow.Right - csbi.srWindow.Left + 1;
	return width;
}

void GotoXY(int x, int y) {
    COORD coord;
    coord.X = x;
    coord.Y = y;
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), coord);
}// Di chuyển tới tọa độ trên màn hình console
void gotoXY(int x, int y)

{

	HANDLE hConsoleOutput;

	COORD Cursor_an_Pos = { x, y };

	hConsoleOutput = GetStdHandle(STD_OUTPUT_HANDLE);

	SetConsoleCursorPosition(hConsoleOutput, Cursor_an_Pos);

}

void setColor(int textColor, int backgroundColor) {
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    int colorCode = textColor + (backgroundColor * 16);
    SetConsoleTextAttribute(hConsole, colorCode);
}
void setColor(WORD color)

{

	HANDLE hConsoleOutput;

	hConsoleOutput = GetStdHandle(STD_OUTPUT_HANDLE);


	CONSOLE_SCREEN_BUFFER_INFO screen_buffer_info;

	GetConsoleScreenBufferInfo(hConsoleOutput, &screen_buffer_info);


	WORD wAttributes = screen_buffer_info.wAttributes;

	color &= 0x000f;

	wAttributes &= 0xfff0;

	wAttributes |= color;


	SetConsoleTextAttribute(hConsoleOutput, wAttributes);

}
void textcolor(int x)

{

	HANDLE mau;

	mau = GetStdHandle(STD_OUTPUT_HANDLE);

	SetConsoleTextAttribute(mau, x);

}
void setConsoleBackgroundColor(int textColor, int backgroundColor) {
	HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);

	int colorCode = textColor + (backgroundColor * 16);

	CONSOLE_SCREEN_BUFFER_INFO csbi;
	GetConsoleScreenBufferInfo(hConsole, &csbi);

	DWORD consoleSize = csbi.dwSize.X * csbi.dwSize.Y;

	DWORD charsWritten;
	FillConsoleOutputAttribute(hConsole, colorCode, consoleSize, { 0, 0 }, &charsWritten);

	FillConsoleOutputCharacter(hConsole, ' ', consoleSize, { 0, 0 }, &charsWritten);

	SetConsoleCursorPosition(hConsole, { 0, 0 });
}
void setColorbg(int color) {
	if (color < 0 || color > 15) {
		return; // Kiểm tra mã màu hợp lệ (0 - 15)
	}

	// Lấy handle của console
	HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);

	// Lấy thông tin hiện tại của console
	CONSOLE_SCREEN_BUFFER_INFO consoleInfo;
	GetConsoleScreenBufferInfo(hConsole, &consoleInfo);

	// Tách màu nền hiện tại (chỉ giữ lại màu chữ)
	int textColor = consoleInfo.wAttributes & 0x0F;

	// Đặt lại màu nền (0xF0) và giữ lại màu chữ hiện tại
	SetConsoleTextAttribute(hConsole, textColor | (color << 4));
}

void drawPixel(ifstream& fi, int baseX, int baseY) {
	string s;
	string s1;
	int k, l;
	int x;
	int y;
	while (getline(fi, s)) {
		if (getline(fi, s1)) {
			x = baseX;
			y = baseY;
			stringstream ss(s);
			stringstream so(s1);
			while (ss >> k) {
				so >> l;
				GotoXY(x++, y);
				setColor(k, l);
				cout << u8"▀";
			}
		}
		else {
			x = baseX;
			y = baseY;
			stringstream ss(s);
			while (ss >> k) {
				GotoXY(x++, y);
				setColor(k, 15);
				cout << u8"▀";
			}
		}
		baseY++;
	}
}
void drawPixel(const string& filename, int baseX, int baseY) {
	ifstream fi(filename);  // Mở file bằng tên file truyền vào
	if (!fi.is_open()) {
		cout << "Failed to open file: " << filename << endl;
		return;
	}

	string s, s1;
	int k, l;
	int x, y;

	while (getline(fi, s)) {
		if (getline(fi, s1)) {
			x = baseX;
			y = baseY;
			stringstream ss(s);
			stringstream so(s1);
			while (ss >> k) {
				so >> l;
				GotoXY(x++, y);
				setColor(k, l);
				cout << u8"▀";
			}
		}
		else {
			x = baseX;
			y = baseY;
			stringstream ss(s);
			while (ss >> k) {
				GotoXY(x++, y);
				setColor(k, 15);
				cout << u8"▀";
			}
		}
		baseY++;
	}

	fi.close();  // Đóng file sau khi xong
}
void drawBlock(int x, int y, int w, int h) {

	for (int i = x + 1; i < w + x + 1; i++) {
		GotoXY(i, y);
		cout << u8"═";
		GotoXY(i, y + h);
		cout << u8"═";
	}
	for (int i = y + 1; i < y + h; i++) {
		GotoXY(x, i);
		cout << u8"║";
		GotoXY(x + w + 1, i);
		cout << u8"║";
	}
	GotoXY(x, y);
	cout << u8"╔";
	GotoXY(x + w + 1, y);
	cout << u8"╗";
	GotoXY(x, y + h);
	cout << u8"╚";
	GotoXY(x + w + 1, y + h);
	cout << u8"╝";
}
void drawBlocktrang(int x, int y, int w, int h) {

	for (int i = x + 1; i < w + x + 1; i++) {
		GotoXY(i, y);
		cout << u8" ";
		GotoXY(i, y + h);
		cout << u8" ";
	}
	for (int i = y + 1; i < y + h; i++) {
		GotoXY(x, i);
		cout << u8" ";
		GotoXY(x + w + 1, i);
		cout << u8" ";
	}
	GotoXY(x, y);
	cout << u8" ";
	GotoXY(x + w + 1, y);
	cout << u8" ";
	GotoXY(x, y + h);
	cout << u8" ";
	GotoXY(x + w + 1, y + h);
	cout << u8" ";
}
void printCentered(string text) {
	int consoleWidth = getConsoleWidth();
	int textLength = text.length();
	int spaces = (consoleWidth - textLength) / 2; // Số khoảng trắng để căn giữa
	if (spaces > 0) {
		cout << string(spaces, ' ') << text << endl; // In khoảng trắng rồi đến chuỗi văn bản
	}
	else {
		cout << text << endl; // Nếu không cần căn giữa thì in trực tiếp
	}
}

void MoveRight() {
    if (_X < _A[0][BOARD_SIZE - 1].x) {
        _X += 4;
        GotoXY(_X, _Y);
    }
}
void MoveLeft() {
    if (_X > _A[0][0].x) {
        _X -= 4;
        GotoXY(_X, _Y);
    }
}
void MoveDown() {
    if (_Y < _A[BOARD_SIZE - 1][0].y) {
        _Y += 2;
        GotoXY(_X, _Y);
    }
}
void MoveUp() {
    if (_Y > _A[0][0].y) {
        _Y -= 2;
        GotoXY(_X, _Y);
    }
}

void blinkAndWaitForKey(const string& text, int x, int y, int textColor, int bgColor) {
	bool visible = true;
	while (true) {
		// Di chuyển đến vị trí và xóa dòng
		GotoXY(x, y);
		cout << "                                  "; // Xóa văn bản cũ

		// Hiển thị hoặc ẩn text
		if (visible) {
			setColor(textColor, bgColor);
			GotoXY(x, y);
			cout << text;
		}

		// Đổi trạng thái hiển thị
		visible = !visible;

		// Kiểm tra phím bấm
		if (_kbhit()) { // Kiểm tra nếu có phím được nhấn
			int key = _getch();
			if (key == 13 || key == 27) { // ENTER hoặc ESC
				return; // Thoát khỏi vòng lặp
			}
		}

		// Tạo hiệu ứng nhấp nháy (500ms)
		Sleep(1000);
	}
}
void setColorRGB(int textR, int textG, int textB, int bgR, int bgG, int bgB) {
	// Đặt màu chữ với RGB
	cout << "\033[38;2;" << textR << ";" << textG << ";" << textB << "m";
	// Đặt màu nền với RGB
	cout << "\033[48;2;" << bgR << ";" << bgG << ";" << bgB << "m";
}
// chu mau den, nen mau trang
void setColorRGBdefault() {
	// Đặt màu chữ đen và nền trắng
	cout << "\033[38;2;0;0;0m";    // Màu chữ đen (RGB: 0, 0, 0)
	cout << "\033[48;2;255;255;255m"; // Màu nền trắng (RGB: 255, 255, 255)
}
void drawPixelver2(ifstream& fi, int baseX, int baseY) {
	string s; // chuoi 1
	string s1; // chuoi 2
	string k, l;
	int x; // de khoi gan = basex
	int y; // de khoi gan = basey
	while (getline(fi, s)) {
		if (getline(fi, s1)) {
			x = baseX;
			y = baseY;
			stringstream ss(s); //cat chuoi 1
			stringstream so(s1); //cat chuoi 2
			while (ss >> k) { //truyen chuoi 1 vao va song song truyen chuoi 2
				so >> l;
				GotoXY(x++, y);
				cout << "\033[38;2;" << k << "m" << "\033[48;2;" << l << "m";
				cout << u8"▀";
			}
		}
		else {
			x = baseX;
			y = baseY;
			stringstream ss(s);
			setColor(0, 15);
			while (ss >> k) {
				GotoXY(x++, y);
				cout << "\033[38;2;" << k << "m";
				cout << u8"▀";
			}
		}
		baseY++;
	}
	setColor(0, 15);
}

void drawPixelver2(const string& chuoi, int baseX, int baseY) {
	ifstream fi;
	fi.open(chuoi);
	string s; // chuoi 1
	string s1; // chuoi 2
	string k, l;
	int x; // de khoi gan = basex
	int y; // de khoi gan = basey
	while (getline(fi, s)) {
		if (getline(fi, s1)) {
			x = baseX;
			y = baseY;
			stringstream ss(s); //cat chuoi 1
			stringstream so(s1); //cat chuoi 2
			while (ss >> k) { //truyen chuoi 1 vao va song song truyen chuoi 2
				so >> l;
				GotoXY(x++, y);
				cout << "\033[38;2;" << k << "m" << "\033[48;2;" << l << "m";
				cout << u8"▀";
			}
		}
		else {
			x = baseX;
			y = baseY;
			stringstream ss(s);
			setColor(0, 15);
			while (ss >> k) {
				GotoXY(x++, y);
				cout << "\033[38;2;" << k << "m";
				cout << u8"▀";
			}
		}
		baseY++;
	}
	setColor(0, 15);
	fi.close();
}
