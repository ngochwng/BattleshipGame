#pragma once
#include <SFML/Graphics.hpp>
#include <iostream>
#include <memory>
#include <vector>
#include <random>
#include <string>

#include "Player.h"

using namespace std;
using namespace sf;



class LogicGame {
    unique_ptr<Player> p1, p2;
    Player* current;
    Player* enemy;
public:
    LogicGame() = default;

    void setup(const string& player1Name, const string& player2Name) {
        p1 = make_unique<Human>(player1Name);
        p2 = make_unique<Human>(player2Name);
        current = p1.get();
        enemy = p2.get();
    }

    void updateMoveCount() {
        current->incrementMoveCount();
    }

    string handleMoveAndCheckWin(int row, int col, bool& shouldSwitchTurn) {
        string result = enemy->getBoard().attack(row, col);

        if (result == "Already attacked!") {
            shouldSwitchTurn = false;
            return result;
        }

        if (enemy->getBoard().allSunk()) {
            shouldSwitchTurn = false;
            return current->getName() + " wins in " + to_string(current->getMoveCount()) + " moves!";
        }

        shouldSwitchTurn = (result == "Miss!");
        return result;
    }

    string playTurn(int row, int col) {
        updateMoveCount();
        bool shouldSwitch = false;
        string result = handleMoveAndCheckWin(row, col, shouldSwitch);
        if (shouldSwitch) {
            swap(current, enemy);
        }
        return result;
    }

    Player* getCurrentPlayer() const { return current; }
    Player* getEnemyPlayer() const { return enemy; }
};