#include "utility.h"
#pragma comment(lib, "winmm.lib")
using namespace std;

int Areyousureyounew = -1;

void menu(int kk) {
    kk--;
    ShowBlinkingCursor(false);
    system("cls");
    system("Color F0");
    //------------------------------------
    ifstream in1;
    in1.open("redcar.txt", ios::in);
    an_ve(3, 18, in1);
    in1.close();
    ifstream in2;
    in2.open("bluecar.txt", ios::in);
    an_ve(72, 18, in2);
    in2.close();
    ifstream in3;
    in3.open("CARO.txt", ios::in);
    an_ve(41, 4, in3);
    in3.close();

    ifstream in4;
    in4.open("redflag.txt", ios::in);
    an_ve(15, 2, in4);
    in4.close();

    ifstream in5;
    in5.open("blueflag.txt", ios::in);
    an_ve(85, 2, in5);
    in5.close();

    //------------------------------
    string a[10] = { "START", "LOAD ", "HELP ", "SETTING","ABOUT","EXIT " };
    int i = 0;
    int x = 50, y = 10, w = 20, h = 2, t_color = 4, b_color = 240, sl = 6;
    int b_lcolor = 224;
    n_box(x, y, w, h, t_color, b_color, sl);
    thanh_sang(x + 1, y + 1 + (kk * 3), w - 2, h - 2, t_color, b_lcolor, a[i + kk]);
    //--------------------
    int xp = x + 1, yp = y + 1 + (kk * 3), xi = i + kk;
    int xp1 = xp, yp1 = yp, xi1 = xi;
    int c = 1 + kk;
    bool kt = false;
    while (true) {
        if (kt == true) {

            thanh_sang(xp1, yp1, w - 2, h - 2, t_color, b_color, a[xi1]);
            xp1 = xp, yp1 = yp, xi1 = xi;
            thanh_sang(xp, yp, w - 2, h - 2, t_color, b_lcolor, a[xi]);
            kt = false;
        }
        if (_kbhit()) {
            playSound();
            char bien = _getch();
            if ((bien == 'w' || bien == '8' || bien == 72) && yp >= y + 1 + 2) {
                kt = true;
                yp -= 3;
                xi--;
                c--;

            }
            else if ((bien == 's' || bien == '2' || bien == 80) && yp <= y + 1 + ((sl) * 2)) {
                kt = true;
                yp += 3;
                xi++;
                c++;
            }
            else if (bien == 13) {
                PlaySound(TEXT("move (1).wav"), NULL, SND_FILENAME | SND_ASYNC);
                menu_tinh(c);
                break;
            }
        }

    }

}

void menu_tinh(int c) {
    system("cls");
    do {
        switch (c)
        {
        case 0:break;
        case 1: {
            system("Color F0");
            option();
            break;
        }
        case 2: {
            string s, s1;
            pair<int, string> tmp = getNameFile();
			string nameboard = nameDisplayInBox[tmp.first - 1];
			ifstream in;
            in.open("loadver" + to_string(tmp.first)+".txt");
            in >> s >> s1;
			pair<string, string> nhanvat = { s, s1 };
            size_t n = nameboard.length();
            if (nameboard[n - 1] == 'c') {
                GameLoopBot(nameboard, tmp.first, nhanvat);
            }
            else {
                GameLoop(nameboard, tmp.first, nhanvat);
            }
            break;
        }
        case 3: {
            HELP();
            break;
        }
        case 4: {
            Setting();
            break;
        }
        case 5: {
            //  cout << "about"; 
            About();
            break;
        }
        case 6: {
            exit(0);
            break;
        }
        case 7: {
            system("Color F0");
            ShowBlinkingCursor(true);
            string nameboard;
            nameboard = "Unknown";
            pair<string, string> nhanvat = getChar();
            int a = -1;
            GameLoop(nameboard, a, nhanvat);
            break;
        }
        case 8: {
            system("Color F0");
            ShowBlinkingCursor(true);
            string nameboard;
            nameboard = "Unknown";
            pair<string, string> nhanvat = getChar();
            int a = -1;
            GameLoopBot(nameboard, a, nhanvat);
            break;
        }

        default:
            break;
        }
    } while (!c);
}

void box(int x, int y, int w, int h, int t_color, int b_color, const string& nd) {
    // Vẽ nền
    textcolor(b_color);
    for (int iy = y; iy <= y + h; iy++) {
        for (int ix = x; ix <= x + w; ix++) {
            gotoXY(ix, iy);
            cout << " "; // Vẽ nền
        }
    }

    // Vẽ văn bản
    setColor(t_color);
    gotoXY(1 + x + (w - nd.length()) / 2, y + 1); // Canh giữa văn bản
    cout << nd;

    // Vẽ đường viền
    setColor(0); // Màu viền (có thể thay đổi)
    for (int ix = x; ix <= x + w; ix++) {
        gotoXY(ix, y);
        cout << u8"═";// Đường viền trên
        gotoXY(ix, y + h);
        cout << u8"═"; // Đường viền dưới
    }
    for (int iy = y; iy <= y + h; iy++) {
        gotoXY(x, iy);
        cout << u8"│"; // Đường viền bên trái
        gotoXY(x + w, iy);
        cout << u8"│"; // Đường viền bên phải
    }

    // Vẽ các góc
    gotoXY(x, y);
    cout << u8"┌"; // Góc trên bên trái
    gotoXY(x, y + h);
    cout << u8"└";// Góc dưới bên trái
    gotoXY(x + w, y + h);
    cout << u8"┘";// Góc dưới bên phải
    gotoXY(x + w, y);
    cout << u8"┐"; // Góc trên bên phải
}

void n_box(int x, int y, int w, int h, int t_color, int b_color, int sl) {
    string a[10] = { "START", "LOAD ", "HELP ", "SETTING","ABOUT","EXIT " };// Văn bản cho các hộp
    for (int i = 0; i < sl; i++) {
        box(x, y + (i * h) + i, w, h, t_color, b_color, a[i]); // Vẽ từng hộp
    }

    /*Vẽ đường viền giữa các hộp*/
   //for (int i = 1; i < sl; i++) {
   //    gotoXY(x, y + i * (h));
   //    cout << char(195); // Đường viền bên trái
   //    gotoXY(x + w, y + i * (h));
   //    cout << char(180); // Đường viền bên phải
   //}
}

void thanh_sang(int x, int y, int w, int h, int t_color, int b_color, string nd) {
    textcolor(b_color);
    for (int iy = y; iy <= y + h; iy++) {
        for (int ix = x; ix <= x + w; ix++) {
            gotoXY(ix, iy);
            cout << " ";
        }
    }
    setColor(t_color);
    gotoXY(1 + x + (w - nd.length()) / 2, y); // Canh giữa văn bản
    cout << nd;
}

void doc(ifstream& in, int a[][200], int n, int m) {

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            in >> a[i][j];
        }

    }
}

void an_ve(int x, int y, ifstream& in) {
    int a[200][200];

    int gh_n;//so dong
    int gh_m;//số cột
    in >> gh_n;
    in >> gh_m;
    doc(in, a, gh_n, gh_m);
    in.close();
    for (int i = 0; i < gh_n; i = i + 2) {
        gotoXY(x, y + i / 2);
        for (int j = 0; j < gh_m; j++) {

            setColor(a[i][j], a[i + 1][j]);
            cout << u8"▀";
        }cout << endl;
    }

}

void ShowBlinkingCursor(bool isVisible) {
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_CURSOR_INFO cursorInfo;

    // Lấy thông tin con trỏ hiện tại
    GetConsoleCursorInfo(hConsole, &cursorInfo);

    // Cài đặt con trỏ nhấp nháy và hiện thị dựa trên tham số truyền vào
    cursorInfo.bVisible = isVisible;
    cursorInfo.dwSize = isVisible ? 25 : 1; // Thiết lập kích thước con trỏ, 25% cho nhấp nháy

    SetConsoleCursorInfo(hConsole, &cursorInfo);
}
