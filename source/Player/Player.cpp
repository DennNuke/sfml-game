#include "Player.h"

void Player::initAnimations(){
	//walking anims
	#pragma region walking
	{//wlak down
		this->walkDown = Animation("./sprites/frisk_anim.png",sf::IntRect({0,0},{91,29}),0.2f);
		this->walkDown.addKeyFrame(sf::IntRect({24,0},{19,29}));
		this->walkDown.addKeyFrame(sf::IntRect({0,0},{19,29}));
		this->walkDown.addKeyFrame(sf::IntRect({72,0},{19,29}));
		this->walkDown.addKeyFrame(sf::IntRect({48,0},{19,29}));
	}
	{//walk up
		this->walkUp = Animation("./sprites/frisk_anim.png",sf::IntRect({0,30},{91,29}),0.2f);
		this->walkUp.addKeyFrame(sf::IntRect({24,0},{19,29}));
		this->walkUp.addKeyFrame(sf::IntRect({0,0},{19,29}));
		this->walkUp.addKeyFrame(sf::IntRect({72,0},{19,29}));
		this->walkUp.addKeyFrame(sf::IntRect({48,0},{19,29}));
	}
	{//wlak right
		this->walkRight = Animation("./sprites/frisk_anim.png",sf::IntRect({96,30},{39,29}),0.2f);
		this->walkRight.addKeyFrame(sf::IntRect({22,0},{17,29}));
		this->walkRight.addKeyFrame(sf::IntRect({0,0},{17,29}));
	}
	{//walk left
		this->walkLeft = Animation("./sprites/frisk_anim.png",sf::IntRect({96,0},{39,29}),0.2f);
		this->walkLeft.addKeyFrame(sf::IntRect({22,0},{17,29}));
		this->walkLeft.addKeyFrame(sf::IntRect({0,0},{17,29}));
	}
	#pragma endregion

	#pragma region idle
	{//idle down
		this->idleDown = Animation("./sprites/frisk_anim.png",sf::IntRect({0,0},{19,29}),0.2f);
		this->idleDown.addKeyFrame(sf::IntRect({0,0},{19,29}));
	}
	{//idle up
		this->idleUp = Animation("./sprites/frisk_anim.png",sf::IntRect({0,30},{19,29}),0.2f);
		this->idleUp.addKeyFrame(sf::IntRect({0,0},{19,29}));
	}
	{//idle right
		this->idleRight = Animation("./sprites/frisk_anim.png",sf::IntRect({96,30},{17,29}),0.2f);
		this->idleRight.addKeyFrame(sf::IntRect({0,0},{17,29}));
	}
	{//idle left
		this->idleLeft = Animation("./sprites/frisk_anim.png",sf::IntRect({96,0},{17,29}),0.2f);
		this->idleLeft.addKeyFrame(sf::IntRect({0,0},{17,29}));
	}
	#pragma endregion 

	//animationSystem
	this->animationSystem = AnimationSystem();
	//add walk animations
	this->animationSystem.addAnimation(this->walkDown,"walkDown");
	this->animationSystem.addAnimation(this->walkUp,"walkUp");
	this->animationSystem.addAnimation(this->walkRight,"walkRight");
	this->animationSystem.addAnimation(this->walkLeft,"walkLeft");
	
	//add idle animations

	this->animationSystem.addAnimation(this->idleDown,"idleDown");
	this->animationSystem.addAnimation(this->idleUp,"idleUp");
	this->animationSystem.addAnimation(this->idleRight,"idleRight");
	this->animationSystem.addAnimation(this->idleLeft,"idleLeft");
}
void Player::initVariables()
{
	this->movementSpeed = 4.f;
	this->hpMax = 10;
	this->hp = hpMax;
	this->lastKeyPressed = 0;
	
}

void Player::initShape()
{
	//this->shape.setTexture(this->texture);
	this->shape.setScale(sf::Vector2f(3.f, 3.f));

}

Player::Player(float x, float y)
{
	this->shape.setPosition(x, y);

	this->initVariables();
	this->initShape();
	this->initAnimations();
}

Player::~Player()
{

}

//Accessors
const sf::Sprite & Player::getShape() const
{
	return this->shape;
}

const int & Player::getHp() const
{
	return this->hp;
}

const int & Player::getHpMax() const
{
	return this->hpMax;
}

void Player::setMovementSpeed(float speed)
{
	this->movementSpeed = speed;
}

//Functions
void Player::takeDamage(const int damage)
{
	if (this->hp > 0)
		this->hp -= damage;

	if (this->hp < 0)
		this->hp = 0;
}

void Player::gainHealth(const int health)
{
	if (this->hp < this->hpMax)
		this->hp += health;

	if (this->hp > this->hpMax)
		this->hp = this->hpMax;
}

void Player::updateInput()
{
	//idle check
	if(!this->isMovingHor  && !this->isMovingVer){
		switch (lastKeyPressed)
		{
		case 0:
		this->animationSystem.setAnimation("idleDown");
			break;
		case 1:
		this->animationSystem.setAnimation("idleUp");
			break;
		case 2:
		this->animationSystem.setAnimation("idleRight");
			break;
		case 3:
		this->animationSystem.setAnimation("idleLeft");
			break;
		
		default:
		this->animationSystem.setAnimation("idleDown");
			break;
		}
	}
	//Keyboard input
	//Left
	if (sf::Keyboard::isKeyPressed(sf::Keyboard::A))
	{
		if(!sf::Keyboard::isKeyPressed(sf::Keyboard::D)){
			this->shape.move(-this->movementSpeed, 0.f);
			this->animationSystem.setAnimation("walkLeft");
			this->isMovingHor = true;
			this->lastKeyPressed = 3;
		}else{
			this->isMovingHor = false;
		}
	}
	else if (sf::Keyboard::isKeyPressed(sf::Keyboard::D))
	{
		this->shape.move(this->movementSpeed, 0.f);
		this->animationSystem.setAnimation("walkRight");
		this->isMovingHor = true;
		this->lastKeyPressed = 2;
	}else{
		this->isMovingHor = false;
	}

	if (sf::Keyboard::isKeyPressed(sf::Keyboard::W))
	{
		if(!sf::Keyboard::isKeyPressed(sf::Keyboard::S)){
			this->shape.move(0.f, -this->movementSpeed);
			if(this->lastKeyPressed == 0 || !this->isMovingHor)
				this->animationSystem.setAnimation("walkUp");
			this->isMovingVer = true;
			this->lastKeyPressed = 1;
		}else{
			this->isMovingVer = false;
		}
	}
	else if (sf::Keyboard::isKeyPressed(sf::Keyboard::S))
	{
		this->shape.move(0.f, this->movementSpeed);
		if(this->lastKeyPressed == 1 || !this->isMovingHor)
			this->animationSystem.setAnimation("walkDown");
		this->isMovingVer = true;
		this->lastKeyPressed = 0;
	}else{
		this->isMovingVer = false;
	}



}

void Player::updateCollision(sf::Sprite otherSprite)
{
	if (this->shape.getGlobalBounds().intersects(otherSprite.getGlobalBounds()))
	{
		sf::FloatRect playerBounds = this->shape.getGlobalBounds();
    	sf::FloatRect otherBound   = otherSprite.getGlobalBounds();
		otherBound = sf::FloatRect(otherBound.left,otherBound.top,otherBound.width,otherBound.height - playerBounds.height);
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

void Player::updateWindowBoundsCollision(const sf::RenderTarget * target)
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

void Player::updateAnimation(){
	this->animationSystem.updateAnimations(this->shape);
}

void Player::update(const sf::RenderTarget* target)
{
	this->updateInput();

	//Window bounds collision
	this->updateWindowBoundsCollision(target);

	this->updateAnimation();
}

void Player::render(sf::RenderTarget * target)
{
	target->draw(this->shape);
}

void Player::move(float offsetX, float offsetY)
{
    this->shape.move(offsetX,offsetY);
}

Animation Player::getAnimation(){
	return this->animationSystem.getCurrentAnimation();
}
AnimationSystem Player::getAnimationSystem(){
	return this->animationSystem;
}