#pragma once
#include "Animation.h"

class AnimationSystem{
private:
std::vector<Animation> animations;//contains animations
std::vector<std::string> animationsNames;//contains animations names coresponding to animations
int currentAnimation;

void init();

public:
AnimationSystem();
virtual ~AnimationSystem();
void setAnimation(std::string animName);
void addAnimation(Animation anim,std::string animName);
void deleteAnimation(std::string animName);
void updateAnimations(sf::Sprite& sprite);
Animation getCurrentAnimation();
std::string getCurrentAnimationName();
};