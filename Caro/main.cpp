#pragma execution_character_set("utf-8") 
#include "utility.h"
#pragma comment(lib, "winmm.lib")
using namespace std;

_POINT _A[BOARD_SIZE][BOARD_SIZE]; 
bool _TURN; 
int _COMMAND; 
int _X, _Y;  

int main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    ResetVolume();
    //PlaySound(TEXT("pianos-by-jtwayne-7-174717.wav"), NULL, SND_FILENAME | SND_ASYNC);
    mciSendStringA("play flat-8-bit-gaming-music-instrumental-211547.mp3 repeat", NULL, 0, NULL);
    mciSendStringA("setaudio flat-8-bit-gaming-music-instrumental-211547.mp3 volume to 333", NULL, 0, NULL);
    loadnameFile();
    SetConsoleOutputCP(CP_UTF8);
    system("Color F0");
    FixConsoleWindow();
    menu(1);
    system("pause");
    return 0;
}
