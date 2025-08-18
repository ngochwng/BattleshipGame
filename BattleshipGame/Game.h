#pragma once
#include <SFML/Graphics.hpp>
#include <iostream>
#include <memory>
#include <vector>
#include <random>
#include <string>

using namespace std;
using namespace sf;



class Game {
public:
    enum State { HOME, GAMEPLAY, GAME_OVER, RULE };

private:
    RenderWindow window;
    Font font;
    State currentState;
    unique_ptr<class GameState> gameState;
    string winnerMessage;
public:
    Game() : window(VideoMode(800, 600), "Battleship - OOP"), currentState(HOME) {
        // Tai~ font
        if (!font.loadFromFile("C:/Windows/Fonts/arial.ttf")) {
            font.loadFromFile("C:/Windows/Fonts/calibri.ttf");
        }

        setState(HOME);
    }

    void setState(State newState, const string& message = "");
    State getCurrentState() const { return currentState; }
    class GameplayState* getGameplayState();
    void run();
};
