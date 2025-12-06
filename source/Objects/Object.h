#pragma once
#include <SFML/Graphics.hpp>
#include <SFML/System.hpp>
#include <SFML/Window.hpp>
#include <SFML/Audio.hpp>
#include <SFML/Network.hpp>
#include "../Animation/AnimationSystem.h"

class Object{
    private:
    sf::Sprite sprite;
    AnimationSystem animationSystem;
    void init();

    public:
    //construc and destruc
    Object();
    virtual ~Object();

    sf::Sprite getSprite();
    AnimationSystem getAnimationSystem();
    void setAnimationSystem(AnimationSystem animationSys);
    void setAnimation(std::string name);
    void setSprite(sf::Sprite sprite);
    void moveObject(float offsetX,float offsetY);
    void updateAnim();
    void render(sf::RenderTarget * target);
};