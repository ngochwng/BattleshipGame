#pragma once
#include <SFML/Graphics.hpp>
#include <iostream>
#include <memory>
#include <vector>
#include <random>
#include <string>

using namespace std;
using namespace sf;



class Player {
protected:
    string name;
    Board board;
    int moveCount = 0;
public:
    Player(string n) : name(n) {}
    virtual ~Player() = default;

    string getName() const { return name; }
    Board& getBoard() { return board; }
    virtual pair<int, int> getMove() = 0;
    void incrementMoveCount() { moveCount++; }
    int getMoveCount() const { return moveCount; }
};



class Human : public Player {
public:
    Human(string n) : Player(n) {}
    void setNextMove(int r, int c) { nextMove = { r, c }; }
    pair<int, int> getMove() override { return nextMove; }
private:
    pair<int, int> nextMove = { -1, -1 };
};