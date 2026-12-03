#include "Strategy.h"
#include "GameRules.h"
#include <cstdlib>

using namespace std;

int RandomStrategy::makeMove(const int enemyMoveCounts[5]) {
    return rand() % 5;
}

int AnalyticalStrategy::makeMove(const int enemyMoveCounts[5]) {
    //самый частый жест среди всех предыдущих ходов
    int mostFrequent = 0;
    int maxCount = 0;
    for (int g = 0; g < 5; ++g) {
        if (enemyMoveCounts[g] > maxCount) {
            maxCount = enemyMoveCounts[g];
            mostFrequent = g;
        }
    }

    //еще никто не ходил выбираем случайно
    if (maxCount == 0) {
        return rand() % 5;
    }

    //первый попавшийся жест, который побеждает самый частый ход
    for (int g = 0; g < 5; ++g) {
        if (WIN_MATRIX[g][mostFrequent]) {
            return g;
        }
    }

    return rand() % 5;
}