#pragma once
#include "Strategy.h"
#include <string>
#include <memory>

using namespace std;

//базовый класс игрока
class Player {
protected:
    string name;
    int score = 0;
public:
    Player(const string& playerName) : name(playerName) {}
    virtual ~Player() = default;

    virtual int chooseGesture(const int enemyMoveCounts[5]) = 0;
    virtual string getInfo() const = 0;

    string getName() const { return name; }
    int getScore() const { return score; }
    void addScore(int pts) { score += pts; }
};

//живой игрок
class HumanPlayer : public Player {
public:
    HumanPlayer(const string& playerName) : Player(playerName) {} //передаёт имя в конструктор родительского класса Player
    int chooseGesture(const int enemyMoveCounts[5]) override;
    string getInfo() const override { return name + " (Человек)"; }
};

// бот стратегия
class BotPlayer : public Player {
private:
    shared_ptr<MoveStrategy> strategy;
public:
    BotPlayer(const string& playerName, shared_ptr<MoveStrategy> strat) : Player(playerName), strategy(strat) {}

    int chooseGesture(const int enemyMoveCounts[5]) override {
        return strategy->makeMove(enemyMoveCounts);
    }

    string getInfo() const override {
        return name + " (Бот " + strategy->getName() + ")";
    }
};

// фабрика игроков
class PlayerFactory {
public:
    static shared_ptr<Player> createPlayer(int type, const string& name);
};