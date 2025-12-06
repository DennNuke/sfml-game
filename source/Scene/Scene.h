#pragma once
#include <SFML/Graphics.hpp>
#include <SFML/System.hpp>
#include <SFML/Window.hpp>
#include <SFML/Audio.hpp>
#include <SFML/Network.hpp>
#include "iostream"
#include <string>

#include<ctime>
#include<vector>
#include<sstream>

#include "../Player/Player.h"
#include "../Player/Soul.h"
#include "../Objects/Object.h"
class SceneManager;
class Scene {
public:
    virtual void handleInput(const sf::Event& event) = 0;
    virtual void update(sf::RenderWindow& window) = 0;
    virtual void draw(sf::RenderWindow& window) = 0;
    virtual void loadNextScene(SceneManager& manager) = 0;
    virtual ~Scene() = default;
};