#include <iostream>
#include <vector>
#include <memory>
#include <ctime>
#include "GameRules.h"
#include "Player.h"

using namespace std;

int main() {
    setlocale(LC_ALL, "Russian");
    srand(static_cast<unsigned int>(time(nullptr)));

    cout << "КАМЕНЬ, НОЖНИЦЫ, БУМАГА, ЯЩЕРИЦА, СПОК\n";

    // Создание 3 игроков через фабрику
    vector<shared_ptr<Player>> players;
    for (int i = 1; i <= 3; ++i) {
        cout << "\nНастройка игрока " << i << "\n";
        cout << "Введите имя: ";
        string name;
        cin >> name;

        int type = 0;
        while (true) {
            cout << "Тип (1-Человек, 2-Бот [Случайность], 3-Бот [Анализ]): ";
            cin >> type;
            if (!cin.fail() && type >= 1 && type <= 3) break;
            cout << "Некорректный ввод!\n";
            cin.clear();
            cin.ignore(10000, '\n');
        }

        players.push_back(PlayerFactory::createPlayer(type, name));
    }

    // Статистика выпавших жестов для аналитического бота
    int moveHistoryCounts[5] = {0, 0, 0, 0, 0};

    // Изначально в игре участвуют все трое
    vector<int> activePlayers = {0, 1, 2};
    int step = 1;
    bool duelStarted = false;

    while (true) {
        if (step > 1) {
            if (activePlayers.size() == 2) {
                duelStarted = true;
                cout << "\nДУЭЛЬ до победы ("
                     << players[activePlayers[0]]->getName() << " vs " << players[activePlayers[1]]->getName() << ")\n";
            } else {
                cout << "\nПЕРЕИГРОВКА\n";
            }
        }

        vector<int> moves(activePlayers.size());

        // Ходят только оставшиеся в игре участники
        for (size_t i = 0; i < activePlayers.size(); ++i) {
            int pIdx = activePlayers[i];
            moves[i] = players[pIdx]->chooseGesture(moveHistoryCounts);
        }

        cout << "\nХоды:\n";
        for (size_t i = 0; i < activePlayers.size(); ++i) {
            int pIdx = activePlayers[i];
            cout << " - " << players[pIdx]->getName() << ": " 
                 << GESTURE_NAMES[moves[i]] << "\n";
        }

        // Обновляем статистику выпавших жестов сразу после броска
        for (size_t i = 0; i < moves.size(); ++i) {
            moveHistoryCounts[moves[i]]++;
        }

        // Попарный подсчет побед среди активных участников
        vector<int> localPts(activePlayers.size(), 0);
        int maxPts = 0;

        for (size_t i = 0; i < activePlayers.size(); ++i) {
            for (size_t j = 0; j < activePlayers.size(); ++j) {
                if (WIN_MATRIX[moves[i]][moves[j]]) {
                    localPts[i]++;
                }
            }
            if (localPts[i] > maxPts) {
                maxPts = localPts[i];
            }
        }

        // Отбираем тех, кто набрал максимальное число побед в этой стычке
        vector<int> nextActive;
        for (size_t i = 0; i < activePlayers.size(); ++i) {
            if (localPts[i] == maxPts) {
                nextActive.push_back(activePlayers[i]);
            }
        }

        // Определился единственный победитель
        if (nextActive.size() == 1) {
            int winnerIdx = nextActive[0];
            if (!duelStarted) {
                players[winnerIdx]->addScore(maxPts);
            }
            if (duelStarted) {
                cout << "\nПОБЕДИТЕЛЬ ИГРЫ (по итогам дуэли): " << players[winnerIdx]->getInfo() << "\n";
            } else {
                cout << "\nПОБЕДИТЕЛЬ ИГРЫ (очков набрано: "
                     << players[winnerIdx]->getScore() << "): " << players[winnerIdx]->getInfo() << "\n";
            }
            break;
        }

        // Выжили двое из трёх — проигравший выбывает, начинается дуэль
        if (nextActive.size() < activePlayers.size()) {
            cout << ">>> Проигравший выбывает! Остаются двое на дуэль.\n";
            activePlayers = nextActive;
        } else {
            // Полная ничья между всеми активными участниками
            cout << ">>> Ничья! Переигрываем.\n";
        }

        step++;
    }

    return 0;
}


