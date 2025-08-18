#pragma once
#include <SFML/Graphics.hpp>
#include <iostream>
#include <memory>
#include <vector>
#include <random>
#include <string>

#include "Game.h"
#include "Button.h"
#include "LogicGame.h"

using namespace std;
using namespace sf;



class GameState {
protected:
    Font* font;
public:
    GameState(Font* f) : font(f) {}
    virtual ~GameState() = default;

    // polymorphism
    virtual void handleClick(Vector2i mousePos, Game* game) = 0;
    virtual void handleHover(Vector2i mousePos) = 0;
    virtual void draw(RenderWindow& window) = 0;
};



class HomeState : public GameState {
private:
    Text titleText;
    unique_ptr<PlayButton> playBtn;
    unique_ptr<RuleButton> ruleBtn;
    unique_ptr<LogoutButton> logoutBtn;
    Texture bgTexture;
    Sprite bgSprite;

public:
    HomeState(Font* font) : GameState(font) {
        // Tai~ anh nen
        if (bgTexture.loadFromFile("images/home_bg.jpg")) {
            bgSprite.setTexture(bgTexture);
            bgSprite.setPosition(0.0f, 0.0f);

             // Scale 800x600
            float scaleX = 800.0f / bgTexture.getSize().x;
            float scaleY = 600.0f / bgTexture.getSize().y;
            bgSprite.setScale(scaleX, scaleY);
        }

        titleText.setFont(*font);
        titleText.setString("BATTLESHIP GAME");
        titleText.setCharacterSize(48);
        titleText.setFillColor(Color::Cyan);
        titleText.setPosition(200.0f, 150.0f);

        playBtn = make_unique<PlayButton>(Vector2f(330.0f, 250.0f), *font);
        ruleBtn = make_unique<RuleButton>(Vector2f(330.0f, 320.0f), *font);
        logoutBtn = make_unique<LogoutButton>(Vector2f(330.0f, 390.0f), *font);
    }

    void handleClick(Vector2i mousePos, Game* game) override {
        if (playBtn->isMouseOver(mousePos)) playBtn->onClick(game);
        else if (ruleBtn->isMouseOver(mousePos)) ruleBtn->onClick(game);
        else if (logoutBtn->isMouseOver(mousePos)) logoutBtn->onClick(game);
    }

    void handleHover(Vector2i mousePos) override {
        playBtn->updateHover(mousePos);
        ruleBtn->updateHover(mousePos);
        logoutBtn->updateHover(mousePos);
    }

    void draw(RenderWindow& window) override {
        if (bgTexture.getSize().x > 0) {
            window.draw(bgSprite);
        }
        window.draw(titleText);
        playBtn->draw(window);
        ruleBtn->draw(window);
        logoutBtn->draw(window);
    }
};




class GameplayState : public GameState {
private:
    CircleShape menuButton;
    RectangleShape pauseMenuBg;
    unique_ptr<ContinueButton> continueBtn;
    unique_ptr<QuitButton> quitBtn;
    bool showPauseMenu;
    Text menuText;
    Text statusText;
    Text turnText;
    LogicGame logicGame;
    Texture waterTex, hitTex, missTex;
    Texture bgTexture;
    Sprite bgSprite;
    const int CELL_SIZE = 40;
    const int BOARD_OFFSET_X = 100;
    const int BOARD_OFFSET_Y = 100;
public:
    GameplayState(Font* font) : GameState(font), showPauseMenu(false) {
        logicGame.setup("Player 1", "Player 2");
        if (bgTexture.loadFromFile("images/home_bg.jpg")) {
            bgSprite.setTexture(bgTexture);
            bgSprite.setPosition(0.0f, 0.0f);

            // Scale 800x600
            float scaleX = 800.0f / bgTexture.getSize().x;
            float scaleY = 600.0f / bgTexture.getSize().y;
            bgSprite.setScale(scaleX, scaleY);
            waterTex.loadFromFile("images/water.jpg");
            hitTex.loadFromFile("images/ship.png");
            missTex.loadFromFile("images/miss.png");

        }
        //
        statusText.setFont(*font);
        statusText.setCharacterSize(20);
        statusText.setFillColor(Color::White);
        statusText.setPosition(550.0f, 150.0f);
        statusText.setString("Click to attack!");

        turnText.setFont(*font);
        turnText.setCharacterSize(20);
        turnText.setFillColor(Color::Yellow);
        turnText.setPosition(550.0f, 100.0f);
        turnText.setString(logicGame.getCurrentPlayer()->getName() + " Turn");

        // Nút Menu (hinh tron mau xanh)
        menuButton.setRadius(30);
        menuButton.setFillColor(Color::Green);
        menuButton.setPosition(20.0f, 20.0f);

        menuText.setFont(*font);
        menuText.setString("MENU");
        menuText.setCharacterSize(18);
        menuText.setFillColor(Color::Red);
        menuText.setPosition(24.0f, 40.0f);

        // Pause menu
        pauseMenuBg.setSize(Vector2f(300.0f, 200.0f));
        pauseMenuBg.setFillColor(Color(0, 0, 0, 200));
        pauseMenuBg.setPosition(250.0f, 200.0f);

        continueBtn = make_unique<ContinueButton>(Vector2f(320.0f, 250.0f), *font);
        quitBtn = make_unique<QuitButton>(Vector2f(320.0f, 320.0f), *font);
    }

    void handleClick(Vector2i mousePos, Game* game) override {
        if (showPauseMenu) {
            if (continueBtn->isMouseOver(mousePos)) {
                continueBtn->onClick(game);
            }
            else if (quitBtn->isMouseOver(mousePos)) {
                quitBtn->onClick(game);
            }
        }
        else {
            
            if (menuButton.getGlobalBounds().contains(static_cast<float>(mousePos.x), static_cast<float>(mousePos.y))) {
                showPauseMenu = true;
            }
            else {
                
                int col = (mousePos.x - BOARD_OFFSET_X) / CELL_SIZE;
                int row = (mousePos.y - BOARD_OFFSET_Y) / CELL_SIZE;
                if (row >= 0 && row < 10 && col >= 0 && col < 10) {
                    string result = logicGame.playTurn(row, col);
                    statusText.setString(result);
                    turnText.setString(logicGame.getCurrentPlayer()->getName() + " Turn");

                    
                    if (result.find("wins") != string::npos) {
                        string winnerName;
                        if (result.find("Player 1") != string::npos) {
                            winnerName = "Player 1 WINS!";
                        }
                        else if (result.find("Player 2") != string::npos) {
                            winnerName = "Player 2 WINS!";
                        }
                        game->setState(Game::GAME_OVER, winnerName);
                    }
                }
            }
        }
    }

    void handleHover(Vector2i mousePos) override {
        if (showPauseMenu) {
            continueBtn->updateHover(mousePos);
            quitBtn->updateHover(mousePos);
        }
    }

    void draw(RenderWindow& window) override {
        window.draw(bgSprite);

        const auto& board = logicGame.getEnemyPlayer()->getBoard().getDisplayBoard();

        for (int i = 0; i < 10; ++i) {
            for (int j = 0; j < 10; ++j) {
                float x = static_cast<float>(BOARD_OFFSET_X + j * CELL_SIZE);
                float y = static_cast<float>(BOARD_OFFSET_Y + i * CELL_SIZE);
                char mark = board[i][j];

                Sprite sprite;
                bool shouldDraw = false;

                if (mark == '~') {
                    sprite.setTexture(waterTex);
                    shouldDraw = true;
                }
                else if (mark == 'X') {
                    sprite.setTexture(hitTex);
                    shouldDraw = true;
                }
                else if (mark == 'O') {
                    sprite.setTexture(missTex);
                    shouldDraw = true;
                }

                if (shouldDraw) {
                    sprite.setPosition(x, y);
                    float scaleX = CELL_SIZE / static_cast<float>(sprite.getTexture()->getSize().x);
                    float scaleY = CELL_SIZE / static_cast<float>(sprite.getTexture()->getSize().y);
                    sprite.setScale(scaleX, scaleY);
                    window.draw(sprite);
                }

                // Vẽ viền trắng cho ô lưới
                RectangleShape border(Vector2f(static_cast<float>(CELL_SIZE), static_cast<float>(CELL_SIZE)));
                border.setPosition(x, y);
                border.setFillColor(Color::Transparent);
                border.setOutlineThickness(1);
                border.setOutlineColor(Color::White);
                window.draw(border);
            }
        }

        // Vẽ các thành phần khác
        window.draw(turnText);
        window.draw(statusText);
        window.draw(menuButton);
        window.draw(menuText);

        if (showPauseMenu) {
            window.draw(pauseMenuBg);
            continueBtn->draw(window);
            quitBtn->draw(window);
        }
    }

    void closePauseMenu() { showPauseMenu = false; }
};



class GameOverState : public GameState {
private:
    Text winningText;
    Text gameOverText;
    unique_ptr<BackButton> backBtn;
    Texture bgTexture;
    Sprite bgSprite;

public:
    GameOverState(Font* font, const string& winnerMessage = "GAME OVER") : GameState(font) {
        if (bgTexture.loadFromFile("images/home_bg.jpg")) {
            bgSprite.setTexture(bgTexture);
            bgSprite.setPosition(0.0f, 0.0f);

            // Scale 800x600
            float scaleX = 800.0f / bgTexture.getSize().x;
            float scaleY = 600.0f / bgTexture.getSize().y;
            bgSprite.setScale(scaleX, scaleY);
        }

        gameOverText.setFont(*font);
        gameOverText.setCharacterSize(100);
        gameOverText.setFillColor(Color::Red);
        FloatRect gameOverTextBounds = gameOverText.getLocalBounds();
        gameOverText.setPosition(120.0f, 100.0f);
        gameOverText.setString("Game Over!");

        winningText.setFont(*font);
        winningText.setString(winnerMessage);
        winningText.setCharacterSize(48);
        winningText.setFillColor(Color::Red);
        FloatRect winningTextBounds = winningText.getLocalBounds();
        winningText.setPosition(400.0f - winningTextBounds.width / 2.0f, 250.0f);

        backBtn = make_unique<BackButton>(Vector2f(330.0f, 400.0f), *font);
    }

    void handleClick(Vector2i mousePos, Game* game) override {
        if (backBtn->isMouseOver(mousePos)) {
            backBtn->onClick(game);
        }
    }

    void handleHover(Vector2i mousePos) override {
        backBtn->updateHover(mousePos);
    }

    void draw(RenderWindow& window) override {
        window.draw(bgSprite);
        window.draw(gameOverText);
        window.draw(winningText);
        backBtn->draw(window);
    }
};



class RuleState : public GameState {
private:
    Text ruleText;
    unique_ptr<BackButton> backBtn;
    Texture bgTexture;
    Sprite bgSprite;
public:
    RuleState(Font* font) : GameState(font) {
        if (bgTexture.loadFromFile("images/home_bg.jpg")) {
            bgSprite.setTexture(bgTexture);
            bgSprite.setPosition(0.0f, 0.0f);
            float scaleX = 800.0f / bgTexture.getSize().x;
            float scaleY = 600.0f / bgTexture.getSize().y;
            bgSprite.setScale(scaleX, scaleY);
        }

        ruleText.setFont(*font);
        ruleText.setCharacterSize(20);
        ruleText.setFillColor(Color::White);
        ruleText.setPosition(10.0f, 10.0f);
        ruleText.setString("1. The game is played on a 10x10 grid. \n2. Each player has 5 ships randomly placed on their board: \n one 2x1 ship\n two 3x1 ships\n one 4x1 ship\n one 5x1 ship\n and all remaining cells are empty. \n3. Players take turns attacking by selecting a cell on the opponent board. \n3.1. If the chosen cell hits part of a ship, the player gets another turn. \n3.2. If it misses, the turn passes to the opponent. \n3.3. If current player selects a cell that has already been attacked, a message \nsaying Already attacked will appear, and the player must choose different empty cell. \n4. The first player to destroy all five of the opponent ships wins the game.");

        backBtn = make_unique<BackButton>(Vector2f(330.0f, 500.0f), *font);
    }

    void handleClick(Vector2i mousePos, Game* game) override {
        if (backBtn->isMouseOver(mousePos)) {
            backBtn->onClick(game);
        }
    }

    void handleHover(Vector2i mousePos) override {
        backBtn->updateHover(mousePos);
    }

    void draw(RenderWindow& window) override {
        if (bgTexture.getSize().x > 0) {
            window.draw(bgSprite); 
        }

        window.draw(ruleText);      
        backBtn->draw(window);      
    }
};



void Game::setState(State newState, const string& message) {
    currentState = newState;
    winnerMessage = message;

    switch (newState) {
    case HOME:
        gameState = make_unique<HomeState>(&font);
        break;
    case GAMEPLAY:
        gameState = make_unique<GameplayState>(&font);
        break;
    case GAME_OVER:
        gameState = make_unique<GameOverState>(&font, winnerMessage);
        break;
    case RULE:
        gameState = make_unique<RuleState>(&font);
        break;
    }
}

GameplayState* Game::getGameplayState() {
    return dynamic_cast<GameplayState*>(gameState.get());
}

void Game::run() {
    while (window.isOpen()) {
        Event event;
        while (window.pollEvent(event)) {
            if (event.type == Event::Closed) {
                window.close();
            }

            if (event.type == Event::MouseMoved) {
                gameState->handleHover(Vector2i(event.mouseMove.x, event.mouseMove.y));
            }

            if (event.type == Event::MouseButtonPressed &&
                event.mouseButton.button == Mouse::Left) {
                gameState->handleClick(Vector2i(event.mouseButton.x, event.mouseButton.y), this);
            }
        }

        window.clear(Color::Black);
        gameState->draw(window);
        window.display();
    }
}

void PlayButton::onClick(Game* game) {
    cout << "Start the game!\n";
    game->setState(Game::GAMEPLAY);
}

void RuleButton::onClick(Game* game) {
    cout << "Look at the rule!\n";
    game->setState(Game::RULE);
}

void ContinueButton::onClick(Game* game) {
    cout << "Continue!\n";
    if (auto* gameplay = game->getGameplayState()) {
        gameplay->closePauseMenu();
    }
}

void QuitButton::onClick(Game* game) {
    cout << "Quit!\n";
    game->setState(Game::GAME_OVER);
}

void BackButton::onClick(Game* game) {
    cout << "Return home!\n";
    game->setState(Game::HOME);
}
