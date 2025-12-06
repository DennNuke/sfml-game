#pragma once

#include "../Animation/AnimationSystem.h"
enum SoulModes{
	RED,
	BLUE,
	GREEN,
	YELLOW,
	PURPLE,
	ORANGE,
	CYAN
};
class Soul
{
private:
	sf::Sprite shape;

	float movementSpeed;
	int hp;
	int hpMax;

	SoulModes soulMode;

	//Walk anims
	Animation defaultRed;
	AnimationSystem animationSystem;
	void initAnimations();
	void initVariables();
	void initShape();

public:
	Soul(float x = 0.f, float y = 0.f,SoulModes soulMode = RED);
	virtual ~Soul();

	// Accessors
	const sf::Sprite &getShape() const;
	const int &getHp() const;
	const int &getHpMax() const;

	//getters
	void setMovementSpeed(float speed);

	// Functions
	void takeDamage(const int damage);
	void gainHealth(const int health);

	void redSoulMove();

	void updateInput();
	void updateCollisionWithBox(sf::FloatRect otherBound);
	void updateCollision(sf::Sprite otherSprite);
	void updateWindowBoundsCollision(const sf::RenderTarget *target);
	void updateAnimation();
	void update(const sf::RenderTarget *target);
	void render(sf::RenderTarget *target);
	void move(float offsetX,float offsetY);
	Animation getAnimation();
	AnimationSystem getAnimationSystem();
	SoulModes getSoulMode();
};
