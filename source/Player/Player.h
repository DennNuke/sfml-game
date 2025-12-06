#pragma once

#include "Soul.h"

class Player
{
private:
	sf::Sprite shape;

	float movementSpeed;
	int hp;
	int hpMax;

	bool isMovingHor;//checks is stoped moving horizontaly
	bool isMovingVer;//checks is stoped moving verticaly

	int lastKeyPressed;//which is 0 for Down 1 for Up 2 for Right 3 for Left

	//Walk anims
	Animation walkUp;
	Animation walkDown;
	Animation walkRight;
	Animation walkLeft;
	//idle anims
	Animation idleUp;
	Animation idleDown;
	Animation idleRight;
	Animation idleLeft;
	AnimationSystem animationSystem;
	void initAnimations();
	void initVariables();
	void initShape();

public:
	Player(float x = 0.f, float y = 0.f);
	virtual ~Player();

	// Accessors
	const sf::Sprite &getShape() const;
	const int &getHp() const;
	const int &getHpMax() const;

	//getters
	void setMovementSpeed(float speed);

	// Functions
	void takeDamage(const int damage);
	void gainHealth(const int health);

	void updateInput();
	void updateCollision(sf::Sprite otherSprite);
	void updateWindowBoundsCollision(const sf::RenderTarget *target);
	void updateAnimation();
	void update(const sf::RenderTarget *target);
	void render(sf::RenderTarget *target);
	void move(float offsetX,float offsetY);
	Animation getAnimation();
	AnimationSystem getAnimationSystem();
};
