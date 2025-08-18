#pragma once
#include <SFML/Graphics.hpp>
#include <iostream>
#include <memory>
#include <vector>
#include <random>
#include <string>

#include "Ship.h"

using namespace std;
using namespace sf;



class Board {
    static const int SIZE = 10;
    vector<vector<char>> grid, display;
    vector<Ship> ships;
public:
    Board() : grid(SIZE, vector<char>(SIZE, '~')),
        display(SIZE, vector<char>(SIZE, '~')) {
        ships = { {"Carrier", 5}, {"Battleship", 4}, {"Cruiser 1", 3},
                  {"Cruiser", 3}, {"Destroyer", 2} };
        randomPlacement();
    }

    void randomPlacement() {
        random_device rd;
        mt19937 gen(rd());

        for (auto& ship : ships) {
            bool placed = false;
            while (!placed) {
                int row = gen() % SIZE;
                int col = gen() % SIZE;
                bool vertical = gen() % 2;

                if (canPlace(ship.getSize(), row, col, vertical)) {
                    placeShip(ship.getSize(), row, col, vertical);
                    placed = true;
                }
            }
        }
    }

    bool canPlace(int size, int row, int col, bool vertical) {
        if ((vertical && row + size > SIZE) || (!vertical && col + size > SIZE))
            return false;

        for (int i = 0; i < size; i++) {
            int r = vertical ? row + i : row;
            int c = vertical ? col : col + i;
            if (grid[r][c] != '~') return false;
        }
        return true;
    }

    void placeShip(int size, int row, int col, bool vertical) {
        for (int i = 0; i < size; i++) {
            int r = vertical ? row + i : row;
            int c = vertical ? col : col + i;
            grid[r][c] = 'S';
        }
    }

    string attack(int row, int col) {
        if (row < 0 || row >= SIZE || col < 0 || col >= SIZE)
            return "Invalid!";
        if (display[row][col] != '~')
            return "Already attacked!";

        if (grid[row][col] == 'S') {
            display[row][col] = 'X';
            grid[row][col] = 'X';
            for (auto& ship : ships) {
                if (!ship.isSunk()) {
                    ship.hit();
                    return ship.isSunk() ? ("Sunk " + ship.getName()) : "Hit!";
                }
            }
            return "Hit!";
        }
        else {
            display[row][col] = 'O';
            return "Miss!";
        }
    }

    bool allSunk() const {
        for (const auto& ship : ships)
            if (!ship.isSunk()) return false;
        return true;
    }

    const vector<vector<char>>& getDisplayBoard() const { return display; }
    const vector<vector<char>>& getOwnBoard() const { return grid; }
};