#include "utility.h"
using namespace std;

void About() {
    system("cls");
    system("Color F0");

    ifstream fi;
    fi.open("boardSetting.txt");
    drawPixel(fi, 27, 3);
    fi.close();

    setColor(0, 15);
    GotoXY(40, 5);
    cout << u8" █████╗ ██████╗  ██████╗ ██╗   ██╗████████╗" << endl;
    GotoXY(40, 6);
    cout << u8"██╔══██╗██╔══██╗██╔═══██╗██║   ██║╚══██╔══╝" << endl;
    GotoXY(40, 7);
    cout << u8"███████║██████╔╝██║   ██║██║   ██║   ██║   " << endl;
    GotoXY(40, 8);
    cout << u8"██╔══██║██╔══██╗██║   ██║██║   ██║   ██║   " << endl;
    GotoXY(40, 9);
    cout << u8"██║  ██║██████╔╝╚██████╔╝╚██████╔╝   ██║   " << endl;
    GotoXY(40, 10);
    cout << u8"╚═╝  ╚═╝╚═════╝  ╚═════╝  ╚═════╝    ╚═╝   " << endl;

    GotoXY(48, 12);
    cout << "HCMUS - 24CTT3 - Nhom 18: ";

    GotoXY(42, 14);
    cout << left << setw(30) << "Le Tan Dung" << "24120290" << endl;
    GotoXY(42, 15);
    cout << left << setw(30) << "Nguyen Ngoc Bao An" << "24120254" << endl;
    GotoXY(42, 16);
    cout << left << setw(30) << "Dinh Sy Bao" << "24120262" << endl;
    GotoXY(42, 17);
    cout << left << setw(30) << "Bui Dang Kha Tuan" << "24120236" << endl;
    GotoXY(42, 18);
    cout << left << setw(30) << "Nguyen Tran Quoc Bao" << "24120266" << endl;

    GotoXY(42, 20);
    cout << "Giao vien huong dan: Truong Toan Thinh";

    fi.open("mushroom.txt");
    drawPixel(fi, 98, 20);
    fi.close();

    fi.open("whale.txt");
    drawPixel(fi, 3, 1);
    fi.close();

    fi.open("frog.txt");
    drawPixel(fi, 5, 19);
    fi.close();

    fi.open("star.txt");
    drawPixel(fi, 97, 1);
    fi.close();

    int x;
    setColor(4, 15);
    GotoXY(45, 26);
    cout << ">> Press ENTER or ESC to back << ";
    x = _getch();
    if (x == 13 || x==27) {
        menu(1);
    }

    setColor(0, 15);
}
