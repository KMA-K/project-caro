#include "utility.h"
using namespace std;

string nameDisplayInBox[9] = { "empty", "empty", "empty", "empty", "empty", "empty", "empty", "empty", "empty" };
void savenameFie() {
    ofstream fo;
    fo.open("nameFile.txt");
    for (int i = 0; i < 9; i++) {
        fo << nameDisplayInBox[i] << endl;
    }
    fo.close();
}
void loadnameFile() {
	ifstream fi;
	fi.open("nameFile.txt");
	for (int i = 0; i < 9; i++) {
		fi >> nameDisplayInBox[i];
	}
	fi.close();
}
void drawLoad() {
    system("Color F0");

    ifstream fi;
    fi.open("boardSetting.txt");
    drawPixel(fi, 27, 3);
    fi.close();

    setColor(0, 15);
    GotoXY(45, 5);
    cout << u8"██╗      ██████╗  █████╗ ██████╗ " << endl;
    GotoXY(45, 6);
    cout << u8"██║     ██╔═══██╗██╔══██╗██╔══██╗" << endl;
    GotoXY(45, 7);
    cout << u8"██║     ██║   ██║███████║██║  ██║" << endl;
    GotoXY(45, 8);
    cout << u8"██║     ██║   ██║██╔══██║██║  ██║" << endl;
    GotoXY(45, 9);
    cout << u8"███████╗╚██████╔╝██║  ██║██████╔╝" << endl;
    GotoXY(45, 10);
    cout << u8"╚══════╝ ╚═════╝ ╚═╝  ╚═╝╚═════╝ " << endl;
   
    drawBlock(32, 12, 15, 2);
    drawBlock(52, 12, 15, 2);
    drawBlock(72, 12, 15, 2);

    drawBlock(32, 16, 15, 2);
    drawBlock(52, 16, 15, 2);
    drawBlock(72, 16, 15, 2);

    drawBlock(32, 20, 15, 2);
    drawBlock(52, 20, 15, 2);
    drawBlock(72, 20, 15, 2);

    GotoXY(34, 13);
    cout << nameDisplayInBox[0];
    GotoXY(54, 13);
    cout << nameDisplayInBox[1];
    GotoXY(74, 13);
    cout << nameDisplayInBox[2];

    GotoXY(34, 17);
    cout << nameDisplayInBox[3];
    GotoXY(54, 17);
    cout << nameDisplayInBox[4];
    GotoXY(74, 17);
    cout << nameDisplayInBox[5];

    GotoXY(34, 21);
    cout << nameDisplayInBox[6];
    GotoXY(54, 21);
    cout << nameDisplayInBox[7];
    GotoXY(74, 21);
    cout << nameDisplayInBox[8];

    GotoXY(42, 26);
    setColorRGB(223, 48, 121, 255, 255, 255);
    cout << "<< R: Rename >>";
    GotoXY(65, 26);
    cout << "<< ESC: Out >>";
    setColorRGBdefault();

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

}
void drawRedBox(int i) {
    switch (i) {
    case 1: {
        setColor(4, 15);
        drawBlock(32, 12, 15, 2);
        setColor(0, 15);
        break;
    }
    case 2: {
        setColor(4, 15);
        drawBlock(52, 12, 15, 2);
        setColor(0, 15);
        break;
    }
    case 3: {
        setColor(4, 15);
        drawBlock(72, 12, 15, 2);
        setColor(0, 15);
        break;
    }
    case 4: {
        setColor(4, 15);
        drawBlock(32, 16, 15, 2);
        setColor(0, 15);
        break;
    }
    case 5: {
        setColor(4, 15);
        drawBlock(52, 16, 15, 2);
        setColor(0, 15);
        break;
    }
    case 6: {
        setColor(4, 15);
        drawBlock(72, 16, 15, 2);
        setColor(0, 15);
        break;
    }
    case 7: {
        setColor(4, 15);
        drawBlock(32, 20, 15, 2);
        setColor(0, 15);
        break;
    }
    case 8: {
        setColor(4, 15);
        drawBlock(52, 20, 15, 2);
        setColor(0, 15);
        break;
    }
    case 9: {
        setColor(4, 15);
        drawBlock(72, 20, 15, 2);
        setColor(0, 15);
        break;
    }
    }
}
void drawBlackBox(int i) {
    switch (i) {
    case 1: {
        drawBlock(32, 12, 15, 2);
        break;
    }
    case 2: {
        drawBlock(52, 12, 15, 2);
        break;
    }
    case 3: {
        drawBlock(72, 12, 15, 2);
        break;
    }
    case 4: {
        drawBlock(32, 16, 15, 2);
        break;
    }
    case 5: {
        drawBlock(52, 16, 15, 2);
        break;
    }
    case 6: {
        drawBlock(72, 16, 15, 2);
        break;
    }
    case 7: {
        drawBlock(32, 20, 15, 2);
        break;
    }
    case 8: {
        drawBlock(52, 20, 15, 2);
        break;
    }
    case 9: {
        drawBlock(72, 20, 15, 2);
        break;
    }
    }
}
void showEnterBox() {
    setColorRGB(2, 137, 104, 255, 255, 255);
    drawBlock(37, 13, 42, 2);
    setColorRGBdefault();
}
// Hàm lấy tên file để lưu game, cho phép người dùng chọn giữa 3 ô
pair<int, string> getNameFile() {
    string name; // Biến chứa tên file
    system("cls");
    ShowCur(0); // Tắt con trỏ
    drawLoad();
    int i = 1; // Khởi tạo chỉ số ô được chọn
    int x = 0; // Biến lưu giá trị phím bấm
    drawRedBox(1); // Vẽ ô màu đỏ cho ô được chọn đầu tiên
    while (true) {
        x = _getch(); // Lấy phím bấm từ bàn phím
        playSound();
        if ((x == 'd') && (i < 9)) { // Nếu nhấn 'd' và không vượt quá số lượng ô
            i++;
            drawRedBox(i); // Di chuyển lựa chọn sang phải
            drawBlackBox(i - 1); // Tẩy màu của ô trước đó
        }
        else if ((x == 'a') && (i > 1)) { // Nếu nhấn 'a' và không vượt quá giới hạn
            i--;
            drawRedBox(i); // Di chuyển lựa chọn sang trái
            drawBlackBox(i + 1); // Tẩy màu của ô sau đó
        }
        else if ((x == 's') && (i + 3 < 10)) { // Nếu nhấn 'a' và không vượt quá giới hạn
            i += 3;
            drawRedBox(i); // Di chuyển lựa chọn sang trái
            drawBlackBox(i - 3); // Tẩy màu của ô sau đó
        }
        else if ((x == 'w') && (i - 3 > 0)) { // Nếu nhấn 'a' và không vượt quá giới hạn
            i -= 3;
            drawRedBox(i); // Di chuyển lựa chọn sang trái
            drawBlackBox(i + 3); // Tẩy màu của ô sau đó
        }
        else if (x == 13) { // Nếu nhấn Enter
            if (i == 1) {
                name = "loadver1.txt"; // Lựa chọn lưu vào file save1.txt
            }
            else if (i == 2) {
                name = "loadver2.txt"; // Lựa chọn lưu vào file save2.txt
            }
            else if (i == 3) {
                name = "loadver3.txt"; // Lựa chọn lưu vào file save3.txt
            }
            else if (i == 4) {
                name = "loadver4.txt"; // Lựa chọn lưu vào file save2.txt
            }
            else if (i == 5) {
                name = "loadver5.txt"; // Lựa chọn lưu vào file save3.txt
            }
            else if (i == 6) {
                name = "loadver6.txt"; // Lựa chọn lưu vào file save2.txt
            }
            else if (i == 7) {
                name = "loadver7.txt"; // Lựa chọn lưu vào file save3.txt
            }
            else if (i == 8) {
                name = "loadver8.txt"; // Lựa chọn lưu vào file save2.txt
            }
            else if (i == 9) {
                name = "loadver9.txt"; // Lựa chọn lưu vào file save3.txt
            }
            break; // Thoát khỏi vòng lặp
        }
        else if (x == 'r') {
            string nameBoard = ""; // Biến để lưu tên bảng trò chơi
            while (true) {
                showEnterBox();
                GotoXY(38, 14); // Đưa con trỏ đến vị trí (55, 25) trên màn hình
                cout << "Please enter name(max 10 char):           "; // Yêu cầu người chơi nhập tên bảng trò chơi
                GotoXY(70, 14);
                ShowCur(1); // Bật con trỏ
                cin >> nameBoard; // Lấy tên bảng trò chơi từ người chơi
                if (nameBoard.length() <= 10) {
                    break; // Thoát khỏi vòng lặp nếu tên hợp lệ
                }
            }
            nameDisplayInBox[i - 1] = nameBoard;
            setColor(0, 15);
            menu(2);
        }
        else if (x == 27) {
            setColor(0, 15);
            menu(2);
        }
    }
    return { i, name }; // Trả về tên file đã chọn
}

// Hàm lưu trạng thái trò chơi vào file
void saveGame(int cnto, int cntx, int cntwinx, int cntwino, bool _TURN, _POINT _A[BOARD_SIZE][BOARD_SIZE], int time, pair<string, string> nhanvat, bool key){
    pair<int, string > tmp = getNameFile(); // Lấy tên file từ hàm getNameFile
    string name = tmp.second; // Lấy tên file lưu từ hàm getNameFile

    string nameBoard = ""; // Biến để lưu tên bảng trò chơi
    while (true) {
        showEnterBox();
        GotoXY(38, 14); // Đưa con trỏ đến vị trí (55, 25) trên màn hình
        cout << "Please enter name(max 10 char):           "; // Yêu cầu người chơi nhập tên bảng trò chơi
        GotoXY(70, 14);
        ShowCur(1); // Bật con trỏ
        cin >> nameBoard; // Lấy tên bảng trò chơi từ người chơi
        if (nameBoard.length() <= 10) {
			break; // Thoát khỏi vòng lặp nếu tên hợp lệ
        }
    }
    ShowCur(0);
    if (key) {
        nameDisplayInBox[tmp.first - 1] = nameBoard + ".pvp";
    }
    else {
        nameDisplayInBox[tmp.first - 1] = nameBoard + ".pvc";
    }

    ofstream out;
    out.open(name); // Mở file để ghi dữ liệu
    if (!out) { // Nếu không thể mở file
        cout << "Khong th mo file" << endl;
        return; // Dừng hàm nếu không thể mở file
    }
    if (out) {
        // Ghi dữ liệu vào file
        out << nhanvat.first << " " << nhanvat.second << endl;
        out << cnto << " " << cntx << " " << cntwino << " " << cntwinx << endl; // Ghi số lượng O, X, và số lần thắng
        if (_TURN == true) {
            out << 1 << endl; // Ghi 1 nếu lượt chơi của O
        }
        else {
            out << 0 << endl; // Ghi 0 nếu lượt chơi của X
        }
        // Ghi trạng thái của bảng trò chơi (vị trí của các quân O và X)
        for (int i = 0; i < BOARD_SIZE; i++) {
            for (int j = 0; j < BOARD_SIZE; j++) {
                out << _A[i][j].c << " "; // Ghi ký tự của ô vào file
            }
            out << endl; // Kết thúc dòng
        }
        out << time << endl;

		GotoXY(38, 14);
        cout << "                                         ";
        GotoXY(38, 14);
        cout << "Name file " << nameBoard << " save successfully!"; // Thông báo đã lưu thành công
        GotoXY(46, 16);
        setColor(4, 14);
        cout << "Press any key to continue.";
        setColor(0, 15);
        out.close(); // Đóng file
        savenameFie();
        int x = _getch();
        ShowCur(1); // Bật lại con trỏ
    }
}