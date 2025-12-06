#pragma once
#include "TestScenes/TestScene.cpp"

class Game
{
private:
	std::string title; 
	sf::VideoMode videoMode;
	sf::RenderWindow* window;
	bool endGame;
	sf::Event sfmlEvent;
	SceneManager sceneManager;

	bool isFullscreen;

	void initWindow();
	void initScenes();


public:
	//Constructors and Destructors
	Game();
	~Game();

	//Accessors

	//Modifiers

	//Functions
	const bool running() const;
	void pollEvents();

	void update();

	void render();
};