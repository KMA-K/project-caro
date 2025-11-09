#include "utility.h"
using namespace std;
void HELP() {
    ShowCur(0);
    system("cls");
    system("Color F0");
   
    ifstream fi;
    fi.open("boardSetting.txt");
    drawPixel(fi, 27, 3);
    fi.close();
    fi.open("meo.txt");
    drawPixel(fi, 98, 19);
    fi.close();
    fi.open("meoGiangSinh.txt");
    drawPixel(fi, 2, 17);
    fi.close();
    fi.open("xuongRong.txt");
    drawPixel(fi, 8, 2);
    fi.close();
    fi.open("amongusRed.txt");
    drawPixel(fi, 103, 4);
    fi.close();

    setColor(0, 15);
    int toadodeve = 46;
    GotoXY(toadodeve, 5);
    cout << u8"██╗  ██╗███████╗██╗     ██████╗ " << endl;
    GotoXY(toadodeve, 6);
    cout << u8"██║  ██║██╔════╝██║     ██╔══██╗" << endl;
    GotoXY(toadodeve, 7);
    cout << u8"███████║█████╗  ██║     ██████╔╝" << endl;
    GotoXY(toadodeve, 8);
    cout << u8"██╔══██║██╔══╝  ██║     ██╔═══╝ " << endl;
    GotoXY(toadodeve, 9);
    cout << u8"██║  ██║███████╗███████╗██║     " << endl;
    GotoXY(toadodeve, 10);
    cout << u8"╚═╝  ╚═╝╚══════╝╚══════╝╚═╝     " << endl;

    GotoXY(37, 12);
    setColor(4, 14);
    cout << "KEYBOARD GUIDE";
    setColor(0, 15);

    for (int i = 0; i < 10; i++) {
        GotoXY(60, 13+i);
        cout << u8"¦";
    }

    GotoXY(30, 15);
    cout << "Go up:";
    GotoXY(30, 16);
    cout << "Go down:";
    GotoXY(30, 17);
    cout << "Go left:";
    GotoXY(30, 18);
    cout << "Go right:";
    GotoXY(30, 19);
    cout << "Mark:";

    GotoXY(39, 14);
    cout << "PLayer 1";
    GotoXY(50, 14);
    cout << "Player 2";

    GotoXY(42, 15);
    cout << "W";
    GotoXY(42, 16);
    cout << "S";
    GotoXY(42, 17);
    cout << "D";
    GotoXY(42, 18);
    cout << "A";
    GotoXY(40, 19);
    cout << "Space";

    GotoXY(53, 15);
    cout << u8"↑";
    GotoXY(53, 16);
    cout << u8"↓";
    GotoXY(53, 17);
    cout << u8"→";
    GotoXY(53, 18);
    cout << u8"←";
    GotoXY(51, 19);
    cout << "Enter";

    GotoXY(74, 12);
    setColor(4, 14);
    cout << "RULE";
    setColor(0, 15);

    GotoXY(62, 14);
    cout << "The game have Caro board and";
    GotoXY(63, 15);
    cout << "you take turns to playing.";
    GotoXY(61, 16);
    cout << "The first player to form a row";
    GotoXY(62, 17);
    cout << "of 5 consecutive pieces will";
    GotoXY(62, 18);
    cout << "win the game. If the board is";
    GotoXY(62, 19);
    cout << "filled and no one achieves";
    GotoXY(61, 20);
    cout << "this, the game ends in a draw.";
    int x;
    setColor(4, 15);
    GotoXY(45, 26);
    cout << ">> Press ENTER or ESC to back << ";
    x = _getch();
    if (x == 13 || x == 27) {
        menu(1);
    }

    setColor(0, 15);
}