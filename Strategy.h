#pragma once
#include <string>

using namespace std;

class MoveStrategy {
public:
    virtual ~MoveStrategy() = default;
    virtual int makeMove(const int enemyMoveCounts[5]) = 0;                                                                                                                                                 
    virtual string getName() const = 0;
};

class RandomStrategy : public MoveStrategy {
public:
    int makeMove(const int enemyMoveCounts[5]) override;
    string getName() const override { return "[Случайность]"; }
};

class AnalyticalStrategy : public MoveStrategy {
public:
    int makeMove(const int enemyMoveCounts[5]) override;
    string getName() const override { return "[Анализ]"; }
};