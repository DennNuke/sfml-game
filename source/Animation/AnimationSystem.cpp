#include "AnimationSystem.h"


//private

void AnimationSystem::init(){
    currentAnimation = 0;
}

//Constr and destruct
AnimationSystem::AnimationSystem(){
    init();
}
AnimationSystem::~AnimationSystem(){

}

//public

void AnimationSystem::setAnimation(std::string animName){
    auto it = std::find(this->animationsNames.begin(), this->animationsNames.end(), animName);

    if (it != this->animationsNames.end()) {
        int lastAnim = currentAnimation;
        int index = std::distance(this->animationsNames.begin(), it);
        currentAnimation = index;
        if(currentAnimation != lastAnim){
            animations[lastAnim].resetElapsed();
            animations[lastAnim].setFrame(0);
        }
    } else {
        std::cout <<"Error element in animation setterAnim : '" << animName << "' dont exist";
    }
}

void AnimationSystem::addAnimation(Animation anim,std::string animName){
    this->animations.push_back(anim);
    this->animationsNames.push_back(animName);
}

void AnimationSystem::deleteAnimation(std::string animName){
    auto it = std::find(this->animationsNames.begin(), this->animationsNames.end(), animName);

    if (it != this->animationsNames.end()) {
        int index = std::distance(this->animationsNames.begin(), it);
        this->animations.erase(animations.begin() + index);
        this->animationsNames.erase(animationsNames.begin() + index);
    } else {
        std::cout <<"Error element in animation deletion : '" << animName << "' dont exist";
    }
}
void AnimationSystem::updateAnimations(sf::Sprite& sprite){
    animations[currentAnimation].updateFrame(sprite);
}
Animation AnimationSystem::getCurrentAnimation(){
    return animations[currentAnimation];
}

std::string AnimationSystem::getCurrentAnimationName(){
    return this->animationsNames[currentAnimation];
}
