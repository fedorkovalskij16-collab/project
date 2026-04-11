#include <iostream>
#include <windows.h> // Для Beep, Sleep и системных вызовов
#include <ctime>
#include <string>
#include <vector>
#include <algorithm>

using namespace std;

// Глобальные данные для работы программы
string notes[] = { "E", "F", "G", "A", "B", "C", "D", "E", "F" };
int freqBase[] = { 329, 349, 392, 440, 493, 523, 587, 659, 698 };
int combo = 0;

// Структура вопроса: объединяет графику, звук и логику
struct Question {
    int index;
    int type; // 0 - чисто, 1 - диез (#), 2 - бемоль (b)

    // Возвращает текстовое имя ноты для вариантов ответа
    string getName() {
        if (type == 1) { return notes[index] + "#"; }
        if (type == 2) { return notes[index] + "b"; }
        return notes[index];
    }

    // Рассчитывает частоту звука (математика равномерно темперированного строя)
    int getFreq() {
        if (type == 1) { return (int)(freqBase[index] * 1.05946); } // Повышение на полутон
        if (type == 2) { return (int)(freqBase[index] / 1.05946); } // Понижение на полутон
        return freqBase[index];
    }
};

// Функция отрисовки начального экрана
void mainMenu() {
    system("cls");
    system("color 0B"); 
    cout << "\n\n    ###########################################\n";
    cout << "    #                                         #\n";
    cout << "    #          MUZLO NAVAL:BRAINROT EDITION   #\n";
    cout << "    #                                         #\n";
    cout << "    ###########################################\n\n";
    cout << "    >>> НАЖМИ [ENTER] ЧТОБЫ НАЧАТЬ <<<";
    cin.ignore(cin.rdbuf()->in_avail());
    cin.get();
    system("color 0F");
}

// Функция отрисовки нотного стана (ASCII-графика)
void drawFrame(Question q) {
    system("cls");
    cout << "  [ COMBO: " << combo << " ]   [ 0 - ПОВТОР ЗВУКА ]\n";
    cout << " ___________________________________________________\n\n";

    for (int i = 10; i >= -2; i--) {
        bool isLine = (i % 2 == 0 && i >= 0 && i <= 8);
        for (int row = 0; row < 2; row++) {
            string line = isLine ? "---------------------------------------------------" : "                                                   ";
            if (i == q.index) {
                if (q.type == 1) { line.replace(16, 2, "##"); } // Рисуем диез
                if (q.type == 2) { line.replace(17, 1, "b"); }  // Рисуем бемоль
                if (row == 0) { line.replace(20, 8, " /####\\ "); }
                if (row == 1) { line.replace(20, 8, " \\####/ "); }
            }
            // Отрисовка штиля (палочки) по музыкальным правилам
            if (q.index < 5) {
                if (i > q.index && i <= q.index + 5 && row == 0) { line.replace(27, 1, "|"); }
            } else {
                if (i < q.index && i >= q.index - 5 && row == 0) { line.replace(20, 1, "|"); }
            }
            cout << " " << line << endl;
        }
    }
    cout << " ___________________________________________________\n";
}

// Основная логика игры
void game() {
    while (true) {
        Question correct;
        correct.index = rand() % 9;
        correct.type = rand() % 3;

        // Генерация 4 уникальных вариантов ответа
        vector<string> options;
        options.push_back(correct.getName());
        while (options.size() < 4) {
            int rIdx = rand() % 9;
            int rType = rand() % 3;
            string candidate = notes[rIdx];
            if (rType == 1) candidate += "#";
            if (rType == 2) candidate += "b";
            if (find(options.begin(), options.end(), candidate) == options.end()) {
                options.push_back(candidate);
            }
        }
        random_shuffle(options.begin(), options.end());

        // Цикл ожидания ответа на одну ноту
        while (true) {
            drawFrame(correct);
            Beep(correct.getFreq(), 2000); // Тягучий звук на 2 секунды

            cout << "\n  КАКАЯ ЭТО НОТА?\n\n";
            for (int i = 0; i < 4; i++) {
                cout << "  (" << i + 1 << ") " << options[i] << "    ";
            }
            cout << "\n\n  Выбор: ";

            string input;
            cin >> input;
            if (input == "0") continue; // Повтор звука

            int choice = atoi(input.c_str()); // Безопасное приведение к числу
            if (choice < 1 || choice > 4) continue;

            if (options[choice - 1] == correct.getName()) {
                combo++;
                system("color 2F");
                cout << "\n  [ КРАСАВА! ]";
                Beep(1200, 200);
                Sleep(500);
                system("color 0F");
                break; // Переход к следующей ноте
            } else {
                system("color 4F");
                cout << "\n  [ ЛОХ! ] Это была " << correct.getName();
                Beep(150, 1000); // Низкий звук ошибки
                Sleep(1500);
                combo = 0; // Сброс счета
                system("color 0F");
                break; // Продолжение игры
            }
        }
    }
}

int main() {
    setlocale(LC_ALL, "Russian");
    srand(static_cast<unsigned>(time(0))); // Инициализация ГСЧ
    
    mainMenu(); 
    game();     
    
    return 0;
}

