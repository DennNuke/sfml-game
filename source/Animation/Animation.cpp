#include "Animation.h"

//private
void Animation::init(std::string textureName,sf::IntRect bounds, float delay){
    if(!this->texture.loadFromFile(textureName, bounds)){
        std::cout << "Failed to load file in this path: " <<textureName;
    }
    currentFrame = 0;
    this->delay = delay;
    this->elapsed = 0.f;
    this->clock.restart().asSeconds();
}
//constr and desturc
Animation::Animation(){}

Animation::Animation(std::string textureName, sf::IntRect bounds, float delay){
    init(textureName, bounds,delay);
}
Animation::~Animation(){

}

//public
void Animation::addKeyFrame(sf::IntRect bound){
    this->keyFrames.push_back(bound);
}

void Animation::deleteKeyFrame(int frame){
    this->keyFrames.erase(keyFrames.begin() + frame);
}

void Animation::updateFrame(sf::Sprite& sprite){
     if (keyFrames.empty()) return; 
    if(this->elapsed >= this->delay){
        this->elapsed = 0.f;
        this->currentFrame = (this->currentFrame + 1)%this->keyFrames.size();
    }
    sprite.setTexture(this->texture);
    sprite.setTextureRect(this->keyFrames[currentFrame]);
    this->elapsed += clock.restart().asSeconds();
}
sf::Texture Animation::getTexture(){
    return this->texture;
}

void Animation::setFrame(int frame){
    this->currentFrame = frame;
}
void Animation::setDelay(double delay){
    this->delay=delay;
}
void Animation::resetElapsed(){
    this->elapsed = 0;
}
int Animation::getCurrentFrame(){
    return  this->currentFrame;
}
