#include "Player.h"
#include <iostream>

using namespace std;

int HumanPlayer::chooseGesture(const int enemyMoveCounts[5]) {
    int choice = -1;
    while (true) {
        cout << "\n" << name << ", выберите жест (0-Камень, 1-Ножницы, 2-Бумага, 3-Ящерица, 4-Спок): ";
        cin >> choice;
        if (!cin.fail() && choice >= 0 && choice <= 4) {
            return choice;
        }
        cout << "Ошибка! Введите число от 0 до 4.\n";
        cin.clear();
        cin.ignore(10000, '\n');
    }
}

shared_ptr<Player> PlayerFactory::createPlayer(int type, const string& name) {
    if (type == 1) {
        return make_shared<HumanPlayer>(name);
    }
    if (type == 2) {
        return make_shared<BotPlayer>(name, make_shared<RandomStrategy>());
    }
    return make_shared<BotPlayer>(name, make_shared<AnalyticalStrategy>());
}