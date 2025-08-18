#pragma once
#include <SFML/Graphics.hpp>
#include <iostream>
#include <memory>
#include <vector>
#include <random>
#include <string>

#include "Game.h"

using namespace std;
using namespace sf;



class Button {
protected:
    Text text;
    Color normalColor = Color::White;
    Color hoverColor = Color::Yellow;
public:
    Button(const string& buttonText, Vector2f position, Font& font) {
        text.setFont(font);
        text.setString(buttonText);
        text.setCharacterSize(36);
        text.setFillColor(normalColor);
        text.setPosition(position);
    }

    virtual ~Button() = default;

    void setCharacterSize(int size) { text.setCharacterSize(size); }
    Vector2f getPosition() const { return text.getPosition(); }

    bool isMouseOver(Vector2i mousePos) {
        return text.getGlobalBounds().contains(static_cast<float>(mousePos.x), static_cast<float>(mousePos.y));
    }

    void updateHover(Vector2i mousePos) {
        bool hover = isMouseOver(mousePos);
        text.setFillColor(hover ? hoverColor : normalColor);
    }

    void draw(RenderWindow& window) {
        window.draw(text);
    }

    // POLYMORPHISM
    virtual void onClick(Game* game) = 0;
};



class PlayButton : public Button {
public:
    PlayButton(Vector2f pos, Font& font) : Button("PLAY", pos, font) {}
    void onClick(Game* game) override;
};



class ContinueButton : public Button {
public:
    ContinueButton(Vector2f pos, Font& font) : Button("CONTINUE", pos, font) {
        setCharacterSize(30);
    }
    void onClick(Game* game) override;
};



class RuleButton : public Button {
public:
    RuleButton(Vector2f pos, Font& font) : Button("RULES", pos, font) {
        setCharacterSize(30);
    }
    void onClick(Game* game) override;
};



class LogoutButton : public Button {
public:
    LogoutButton(Vector2f pos, Font& font) : Button("LOG OUT", pos, font) {
        setCharacterSize(30);
    }
    void onClick(Game* game) override {
        cout << "Game stopped!\n";
        exit(0);
    }
};



class QuitButton : public Button {
public:
    QuitButton(Vector2f pos, Font& font) : Button("QUIT", pos, font) {
        setCharacterSize(30);
    }
    void onClick(Game* game) override;
};



class BackButton : public Button {
public:
    BackButton(Vector2f pos, Font& font) : Button("HOME", pos, font) {}
    void onClick(Game* game) override;
};