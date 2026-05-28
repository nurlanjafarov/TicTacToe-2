#include <iostream>
#include <conio.h>
#include <ctime>

using namespace std;

struct Oyun {

    char cedvel[3][3];
    int secili_setir = 0;
    int secili_sutun = 0;
    char cari_oyuncu = 'X';
};

void Cedvel_temizle(Oyun& oyun) {

    for (int i = 0; i < 3; i++) {

        for (int j = 0; j < 3; j++) {

            oyun.cedvel[i][j] = ' ';
        }
    }
}

void Cedvel_goster(Oyun& oyun) {

    system("cls");

    cout << "Oxlarla hereket et, ENTER bas sec." << endl << endl;

    for (int i = 0; i < 3; i++) {

        for (int j = 0; j < 3; j++) {

            if (i == oyun.secili_setir && j == oyun.secili_sutun) {

                cout << "[";
                cout << oyun.cedvel[i][j];
                cout << "]";
            }

            else {

                cout << " ";
                cout << oyun.cedvel[i][j];
                cout << " ";
            }

            if (j < 2) {
                cout << "|";
            }
        }

        cout << endl;

        if (i < 2) {
            cout << "---+---+---" << endl;
        }
    }

    cout << endl;
}

bool Qalib_yoxla(Oyun& oyun, char isare) {

    for (int i = 0; i < 3; i++) {

        if (oyun.cedvel[i][0] == isare &&
            oyun.cedvel[i][1] == isare &&
            oyun.cedvel[i][2] == isare) {

            return true;
        }

        if (oyun.cedvel[0][i] == isare &&
            oyun.cedvel[1][i] == isare &&
            oyun.cedvel[2][i] == isare) {

            return true;
        }
    }

    if (oyun.cedvel[0][0] == isare &&
        oyun.cedvel[1][1] == isare &&
        oyun.cedvel[2][2] == isare) {

        return true;
    }

    if (oyun.cedvel[0][2] == isare &&
        oyun.cedvel[1][1] == isare &&
        oyun.cedvel[2][0] == isare) {

        return true;
    }

    return false;
}

bool Beraberlik_yoxla(Oyun& oyun) {

    for (int i = 0; i < 3; i++) {

        for (int j = 0; j < 3; j++) {

            if (oyun.cedvel[i][j] == ' ') {
                return false;
            }
        }
    }

    return true;
}

void Oyuncu_hereketi(Oyun& oyun) {

    while (true) {

        Cedvel_goster(oyun);

        int duyme = _getch();

        if (duyme == 224) {

            duyme = _getch();

            if (duyme == 72 && oyun.secili_setir > 0) {
                oyun.secili_setir--;
            }

            else if (duyme == 80 && oyun.secili_setir < 2) {
                oyun.secili_setir++;
            }

            else if (duyme == 75 && oyun.secili_sutun > 0) {
                oyun.secili_sutun--;
            }

            else if (duyme == 77 && oyun.secili_sutun < 2) {
                oyun.secili_sutun++;
            }
        }

        else if (duyme == 13) {

            if (oyun.cedvel[oyun.secili_setir][oyun.secili_sutun] == ' ') {

                oyun.cedvel[oyun.secili_setir][oyun.secili_sutun] = oyun.cari_oyuncu;
                break;
            }
        }
    }
}

void CPU_hereketi(Oyun& oyun) {

    int setir;
    int sutun;

    while (true) {

        setir = rand() % 3;
        sutun = rand() % 3;

        if (oyun.cedvel[setir][sutun] == ' ') {

            oyun.cedvel[setir][sutun] = 'O';
            break;
        }
    }
}

void Oyuncu_deyis(Oyun& oyun) {

    if (oyun.cari_oyuncu == 'X') {
        oyun.cari_oyuncu = 'O';
    }

    else {
        oyun.cari_oyuncu = 'X';
    }
}

int main() {

    srand(time(0));

    Oyun oyun;

    Cedvel_temizle(oyun);

    int secim;

    cout << "1. Multiplayer" << endl;
    cout << "2. CPU qarsi" << endl;
    cout << "Secim et: ";
    cin >> secim;

    while (true) {

        if (secim == 1) {

            Oyuncu_hereketi(oyun);
        }

        else if (secim == 2) {

            if (oyun.cari_oyuncu == 'X') {

                Oyuncu_hereketi(oyun);
            }

            else {

                CPU_hereketi(oyun);
            }
        }

        if (Qalib_yoxla(oyun, oyun.cari_oyuncu)) {

            Cedvel_goster(oyun);

            cout << oyun.cari_oyuncu << " qalib geldi" << endl;
            break;
        }

        if (Beraberlik_yoxla(oyun)) {

            Cedvel_goster(oyun);

            cout << "Oyun beraber bitdi" << endl;
            break;
        }

        Oyuncu_deyis(oyun);
    }

    return 0;
}