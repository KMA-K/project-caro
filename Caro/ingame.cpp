#include "utility.h"
using namespace std;

void ResetData() {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            _A[i][j].x = 4 * j + LEFT + 2; // Tọa độ hoành trên màn hình của bàn cờ
            _A[i][j].y = 2 * i + TOP + 1;  // Tọa độ tung trên màn hình của bàn cờ
            _A[i][j].c = 0;                // 0 nghĩa là chưa ai đánh dấu
        }
    }
    _TURN = true;       // Đặt lượt đầu tiên cho người chơi X
    _COMMAND = -1;      // Khởi tạo lệnh đầu
    _X = _A[0][0].x;    // Tọa độ X đầu tiên
    _Y = _A[0][0].y;    // Tọa độ Y đầu tiên
}
void DrawBoard(int pSize) {

    // Vẽ dòng trên cùng
    GotoXY(LEFT, TOP);
    cout << u8"┌";
    for (int i = 1; i < pSize; i++) {
        cout << u8"───┬";
    }
    cout << u8"───┐";

    // Vẽ các dòng giữa
    for (int j = 1; j < pSize; j++) {
        GotoXY(LEFT, TOP + 2 * j - 1);
        cout << u8"│";
        for (int i = 1; i <= pSize; i++) {
            cout << u8"   │"; // Vẽ ô trống
        }

        GotoXY(LEFT, TOP + 2 * j);
        cout << u8"├";
        for (int i = 1; i < pSize; i++) {
            cout << u8"───┼"; // Vẽ các đường phân cách giữa các ô
        }
        cout << u8"───┤";
    }

    // Vẽ dòng cuối cùng
    GotoXY(LEFT, TOP + 2 * pSize - 1);
    cout << u8"│";
    for (int i = 1; i <= pSize; i++) {
        cout << u8"   │"; // Vẽ ô trống
    }

    GotoXY(LEFT, TOP + 2 * pSize);
    cout << u8"└";
    for (int i = 1; i < pSize; i++) {
        cout << u8"───┴"; // Vẽ các đường phân cách dưới cùng
    }
    cout << u8"───┘";
}
void displayBoardName(const string& name) {
    // Tạo hiệu ứng chuyển màu từ mờ đến đậm
    const int baseColor = 8; // Màu xám nhạt cho phần mờ nhất
    const int maxColor = 15; // Màu trắng sáng cho phần đậm nhất

    GotoXY(2, 1);
    setColor(15, 0); // Đặt màu chữ trắng, nền đen
    string text = " BOARD NAME: ";
    for (size_t i = 0; i < text.size(); ++i) {
        setColor(15, 0); // Màu trắng sáng
        cout << text[i];
        this_thread::sleep_for(chrono::milliseconds(30)); // Tạo độ trễ cho hiệu ứng
    }

    setColor(0, 15); // Đặt màu nền trắng, chữ đen
    cout << " ";
    for (size_t i = 0; i < name.size(); ++i) {
        // Có thể thay đổi màu sắc ở đây nếu muốn tạo gradient
        setColor(0, 15); // Màu chữ đen trên nền trắng
        cout << name[i];
        this_thread::sleep_for(chrono::milliseconds(30)); // Tạo độ trễ cho hiệu ứng
    }
    setColor(0, 15); // Reset lại màu mặc định
    cout << endl;
}
void veSo(int pos, int k) {
    int x = 0;
    switch (pos) {
    case 1: {
        x = 76;
        break;
    }
    case 2: {
        x = 80;
        break;
    }
    case 3: {
        x = 86;
        break;
    }
    case 4: {
        x = 90;
        break;
    }
    }
    string s = "num" + to_string(k) + ".txt";
    drawPixelver2(s, x, 24 + 2);
}
void StartGame(const string& name, pair<string, string> nhanvat) {
    ShowCur(1);
    system("cls"); 
    displayBoardName(name);
    DrawBoard(BOARD_SIZE);
    ResetData();
    // Vẽ khung cho Player 1
    ifstream fi;
    fi.open(nhanvat.first);
    drawPixel(fi, 58, 3);
    fi.close();
    fi.open(nhanvat.second);
    drawPixel(fi, 92, 3);
    fi.close();
    GotoXY(66, 1);
    cout << "Player 1";
    drawBlock(56, 2, 25, 22); // Vẽ khung chữ cho Player 1
    // Vẽ khung cho Player 2
    GotoXY(99, 1);
    cout << "Player 2";
    drawBlock(89, 2, 25, 22); // Vẽ khung chữ cho Player 2
    // Vẽ khung hướng dẫn
    drawPixelver2("dongho.txt", 73, 23 + 2);

    // Viết các tiện ích khác
    GotoXY(60, 15);
    cout << "So quan X"; // Số quân X đã đánh
    GotoXY(73, 15);
    cout << ":"; // Ký hiệu
    GotoXY(60, 16);
    cout << "So tran win X:"; // Số trận thắng của X

    GotoXY(93, 15);
    cout << "So quan O"; // Số quân O đã đánh
    GotoXY(106, 15);
    cout << ":"; // Ký hiệu
    GotoXY(93, 16);
    cout << "So tran win O:"; // Số trận thắng của O


    // Vẽ chữ X ban đầu
    setColor(9, 15); // Màu xanh dương trên nền trắng
    GotoXY(66, 15 + 3);
    cout << u8"██╗  ██╗";
    GotoXY(66, 16 + 3);
    cout << u8"╚██╗██╔╝";
    GotoXY(66, 17 + 3);
    cout << u8" ╚███╔╝ ";
    GotoXY(66, 18 + 3);
    cout << u8" ██╔██╗ ";
    GotoXY(66, 19 + 3);
    cout << u8"██╔╝ ██╗";
    GotoXY(66, 20 + 3);
    cout << u8"╚═╝  ╚═╝";

    // Vẽ chữ O ban đầu
    setColor(7, 15); // Màu xám trên nền trắng
    GotoXY(98, 15 + 3);
    cout << u8" ██████╗ ";
    GotoXY(98, 16 + 3);
    cout << u8"██╔═══██╗";
    GotoXY(98, 17 + 3);
    cout << u8"██║   ██║";
    GotoXY(98, 18 + 3);
    cout << u8"██║   ██║";
    GotoXY(98, 19 + 3);
    cout << u8"╚██████╔╝";
    GotoXY(98, 20 + 3);
    cout << u8" ╚═════╝ ";
    setColor(0, 15); // Reset màu chữ và nền
}
void ExitGame() {
    menu(1); // Quay lại menu chính
    // Có thể thêm mã lưu game ở đây nếu cần
}
int CheckBoard(int pX, int pY) {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            // Kiểm tra xem tọa độ được chọn có trùng với ô nào trên bàn cờ và ô đó chưa được đánh dấu
            if (_A[i][j].x == pX && _A[i][j].y == pY && _A[i][j].c == 0) {
                _A[i][j].c = _TURN ? -1 : 1; // Đánh dấu X = -1, O = 1
                return _A[i][j].c; // Trả về giá trị đánh dấu
            }
        }
    }
    return 0; // Ô đã được đánh dấu
}
bool CheckWin(int player, vector<pair<int, int>>& winningCoords) {
    winningCoords.clear(); // Xóa danh sách tọa độ chiến thắng trước khi kiểm tra
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (_A[i][j].c == player) { // Nếu ô này được đánh dấu bởi người chơi
                // Kiểm tra hàng ngang
                if (j + 4 < BOARD_SIZE &&
                    _A[i][j + 1].c == player &&
                    _A[i][j + 2].c == player &&
                    _A[i][j + 3].c == player &&
                    _A[i][j + 4].c == player) {
                    for (int k = 0; k <= 4; k++)
                        winningCoords.push_back({ i, j + k }); // Thêm các tọa độ chiến thắng
                    return true; // Người chơi đã thắng
                }
                // Kiểm tra hàng dọc
                if (i + 4 < BOARD_SIZE &&
                    _A[i + 1][j].c == player &&
                    _A[i + 2][j].c == player &&
                    _A[i + 3][j].c == player &&
                    _A[i + 4][j].c == player) {
                    for (int k = 0; k <= 4; k++)
                        winningCoords.push_back({ i + k, j }); // Thêm các tọa độ chiến thắng
                    return true; // Người chơi đã thắng
                }
                // Kiểm tra đường chéo (từ trên trái xuống dưới phải)
                if (i + 4 < BOARD_SIZE && j + 4 < BOARD_SIZE &&
                    _A[i + 1][j + 1].c == player &&
                    _A[i + 2][j + 2].c == player &&
                    _A[i + 3][j + 3].c == player &&
                    _A[i + 4][j + 4].c == player) {
                    for (int k = 0; k <= 4; k++)
                        winningCoords.push_back({ i + k, j + k }); // Thêm các tọa độ chiến thắng
                    return true; // Người chơi đã thắng
                }
                // Kiểm tra đường chéo (từ trên phải xuống dưới trái)
                if (i + 4 < BOARD_SIZE && j - 4 >= 0 &&
                    _A[i + 1][j - 1].c == player &&
                    _A[i + 2][j - 2].c == player &&
                    _A[i + 3][j - 3].c == player &&
                    _A[i + 4][j - 4].c == player) {
                    for (int k = 0; k <= 4; k++)
                        winningCoords.push_back({ i + k, j - k }); // Thêm các tọa độ chiến thắng
                    return true; // Người chơi đã thắng
                }
            }
        }
    }
    return false; // Không có chiến thắng
}
bool CheckFull() {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (_A[i][j].c == 0) return false;
        }
    }
    return true;
}
void BlinkWinningLine(const vector<pair<int, int>>& winningCoords, int player) {
    // Các màu sắc khác nhau để tăng độ "màu mè"
    vector<int> colors = { 9, 12, 14, 11, 13 }; // Xanh dương, đỏ, vàng, xanh nhạt, tím
    int mainTextColor = (player == -1) ? 9 : 12; // Màu chính (X: Xanh dương, O: Đỏ)

    for (int blink = 0; blink < 12; blink++) { // Lặp lại hiệu ứng 12 lần (3 giây nếu mỗi lần 250ms)
        int textColor = colors[blink % colors.size()]; // Lựa chọn màu sắc từ danh sách
        for (const auto& coord : winningCoords) {
            int x = _A[coord.first][coord.second].x; // Lấy tọa độ X
            int y = _A[coord.first][coord.second].y; // Lấy tọa độ Y
            GotoXY(x, y); // Di chuyển con trỏ đến ô chiến thắng
            setColor(textColor, 15); // Đặt màu chữ và nền
            cout << (player == -1 ? 'X' : 'O'); // Hiển thị ký hiệu người chơi
        }
        std::this_thread::sleep_for(std::chrono::milliseconds(250)); // Độ trễ giữa các lần nhấp nháy
    }

    // Reset lại màu về mặc định
    setColor(0, 15);
}
void GameLoop(const string name, int a, pair<string, string> nhanvat) {
    int cntx = 0, cntwinx = 0;
    int cnto = 0, cntwino = 0;
	int time = 0;
    int k = 0;
    int giay;
    int phut;
    int dem = 0;
    StartGame(name, nhanvat);
    if (a != -1) {
        ifstream fi;
        string nameFile = "loadver" + to_string(a) + ".txt";
        fi.open(nameFile);
		fi >> nhanvat.first >> nhanvat.second;
        fi >> cnto >> cntx;
        fi >> cntwinx >> cntwino;
        fi >> _TURN;
        for (int i = 0; i < BOARD_SIZE; i++) {
            for (int j = 0; j < BOARD_SIZE; j++) {
                fi >> _A[i][j].c;
            }
        }
        fi >> time;
        fi.close();

        for (int i = 0; i < BOARD_SIZE; i++) {
            for (int j = 0; j < BOARD_SIZE; j++) {
                if (_A[i][j].c == -1) {
                    GotoXY(_A[i][j].x, _A[i][j].y);
                    setColor(9, 15);
                    cout << "X";
                    setColor(0, 15);
                }
                else if (_A[i][j].c == 1) {
                    GotoXY(_A[i][j].x, _A[i][j].y);
                    setColor(12, 15);
                    cout << "O";
                    setColor(0, 15);
                }
            }
        }
    }
    vector<pair<int, int>> winningCoords;
    while (true) {

        dem += 100;
        Sleep(100);

        if (dem == 1000) {
            dem = 0;
            time++;
        }
        giay = time % 60;
        phut = time / 60;
        
        k = giay % 10;
        veSo(4, k);
        k = giay / 10;
        veSo(3, k);
        k = phut % 10;
        veSo(2, k);
        k = phut / 10;
        veSo(1, k);

        //cout quan x
        GotoXY(76, 12 + 3);
        cout << cntx;
        GotoXY(76, 13 + 3);
        cout << cntwinx;
        //cout quan o
        GotoXY(109, 12 + 3);
        cout << cnto;
        GotoXY(109, 13 + 3);
        cout << cntwino;
        GotoXY(_X, _Y);

        

        if (!_kbhit()) {
            setColor(0, 15);
            continue;
        }
        _COMMAND = toupper(_getch());
        playSound();
        //------------------------------------------------------------------------------------------------------------------------
        if (_COMMAND == 'J') {
            saveGame(cnto, cntx, cntwinx, cntwino, _TURN, _A, time, nhanvat, true);
			menu(1);
        }

        //----------------------------------------------------------------------------------------------------------------------------
        if (_COMMAND == 27) {  // ESC to exit
            menu(1);
            return;
        }
        else if (_COMMAND == 'A' || _COMMAND == 75) { MoveLeft();}
        else if (_COMMAND == 'W' || _COMMAND == 72) { MoveUp();}
        else if (_COMMAND == 'S' || _COMMAND == 80) { MoveDown();}
        else if (_COMMAND == 'D' || _COMMAND == 77) { MoveRight();}
        else if (_COMMAND == 'R') { StartGame(name, nhanvat);}

        else if (_COMMAND == 13 || _COMMAND == ' ') {  // Enter key to mark the board
            int player = CheckBoard(_X, _Y);
            if (player != 0) {
                // Set color based on player
                setColor((player == -1) ? 9 : 12, 15); // Blue for X, Red for O
                cout << (player == -1 ? 'X' : 'O');
                if (player != -1) {
                    cnto++;
                    setColor(9, 15);
                    GotoXY(66, 15 + 3);
                    cout << u8"██╗  ██╗";
                    GotoXY(66, 16 + 3);
                    cout << u8"╚██╗██╔╝";
                    GotoXY(66, 17 + 3);
                    cout << u8" ╚███╔╝ ";
                    GotoXY(66, 18 + 3);
                    cout << u8" ██╔██╗ ";
                    GotoXY(66, 19 + 3);
                    cout << u8"██╔╝ ██╗";
                    GotoXY(66, 20 + 3);
                    cout << u8"╚═╝  ╚═╝";
                    setColor(7, 15);

                    GotoXY(98, 15 + 3);
                    cout << u8" ██████╗ ";
                    GotoXY(98, 16 + 3);
                    cout << u8"██╔═══██╗";
                    GotoXY(98, 17 + 3);
                    cout << u8"██║   ██║";
                    GotoXY(98, 18 + 3);
                    cout << u8"██║   ██║";
                    GotoXY(98, 19 + 3);
                    cout << u8"╚██████╔╝";
                    GotoXY(98, 20 + 3);
                    cout << u8" ╚═════╝ ";
                }
                else {
                    cntx++;
                    setColor(12, 15);
                    GotoXY(98, 15 + 3);
                    cout << u8" ██████╗ ";
                    GotoXY(98, 16 + 3);
                    cout << u8"██╔═══██╗";
                    GotoXY(98, 17 + 3);
                    cout << u8"██║   ██║";
                    GotoXY(98, 18 + 3);
                    cout << u8"██║   ██║";
                    GotoXY(98, 19 + 3);
                    cout << u8"╚██████╔╝";
                    GotoXY(98, 20 + 3);
                    cout << u8" ╚═════╝ ";
                    setColor(7, 15);

                    GotoXY(66, 16);
                    GotoXY(66, 15 + 3);
                    cout << u8"██╗  ██╗";
                    GotoXY(66, 16 + 3);
                    cout << u8"╚██╗██╔╝";
                    GotoXY(66, 17 + 3);
                    cout << u8" ╚███╔╝ ";
                    GotoXY(66, 18 + 3);
                    cout << u8" ██╔██╗ ";
                    GotoXY(66, 19 + 3);
                    cout << u8"██╔╝ ██╗";
                    GotoXY(66, 20 + 3);
                    cout << u8"╚═╝  ╚═╝";
                }
                // Reset color
                GotoXY(_X, _Y);
                // Check for win and apply blinking effect if won
                if (CheckWin(player, winningCoords)) {
                    PlaySound(TEXT("518305__mrthenoronha__stage-clear-8-bit"), NULL, SND_FILENAME | SND_ASYNC);
                    ShowCur(0);
                    BlinkWinningLine(winningCoords, player); // Hiệu ứng nhấp nháy dòng chiến thắng
                    GotoXY(0, BOARD_SIZE * 2 + 2);
                    //printf("Nguoi choi %s da thang!\n", player == -1 ? "X" : "O"); // Thông báo người thắng
                    if (player == -1) {
                        P1Win();
                        cntwinx++; // Tăng số trận thắng của X
                    }
                    else {
                        P2Win();
                        cntwino++; // Tăng số trận thắng của O
                    }
                    cntx = 0; // Reset số quân X
                    cnto = 0; // Reset số quân O
                    GotoXY(45, 25);
                    setColor(0, 15);
                    cout << "Press Y to restart or any Key to exit!" << endl;
                    if (_getch() == 'y') { // Nếu nhấn 'y' để tiếp tục
                        system("cls");
                        time =  0;
                        StartGame(name, nhanvat); // Khởi động lại trò chơi
                    }
                    else { // Nếu không
                        ExitGame(); // Thoát trò chơi
                        return;
                    }
                }
                else {
                    if (CheckFull()) {
                        PlaySound(TEXT("518305__mrthenoronha__stage-clear-8-bit"), NULL, SND_FILENAME | SND_ASYNC);
                        PDraw();
                        GotoXY(45, 25);
                        setColor(0, 15);
                        cout << "Press Y to restart or any Key to exit!" << endl;

                        if (_getch() == 'y') { // Nếu nhấn 'y' để tiếp tục
                            system("cls");

                            StartGame(name, nhanvat); // Khởi động lại trò chơi
                        }
                        else { // Nếu không
                            ExitGame(); // Thoát trò chơi
                            return;
                        }
                    }
                }
                // Switch turn after valid move
                _TURN = !_TURN;
            }
        }
        setColor(0, 15);
    }
}
//-----------------------
int CheckWinBot(int player) {
    int score = (player == 1) ? 10 : -10;

    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (_A[i][j].c == player) {
                // Kiểm tra hàng ngang
                if (j + 4 < BOARD_SIZE &&
                    _A[i][j + 1].c == player &&
                    _A[i][j + 2].c == player &&
                    _A[i][j + 3].c == player &&
                    _A[i][j + 4].c == player) {
                    return score;
                }
                // Kiểm tra hàng dọc
                if (i + 4 < BOARD_SIZE &&
                    _A[i + 1][j].c == player &&
                    _A[i + 2][j].c == player &&
                    _A[i + 3][j].c == player &&
                    _A[i + 4][j].c == player) {
                    return score;
                }
                // Kiểm tra đường chéo (xuống)
                if (i + 4 < BOARD_SIZE && j + 4 < BOARD_SIZE &&
                    _A[i + 1][j + 1].c == player &&
                    _A[i + 2][j + 2].c == player &&
                    _A[i + 3][j + 3].c == player &&
                    _A[i + 4][j + 4].c == player) {
                    return score;
                }
                // Kiểm tra đường chéo (lên)
                if (i + 4 < BOARD_SIZE && j - 4 >= 0 &&
                    _A[i + 1][j - 1].c == player &&
                    _A[i + 2][j - 2].c == player &&
                    _A[i + 3][j - 3].c == player &&
                    _A[i + 4][j - 4].c == player) {
                    return score;
                }
            }
        }
    }
    return 0;
}

vector<pair<int, int>> getPotentialMoves() {
    vector<pair<int, int>> moves;

    for (int i = 0; i < BOARD_SIZE; ++i) {
        for (int j = 0; j < BOARD_SIZE; ++j) {
            if (_A[i][j].c == 0) {
                // Chỉ xét các ô gần quân cờ đã có
                for (int dx = -1; dx <= 1; ++dx) {
                    for (int dy = -1; dy <= 1; ++dy) {
                        int nx = i + dx, ny = j + dy;
                        if (nx >= 0 && nx < BOARD_SIZE && ny >= 0 && ny < BOARD_SIZE) {
                            if (_A[nx][ny].c != 0) {
                                moves.push_back({ i, j });
                                break;
                            }
                        }
                    }
                }
            }
        }
    }

    // Sắp xếp nước đi theo mức độ nguy hiểm và tiềm năng
    sort(moves.begin(), moves.end(), [](pair<int, int> a, pair<int, int> b) {
        return evaluateMove(a.first, a.second) > evaluateMove(b.first, b.second);
        });

    return moves;
}

int evaluateMove(int x, int y) {
    int score = 0;
    int center = BOARD_SIZE / 2;

    // Điểm dựa trên khoảng cách đến trung tâm
    score += (center - abs(x - center)) + (center - abs(y - center));

    // Ưu tiên gần các quân cờ hiện có
    for (int dx = -1; dx <= 1; ++dx) {
        for (int dy = -1; dy <= 1; ++dy) {
            int nx = x + dx, ny = y + dy;
            if (nx >= 0 && nx < BOARD_SIZE && ny >= 0 && ny < BOARD_SIZE) {
                if (_A[nx][ny].c == 1) score += 10; // Gần quân bot
                else if (_A[nx][ny].c == -1) score += 8; // Gần quân đối thủ
            }
        }
    }

    return score;
}

int evaluateLine(int x, int y, int dx, int dy) {
    int playerCount = 0, opponentCount = 0;
    bool emptyStart = false, emptyEnd = false;

    for (int k = 0; k < 5; ++k) {
        int nx = x + k * dx, ny = y + k * dy;

        if (nx >= BOARD_SIZE || ny >= BOARD_SIZE || nx < 0 || ny < 0)
            return 0; // Vượt biên, không hợp lệ

        if (_A[nx][ny].c == 1) playerCount++;
        else if (_A[nx][ny].c == -1) opponentCount++;
        else {
            if (k == 0) emptyStart = true;
            if (k == 4) emptyEnd = true;
        }
    }

    // Nếu có cả quân bot và đối thủ trong chuỗi -> không giá trị
    if (playerCount > 0 && opponentCount > 0)
        return 0;

    // Phát hiện chuỗi nguy hiểm
    if (opponentCount == 3 && emptyStart && emptyEnd) return -500; // Chặn ngay
    if (opponentCount == 4 && (emptyStart || emptyEnd)) return -1000; // Nguy hiểm cấp cao

    // Bot đang chiếm ưu thế
    if (playerCount == 4 && (emptyStart || emptyEnd)) return 1000;
    if (playerCount > 0 && opponentCount == 0) return pow(10, playerCount);

    return 0;
}

int evaluate() {
    int score = 0;

    for (int i = 0; i < BOARD_SIZE; ++i) {
        for (int j = 0; j < BOARD_SIZE; ++j) {
            if (_A[i][j].c != 0) {
                // Đánh giá điểm theo từng hướng
                score += evaluateLine(i, j, 1, 0);  // Hàng ngang
                score += evaluateLine(i, j, 0, 1);  // Hàng dọc
                score += evaluateLine(i, j, 1, 1);  // Đường chéo xuống
                score += evaluateLine(i, j, 1, -1); // Đường chéo lên
            }
        }
    }

    return score;
}

const int maxDepth = 2;

int minimax(int depth, bool isMaximizer, int alpha, int beta) {
    if (depth == maxDepth || CheckFull()) return evaluate();

    if (CheckWinBot(-1) == -10) return -1000 + depth;
    if (CheckWinBot(1) == 10) return 1000 - depth;

    vector<pair<int, int>> moves = getPotentialMoves();

    if (isMaximizer) {
        int maxEval = INT_MIN;
        for (auto move : moves) {
            int i = move.first, j = move.second;
            _A[i][j].c = 1;

            // Kiểm tra thắng ngay
            if (CheckWinBot(1) == 10) {
                _A[i][j].c = 0;
                return 1000 - depth;
            }

            int eval = minimax(depth + 1, false, alpha, beta);
            _A[i][j].c = 0;

            maxEval = max(maxEval, eval);
            alpha = max(alpha, eval);
            if (beta <= alpha) break;
        }
        return maxEval;
    }
    else {
        int minEval = INT_MAX;
        for (auto move : moves) {
            int i = move.first, j = move.second;
            _A[i][j].c = -1;

            // Kiểm tra chặn nguy hiểm
            if (CheckWinBot(-1) == -10) {
                _A[i][j].c = 0;
                return -1000 + depth;
            }

            int eval = minimax(depth + 1, true, alpha, beta);
            _A[i][j].c = 0;

            minEval = min(minEval, eval);
            beta = min(beta, eval);
            if (beta <= alpha) break;
        }
        return minEval;
    }
}

// Tìm nước đi tốt nhất cho bot
pair<int, int> findBestMove() {
    int bestValue = INT_MIN;
    pair<int, int> bestMove = { -1, -1 };

    vector<pair<int, int>> moves = getPotentialMoves();

    // Ưu tiên kiểm tra nếu đối thủ sắp thắng
    for (auto& move : moves) {
        int i = move.first, j = move.second;
        _A[i][j].c = -1; // Giả sử đối thủ đánh ở đây

        // Nếu nước đi của đối thủ sẽ dẫn đến thắng ngay
        if (CheckWinBot(-1) == -10) {
            _A[i][j].c = 0; // Reset lại bảng
            return { i, j }; // Chặn ngay nước đi này
        }
        _A[i][j].c = 0; // Reset lại bảng
    }

    // Tiếp tục tìm nước đi tốt nhất bằng minimax
    for (auto& move : moves) {
        int i = move.first, j = move.second;
        _A[i][j].c = 1; // Bot đánh

        // Nếu nước đi dẫn đến thắng ngay lập tức
        if (CheckWinBot(1) == 10) {
            _A[i][j].c = 0; // Reset lại bảng
            return { i, j }; // Chọn nước đi thắng ngay
        }

        int moveValue = minimax(0, false, INT_MIN, INT_MAX);
        _A[i][j].c = 0; // Reset lại bảng

        if (moveValue > bestValue) {
            bestMove = { i, j };
            bestValue = moveValue;
        }
    }

    return bestMove;
}

//Vòng lặp chính của trò chơi theo bot
void GameLoopBot(const string name, int a, pair<string, string> nhanvat) {
    int cntx = 0, cntwinx = 0;
    int cnto = 0, cntwino = 0;
    int time = 0;
    int k = 0;
    int giay;
    int phut;
    int dem = 0;
    StartGame(name, nhanvat);
    ResetData();
    if (a != -1) {
        ifstream fi;
        string nameFile = "loadver" + to_string(a) + ".txt";
        fi.open(nameFile);
        fi >> nhanvat.first >> nhanvat.second;
        fi >> cnto >> cntx;
        fi >> cntwinx >> cntwino;
        fi >> _TURN;
        for (int i = 0; i < BOARD_SIZE; i++) {
            for (int j = 0; j < BOARD_SIZE; j++) {
                fi >> _A[i][j].c;
            }
        }
        fi >> time;
        fi.close();

        for (int i = 0; i < BOARD_SIZE; i++) {
            for (int j = 0; j < BOARD_SIZE; j++) {
                if (_A[i][j].c == -1) {
                    GotoXY(_A[i][j].x, _A[i][j].y);
                    setColor(9, 15);
                    cout << "X";
                    setColor(0, 15);
                }
                else if (_A[i][j].c == 1) {
                    GotoXY(_A[i][j].x, _A[i][j].y);
                    setColor(12, 15);
                    cout << "O";
                    setColor(0, 15);
                }
            }
        }
    }
    vector<pair<int, int>> winningCoords;
    while (true) {

        dem += 100;
        Sleep(100);

        if (dem == 1000) {
            dem = 0;
            time++;
        }
        giay = time % 60;
        phut = time / 60;

        k = giay % 10;
        veSo(4, k);
        k = giay / 10;
        veSo(3, k);
        k = phut % 10;
        veSo(2, k);
        k = phut / 10;
        veSo(1, k);

        //cout quan x
        GotoXY(76, 12 + 3);
        cout << cntx;
        GotoXY(76, 13 + 3);
        cout << cntwinx;
        //cout quan o
        GotoXY(109, 12 + 3);
        cout << cnto;
        GotoXY(109, 13 + 3);
        cout << cntwino;
        GotoXY(_X, _Y);



        if (!_kbhit()) {
            setColor(0, 15);
            continue;
        }
        if (_TURN == true) {
            _COMMAND = toupper(_getch());
            playSound();
        }
        //------------------------------------------------------------------------------------------------------------------------
        if (_COMMAND == 'J') {
            saveGame(cnto, cntx, cntwinx, cntwino, _TURN, _A, time, nhanvat, false);
            menu(1);
        }
        if (_COMMAND == 27) {  
            menu(1);
            return;
        }
        else if (_COMMAND == 'A' || _COMMAND == 75) { MoveLeft();}
        else if (_COMMAND == 'W' || _COMMAND == 72) { MoveUp();}
        else if (_COMMAND == 'S' || _COMMAND == 80) { MoveDown();}
        else if (_COMMAND == 'D' || _COMMAND == 77) { MoveRight();}
        else if (_COMMAND == 'R') { StartGame(name, nhanvat);}
        else if (_COMMAND == 13 || _TURN == false || _COMMAND == ' ') {
            if (_TURN == false) {
                pair<int, int> botMove = findBestMove(); 
                _X = _A[botMove.first][botMove.second].x;
                _Y = _A[botMove.first][botMove.second].y;
                GotoXY(_X, _Y);
            }
            int player = CheckBoard(_X, _Y);
            if (player != 0) {
                setColor((player == -1) ? 9 : 12, 15);
                cout << (player == -1 ? 'X' : 'O');
                if (player != -1) {
                    cnto++;
                    setColor(9, 15);
                    GotoXY(66, 15 + 3);
                    cout << u8"██╗  ██╗";
                    GotoXY(66, 16 + 3);
                    cout << u8"╚██╗██╔╝";
                    GotoXY(66, 17 + 3);
                    cout << u8" ╚███╔╝ ";
                    GotoXY(66, 18 + 3);
                    cout << u8" ██╔██╗ ";
                    GotoXY(66, 19 + 3);
                    cout << u8"██╔╝ ██╗";
                    GotoXY(66, 20 + 3);
                    cout << u8"╚═╝  ╚═╝";
                    setColor(7, 15);

                    GotoXY(98, 15 + 3);
                    cout << u8" ██████╗ ";
                    GotoXY(98, 16 + 3);
                    cout << u8"██╔═══██╗";
                    GotoXY(98, 17 + 3);
                    cout << u8"██║   ██║";
                    GotoXY(98, 18 + 3);
                    cout << u8"██║   ██║";
                    GotoXY(98, 19 + 3);
                    cout << u8"╚██████╔╝";
                    GotoXY(98, 20 + 3);
                    cout << u8" ╚═════╝ ";
                }
                else {
                    cntx++;
                    setColor(12, 15);
                    GotoXY(98, 15 + 3);
                    cout << u8" ██████╗ ";
                    GotoXY(98, 16 + 3);
                    cout << u8"██╔═══██╗";
                    GotoXY(98, 17 + 3);
                    cout << u8"██║   ██║";
                    GotoXY(98, 18 + 3);
                    cout << u8"██║   ██║";
                    GotoXY(98, 19 + 3);
                    cout << u8"╚██████╔╝";
                    GotoXY(98, 20 + 3);
                    cout << u8" ╚═════╝ ";
                    setColor(7, 15);

                    GotoXY(66, 16);
                    GotoXY(66, 15 + 3);
                    cout << u8"██╗  ██╗";
                    GotoXY(66, 16 + 3);
                    cout << u8"╚██╗██╔╝";
                    GotoXY(66, 17 + 3);
                    cout << u8" ╚███╔╝ ";
                    GotoXY(66, 18 + 3);
                    cout << u8" ██╔██╗ ";
                    GotoXY(66, 19 + 3);
                    cout << u8"██╔╝ ██╗";
                    GotoXY(66, 20 + 3);
                    cout << u8"╚═╝  ╚═╝";
                }
                // Reset color
                GotoXY(_X, _Y);
                // Check for win and apply blinking effect if won
                if (CheckWin(player, winningCoords)) {
                    PlaySound(TEXT("518305__mrthenoronha__stage-clear-8-bit"), NULL, SND_FILENAME | SND_ASYNC);
                    ShowCur(0);
                    BlinkWinningLine(winningCoords, player); // Hiệu ứng nhấp nháy dòng chiến thắng
                    GotoXY(0, BOARD_SIZE * 2 + 2);
                    //printf("Nguoi choi %s da thang!\n", player == -1 ? "X" : "O"); // Thông báo người thắng
                    if (player == -1) {
                        P1Win();
                        cntwinx++; // Tăng số trận thắng của X
                    }
                    else {
                        P2Win();
                        cntwino++; // Tăng số trận thắng của O
                    }
                    cntx = 0; // Reset số quân X
                    cnto = 0; // Reset số quân O
                    GotoXY(45, 25);
                    setColor(0, 15);
                    cout << "Press Y to restart or any Key to exit!" << endl;
                    if (_getch() == 'y') { // Nếu nhấn 'y' để tiếp tục
                        system("cls");
                        time = 0;
                        StartGame(name, nhanvat);
                    }
                    else { // Nếu không
                        ExitGame(); // Thoát trò chơi
                        return;
                    }
                }
                else {
                    if (CheckFull()) {
                        PlaySound(TEXT("518305__mrthenoronha__stage-clear-8-bit"), NULL, SND_FILENAME | SND_ASYNC);
                        PDraw();
                        GotoXY(45, 25);
                        setColor(0, 15);
                        cout << "Press Y to restart or any Key to exit!" << endl;

                        if (_getch() == 'y') { // Nếu nhấn 'y' để tiếp tục
                            system("cls");

                            StartGame(name, nhanvat); // Khởi động lại trò chơi
                        }
                        else { // Nếu không
                            ExitGame(); // Thoát trò chơi
                            return;
                        }
                    }
                }
                _TURN = !_TURN;
            }
        }
        setColor(0, 15);
    }
}
