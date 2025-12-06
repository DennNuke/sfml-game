#include "Object.h"
//private
void Object::init(){

}
//construc and destruc
Object::Object(){
    init();
} 
Object::~Object(){

}

//public
sf::Sprite Object::getSprite(){return this->sprite;}
AnimationSystem Object::getAnimationSystem(){return this->animationSystem;}

void Object::setAnimationSystem(AnimationSystem animationSys)
{
    this->animationSystem = animationSys;
}

void Object::setAnimation(std::string name)
{
    this->animationSystem.setAnimation(name);
}

void Object::setSprite(sf::Sprite sprite)
{
    this->sprite = sprite;
}

void Object::moveObject(float offsetX, float offsetY)
{
    this->sprite.move(offsetX,offsetY);
}
void Object::updateAnim(){
    this->animationSystem.updateAnimations(this->sprite);
}
void Object::render(sf::RenderTarget * target)
{
	target->draw(this->sprite);
}
