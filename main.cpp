#include <iostream>
#include <windows.h>
#include <ctime>

using namespace std;

string notes[9] = {"F","G","A","B","C","D","E","F","G"};

void playNote(int n) {
    int freq[9] = {349,392,440,493,523,587,659,698,784};
    Beep(freq[n], 300);
}


void title() {
    system("cls");
    cout << "=====================================================\n";
    cout << "                                                     \n";
    cout << "                 MUZLO NAVAL                         \n";
    cout << "                                                     \n";
    cout << "=====================================================\n\n";

    cout << "            B   R   B   R   P                       \n";
    cout << "        Y                       A                  \n";
    cout << "            M   I   P   A   T                       \n\n";

    cout << "              NOTE TRAINER GAME                      \n\n";

    cout << "          >>> PRESS ENTER TO START <<<               \n";
}
void clef() {
    cout << "            @@@\n";
    cout << "           @   @\n";
    cout << "          @     @\n";
    cout << "           @   @\n";
    cout << "            @@@\n";
}
void drawNote(int n) {
    system("cls");

    cout << "=====================================================\n";
    cout << "                   NOTE TRAINER                      \n";
    cout << "=====================================================\n\n";

    clef();
    cout << "\n";

    for(int i = 8; i >= 0; i--) {

        bool isLine = (i % 2 == 0);
        bool isNote = (i == n);

        if(isNote) {
            if(n >= 4) {
                // ножка вниз
                if(isLine)
                    cout << "----------|@@@-----------------------------\n";
                else
                    cout << "          |@@@                            \n";
            } else {
                if(isLine)
                    cout << "--------@@@|-------------------------------\n";
                else
                    cout << "        @@@|                              \n";
            }
        }
        else {
            if(isLine)
                cout << "-------------------------------------------\n";
            else
                cout << "                                           \n";
        }
    }

    cout << "\n";
}
void generateOptions(int correct, int opt[4]) {
    opt[0] = correct;

    for(int i = 1; i < 4; i++) {
        int r;
        bool ok;
        do {
            ok = true;
            r = rand() % 9;
            for(int j = 0; j < i; j++)
                if(opt[j] == r) ok = false;
        } while(!ok);

        opt[i] = r;
    }

    for(int i = 0; i < 4; i++) {
        int j = rand() % 4;
        swap(opt[i], opt[j]);
    }
}
void game() {
    int answer;

    while(true) {
        int correct = rand() % 9;

        drawNote(correct);
        playNote(correct);

        int opt[4];
        generateOptions(correct, opt);

        cout << "WHAT NOTE IS THIS?\n\n";

        for(int i = 0; i < 4; i++) {
            cout << "   " << i+1 << ") " << notes[opt[i]] << "   ";
        }

        cout << "\n\nCHOOSE (1-4): ";
        cin >> answer;

        if(opt[answer-1] == correct) {
            cout << "\nCORRECT!\n";
            Beep(900,200);
            Sleep(800);
        } else {
            cout << "\nWRONG!\n";
            Beep(200,500);
            Sleep(1200);
            return;
        }
    }
}

int main() {
    srand(time(0));

    while(true) {
        title();
        cin.get();

        game();
    }

    return 0;
}
