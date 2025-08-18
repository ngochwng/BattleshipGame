#include <SFML/Graphics.hpp>
#include <iostream>
#include <memory>
#include <vector>
#include <random>
#include <string>

#include "Ship.h"
#include "Board.h"
#include "Player.h"
#include "LogicGame.h"
#include "Game.h"
#include "Button.h"
#include "GameState.h"

using namespace std;
using namespace sf;



int main() {
    Game game;
    game.run();
    return 0;
}