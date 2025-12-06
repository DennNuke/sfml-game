#pragma once
#include <SFML/Graphics.hpp>
#include <SFML/System.hpp>
#include <SFML/Window.hpp>
#include <SFML/Audio.hpp>
#include <SFML/Network.hpp>
#include "iostream"
#include <string>

class Animation{
    private:
    void init(std::string textureName,sf::IntRect bounds, float delay); 
    sf::Texture texture;
    std::vector<sf::IntRect> keyFrames;
    float delay; // delay between frames
    int currentFrame;
    float elapsed;
    sf::Clock clock;

    public:
    Animation();
    Animation(std::string textureName,sf::IntRect bounds, float delay);
    virtual ~Animation();
    void addKeyFrame(sf::IntRect frame);
    void deleteKeyFrame(int frame);
    void updateFrame(sf::Sprite& sprite);
    sf::Texture getTexture();
    void setFrame(int frame);
    void setDelay(double delay);
    void resetElapsed();
    int getCurrentFrame();
};