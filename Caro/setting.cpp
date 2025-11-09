#include "utility.h"
using namespace std;
#pragma comment(lib, "winmm.lib")
DWORD currentVolume = 0xFFFF; // Start with full volume

extern int cnt = 1;

void SetVolume(DWORD volume) {
    // The volume parameter is a DWORD value with the high-order word containing the left-channel volume setting
    // and the low-order word containing the right-channel setting.
    // A value of 0xFFFF represents full volume, and a value of 0x0000 is silence.
    waveOutSetVolume(0, volume);
}

void ResetVolume() {
    const uint16_t DEFAULT_VOLUME = (0xFFFF * 33) / 100; // Tính 33% của 0xFFFF
    currentVolume = DEFAULT_VOLUME;
    SetVolume(currentVolume);
}

void IncreaseVolume() {
    const uint16_t STEP = (0xFFFF * 33) / 100; // Bước tăng/giảm tương đương 33%
    const uint16_t MAX_VOLUME = 0xFFFF;       // Giá trị tối đa

    currentVolume = (currentVolume + STEP > MAX_VOLUME) ? MAX_VOLUME : currentVolume + STEP;
    SetVolume(currentVolume);
}

void DecreaseVolume() {
    const uint16_t STEP = (0xFFFF * 33) / 100; // Bước tăng/giảm tương đương 33%
    const uint16_t MIN_VOLUME = 0x0000;       // Giá trị tối thiểu

    currentVolume = (currentVolume < STEP) ? MIN_VOLUME : currentVolume - STEP;
    SetVolume(currentVolume);
}


void ToggleMute() {
    static bool isMuted = false;
    if (isMuted) {
        SetVolume(currentVolume); // Restore the previous volume
    }
    else {
        SetVolume(0x0000); // Mute volume
    }
    isMuted = !isMuted;
}

void drawVolume(int x) {
    x = abs(x);
    ifstream fi;
    if (x == 1) {
        fi.open("volume1.txt");
        drawPixel(fi, 52, 12);
        fi.close();
    }
    else if (x == 2) {
        fi.open("volume2.txt");
        drawPixel(fi, 52, 12);
        fi.close();
    }
    else if (x == 3) {
        fi.open("volume3.txt");
        drawPixel(fi, 52, 12);
        fi.close();
    }
    else if (x == 0) {
        fi.open("volumeMute.txt");
        drawPixel(fi, 52, 12);
        fi.close();
    }
}
void Setting() {
    system("cls");
    system("Color F0");
    //ShowCur(0);

    bool key = false;
    ifstream fi;

    fi.open("boardSetting.txt");
    drawPixel(fi, 27, 3);
    fi.close();

    setColor(0, 15);
    GotoXY(33, 5);
    cout << u8"███████╗███████╗████████╗████████╗██╗███╗   ██╗ ██████╗ " << endl;
    GotoXY(33, 6);
    cout << u8"██╔════╝██╔════╝╚══██╔══╝╚══██╔══╝██║████╗  ██║██╔════╝ " << endl;
    GotoXY(33, 7);
    cout << u8"███████╗█████╗     ██║      ██║   ██║██╔██╗ ██║██║  ███╗" << endl;
    GotoXY(33, 8);
    cout << u8"╚════██║██╔══╝     ██║      ██║   ██║██║╚██╗██║██║   ██║" << endl;
    GotoXY(33, 9);
    cout << u8"███████║███████╗   ██║      ██║   ██║██║ ╚████║╚██████╔╝" << endl;
    GotoXY(33, 10);
    cout << u8"╚══════╝╚══════╝   ╚═╝      ╚═╝   ╚═╝╚═╝  ╚═══╝ ╚═════╝ " << endl;

    drawVolume(cnt % 4);
    int x;
    setColor(4, 15);
    GotoXY(45, 26);
    cout << ">> Press ENTER or ESC to back << ";
    setColor(0, 15);
    int l = 1;
    int u = 2;
    
    while (true) {
        if (isplaying) {
            setColor(10, 15);
            GotoXY(52, 20);
            cout << "Sound effect: ON ";
            setColor(0, 15);
        }
        else {
            setColor(10, 15);
            GotoXY(52, 20);
            cout << "Sound effect: OFF";
            setColor(0, 15);
        }
        if (l == 1) {
            drawPixel("contro.txt", 43, 14);
            drawPixel("trang.txt", 43, 19);
        }
        else if (l == 2) {
            drawPixel("contro.txt", 43, 19);
            drawPixel("trang.txt", 43, 14);
        }
        x = _getch();
        playSound();
        if (x == 's') {
            l = 2;
        }
        else if (x == 'w') {
            l = 1;
        }
        if (l == 1) {
            if (x == 'd') {
                if (cnt < 3 && cnt > -1) {
                    amluong += 333;
                    string a = "setaudio flat-8-bit-gaming-music-instrumental-211547.mp3 volume to " + to_string(amluong);
                    mciSendStringA(a.c_str(), NULL, 0, NULL);
                    cnt++;
                }
            }
            else if (x == 'a') {
                if (cnt > 0 && cnt < 4) {
                    amluong -= 333;
                    string a = "setaudio flat-8-bit-gaming-music-instrumental-211547.mp3 volume to " + to_string(amluong);
                    mciSendStringA(a.c_str(), NULL, 0, NULL);
                    cnt--;
                }
            }

            drawVolume(cnt % 4);
        }
        if (l == 2) {
            if (x == 'd' && u < 2) {
                u++;
                isplaying = true;
            }
            else if (x == 'a' && u > 1)
            {
                u--;
                isplaying = false;
            }
        }
        if (x == 27 || x == 13) {
            menu(4);
            break;
        }

        GotoXY(0, 0);
    }
}
