#include "utility.h"
void option() {
    ShowBlinkingCursor(false);
    string a[10] = { "PLAYER WITH PLAYER ","PLAY WITH BOT" };
    int ad_x, ad_y, kk = 0, x_new, kk_new, cc = 7;
    ad_x = 29;
    ad_y = 3;
    int i = 0;
    int x = 0 + ad_x, y = 1 + ad_y, w = 20, h = 6, t_color = 2, b_color = 240, sl = 6;
    int b_lcolor = 224;
    box(x, y + (i * h) + i, w, h, t_color, b_color, a[1]);
    thanh_sang(x + 1, y + 1, w - 2, h - 2, t_color, b_lcolor, a[i + kk]);
    x = 37 + ad_x;
    box(x, y + (i * h) + i, w, h, t_color, b_color, a[1]);
    //------------------------------------------------------------------------------------------
    ifstream in1;
    in1.open("PVP.txt", ios::in);
    an_ve(32, 12, in1);
    in1.close();
    ifstream in2;
    in2.open("BOT.txt", ios::in);
    an_ve(70, 12, in2);
    in2.close();
    void an_ve(int x, int y, ifstream & Car1);
    void an_ve(int x, int y, ifstream & Car2);


    //-----------------------------------------------------------------------------------------
    /*thanh_sang(x + 1, y + 1 + (kk * 3), w - 2, h - 2, t_color, b_lcolor, a[i + kk]);*/
    x_new = ad_x;
    x = x_new;
    kk_new = kk;
    bool kt = false;
    while (true) {
        if (kt == true) {

            thanh_sang(x_new + 1, y + 1, w - 2, h - 2, t_color, b_lcolor, a[i + kk_new]);
            thanh_sang(x + 1, y + 1, w - 2, h - 2, t_color, 240, a[i + kk]);

            x = x_new;
            kk = kk_new;
            kt = false;
        }
        if (_kbhit()) {
            char bien = _getch();
            playSound();
            if ((bien == 'a' || bien == 75) && (x_new - 37 == ad_x)) {
                kt = true;
                x_new = x_new - 37;
                kk_new--;
                cc--;
            }
            else if ((bien == 'd' || bien == 77) && (x_new + 37 == ad_x + 37)) {
                kt = true;
                x_new = x_new + 37;
                kk_new++;
                cc++;
            }
            else if (bien == 13) {

                menu_tinh(cc);
                break;

            }
            else if (bien == 27) {

                menu(1);
            }
        }


    }

}
