#include "Player.h"
#include "Soul.h"

void Soul::initAnimations(){
	this->defaultRed = Animation("./sprites/heart.png",sf::IntRect({0,0},{225,225}),0.2f);
	this->defaultRed.addKeyFrame(sf::IntRect({0,0},{225,225}));
	//animationSystem
	this->animationSystem = AnimationSystem();
	//add animations
	this->animationSystem.addAnimation(this->defaultRed,"default");
}
void Soul::initVariables()
{
	this->movementSpeed = 4.f;
	this->hpMax = 10;
	this->hp = hpMax;
}

void Soul::initShape()
{
	//this->shape.setTexture(this->texture);
	this->shape.setScale(sf::Vector2f(0.1f, 0.1f));

}

Soul::Soul(float x, float y,SoulModes soulMode )
{
	this->shape.setPosition(x, y);
	this->soulMode = soulMode;
	this->initVariables();
	this->initShape();
	this->initAnimations();
}

Soul::~Soul()
{

}

//Accessors
const sf::Sprite & Soul::getShape() const
{
	return this->shape;
}

const int & Soul::getHp() const
{
	return this->hp;
}

const int & Soul::getHpMax() const
{
	return this->hpMax;
}

void Soul::setMovementSpeed(float speed)
{
	this->movementSpeed = speed;
}

//Functions
void Soul::takeDamage(const int damage)
{
	if (this->hp > 0)
		this->hp -= damage;

	if (this->hp < 0)
		this->hp = 0;
}

void Soul::gainHealth(const int health)
{
	if (this->hp < this->hpMax)
		this->hp += health;

	if (this->hp > this->hpMax)
		this->hp = this->hpMax;
}

void Soul::redSoulMove(){
	//Keyboard input
	//Left
	if (sf::Keyboard::isKeyPressed(sf::Keyboard::A))
	{
		this->shape.move(-this->movementSpeed, 0.f);
		
	}
	else if (sf::Keyboard::isKeyPressed(sf::Keyboard::D))
	{
		this->shape.move(this->movementSpeed, 0.f);
	}

	if (sf::Keyboard::isKeyPressed(sf::Keyboard::W))
	{
		this->shape.move(0.f, -this->movementSpeed);
	}
	else if (sf::Keyboard::isKeyPressed(sf::Keyboard::S))
	{
		this->shape.move(0.f, this->movementSpeed);
	}
}

void Soul::updateInput()
{
	switch (this->soulMode)
	{
	case RED:
		this->redSoulMove();
		break;
	
	default:
		break;
	}

}
void Soul::updateCollisionWithBox(sf::FloatRect otherBound){
	//Left
	if (this->shape.getGlobalBounds().left <= otherBound.left)
		this->shape.setPosition(otherBound.left, this->shape.getGlobalBounds().top);
	//Right
	if (this->shape.getGlobalBounds().left + this->shape.getGlobalBounds().width >= otherBound.width + otherBound.left)
		this->shape.setPosition(otherBound.width + otherBound.left - this->shape.getGlobalBounds().width, this->shape.getGlobalBounds().top);
	//Top
	if (this->shape.getGlobalBounds().top <= otherBound.top)
		this->shape.setPosition(this->shape.getGlobalBounds().left, otherBound.top);
	//Bottom
	if (this->shape.getGlobalBounds().top + this->shape.getGlobalBounds().height >= otherBound.height + otherBound.top)
		this->shape.setPosition(this->shape.getGlobalBounds().left, otherBound.height + otherBound.top - this->shape.getGlobalBounds().height);

}
void Soul::updateCollision(sf::Sprite otherSprite)
{
	if (this->shape.getGlobalBounds().intersects(otherSprite.getGlobalBounds()))
	{
		sf::FloatRect playerBounds = this->shape.getGlobalBounds();
    	sf::FloatRect otherBound   = otherSprite.getGlobalBounds();
		float wallCenterX = otherBound.left + otherBound.width / 2.f;
		float wallCenterY = otherBound.top + otherBound.height / 2.f;
		float playerCenterX = playerBounds.left + playerBounds.width / 2.f;
		float playerCenterY = playerBounds.top + playerBounds.height / 2.f;

		float deltaX = wallCenterX - playerCenterX;
		float deltaY = wallCenterY - playerCenterY;

		float intersectX = (otherBound.width / 2.f + playerBounds.width / 2.f) - std::abs(deltaX);
		float intersectY = (otherBound.height / 2.f + playerBounds.height / 2.f) - std::abs(deltaY);

		if (intersectX > 0.f && intersectY > 0.f)
		{
    		if (intersectX < intersectY)
    		{
        		if (deltaX > 0.f)
            		this->shape.move(-intersectX, 0.f);
        		else
            		this->shape.move(intersectX, 0.f);
    		}
 			else
  			{
  			if (deltaY > 0.f)
   			    this->shape.move(0.f, -intersectY);
   			else
   			    this->shape.move(0.f, intersectY );
   			}
		}
	}
}

void Soul::updateWindowBoundsCollision(const sf::RenderTarget * target)
{
	//Left
	if (this->shape.getGlobalBounds().left <= 0.f)
		this->shape.setPosition(0.f, this->shape.getGlobalBounds().top);
	//Right
	if (this->shape.getGlobalBounds().left + this->shape.getGlobalBounds().width >= target->getSize().x)
		this->shape.setPosition(target->getSize().x - this->shape.getGlobalBounds().width, this->shape.getGlobalBounds().top);
	//Top
	if (this->shape.getGlobalBounds().top <= 0.f)
		this->shape.setPosition(this->shape.getGlobalBounds().left, 0.f);
	//Bottom
	if (this->shape.getGlobalBounds().top + this->shape.getGlobalBounds().height >= target->getSize().y)
		this->shape.setPosition(this->shape.getGlobalBounds().left, target->getSize().y - this->shape.getGlobalBounds().height);
}

void Soul::updateAnimation(){
	this->animationSystem.updateAnimations(this->shape);
}

void Soul::update(const sf::RenderTarget* target)
{
	this->updateInput();

	//Window bounds collision
	this->updateWindowBoundsCollision(target);

	this->updateAnimation();
}

void Soul::render(sf::RenderTarget * target)
{
	target->draw(this->shape);
}

void Soul::move(float offsetX, float offsetY)
{
    this->shape.move(offsetX,offsetY);
}

Animation Soul::getAnimation(){
	return this->animationSystem.getCurrentAnimation();
}
AnimationSystem Soul::getAnimationSystem(){
	return this->animationSystem;
}
SoulModes Soul::getSoulMode()
{
    return this->soulMode;
}