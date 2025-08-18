#pragma once
#include <SFML/Graphics.hpp>
#include <iostream>
#include <memory>
#include <vector>
#include <random>
#include <string>

using namespace std;
using namespace sf;



class Ship {
    int size, hits;
    string name;
public:
    Ship(string n, int s) : name(n), size(s), hits(0) {}
    bool isSunk() const { return hits >= size; }
    void hit() { hits++; }
    string getName() const { return name; }
    int getSize() const { return size; }
    int getHits() const { return hits; }
};