#include "Game.h"
void Game::initWindow()
{
	this->title = "Game";
	this->isFullscreen = false;
	this->videoMode = sf::VideoMode(800, 600);
	this->window = new sf::RenderWindow(this->videoMode, title, sf::Style::Close | sf::Style::Titlebar);
	this->window->setFramerateLimit(60);
}
void Game::initScenes(){
	this->sceneManager.addScene("test",std::make_unique<TestScene>());
	this->sceneManager.addScene("test2",std::make_unique<TestScene2>());
	this->sceneManager.addScene("soulTest2",std::make_unique<SoulTest>());
	this->sceneManager.setScene("soulTest2");
}
Game::Game()
{
	this->initWindow();
	this->initScenes();
}

Game::~Game()
{
	delete this->window;
}

const bool Game::running() const
{
	return this->window->isOpen() /*&& this->endGame == false*/;
}

void Game::pollEvents()
{
	while (this->window->pollEvent(this->sfmlEvent))
	{
		switch (this->sfmlEvent.type)
		{
		case sf::Event::Closed:
			this->window->close();
			break;
		case sf::Event::KeyPressed:
			if (this->sfmlEvent.key.code == sf::Keyboard::Escape)
				this->window->close();
			else if (this->sfmlEvent.key.code == sf::Keyboard::F4){
				if(isFullscreen){
					this->window->create(videoMode, this->title, sf::Style::Default);
				}else{
					this->window->create(videoMode, this->title, sf::Style::Fullscreen);
				}
				this->isFullscreen = !this->isFullscreen;
				this->window->setFramerateLimit(60);
			}
			break;
		}
	}
}

void Game::update()
{
	this->pollEvents();
	this->sceneManager.update(*this->window);
}

void Game::render()
{
	this->sceneManager.draw(*this->window);
}

//Functions