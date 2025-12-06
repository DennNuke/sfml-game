#include "SoulTest.cpp"

class TestScene2 : public Scene{
    private:
	Player player;
	Object wall,wall2,wall3,trigger;

	sf::Font font;
	sf::Text guiText;
    void initVariables()
    {

	    //initing wall
	    #pragma region wall
	    sf::Sprite wallSprite;
	    wallSprite.setPosition(100,100);
	    wallSprite.setScale(sf::Vector2f(0.5f,0.1f));

	    Animation staticWallAnim("./sprites/wall1.jpg",sf::IntRect({0,0},{1080,1080}),0.f); 
	    staticWallAnim.addKeyFrame(sf::IntRect({0,0},{1080,1080}));
	    AnimationSystem wallAnimSys;
	    wallAnimSys.addAnimation(staticWallAnim,"1");
	    this->wall.setAnimationSystem(wallAnimSys);
	    this->wall.setSprite(wallSprite);
	    this->wall.setAnimation("1");

		wallSprite.setPosition(300,300);
	    wallSprite.setScale(sf::Vector2f(0.1f,0.1f));
		this->wall2.setAnimationSystem(wallAnimSys);
	    this->wall2.setSprite(wallSprite);
	    this->wall2.setAnimation("1");

        wallSprite.setPosition(400,370);
	    wallSprite.setScale(sf::Vector2f(0.1f,0.1f));
		this->wall3.setAnimationSystem(wallAnimSys);
	    this->wall3.setSprite(wallSprite);
	    this->wall3.setAnimation("1");

        Animation trigger1("./sprites/black.png",sf::IntRect({0,0},{128,128}),0.f); 
	    trigger1.addKeyFrame(sf::IntRect({0,0},{128,128}));
	    AnimationSystem trigger2;
        trigger2.addAnimation(trigger1,"1");

        wallSprite.setPosition(0,400);
	    wallSprite.setScale(sf::Vector2f(0.3f,0.3f));

	    this->trigger.setAnimationSystem(trigger2);
	    this->trigger.setSprite(wallSprite);
	    this->trigger.setAnimation("1");

	    #pragma endregion
    }

    void initFonts()
    {
	    if (!this->font.loadFromFile("./fonts/Freshman.ttf"))
	    {
		    std::cout << " ! ERROR::GAME::INITFONTS::COULD NOT LOAD Freshman.ttf" << "\n";
	    }
    }

    void initText()
    {  
	    //Gui text init
	    this->guiText.setFont(this->font);
	    this->guiText.setFillColor(sf::Color::White);
	    this->guiText.setCharacterSize(32);
    }



    public:


    TestScene2(){
        this->initVariables();
	    this->initFonts();
	    this->initText();
    } 
    


    void updatePlayer(sf::RenderWindow& window)
    {
	    this->player.update(&window);
    }   
    void updateObjects(){
	    wall.updateAnim();
		wall2.updateAnim();
        wall3.updateAnim();
        trigger.updateAnim();
    }
    void updateCollision()
    {
	    //Check the collision with player
	    this->player.updateCollision(wall.getSprite());
		this->player.updateCollision(wall2.getSprite());
        this->player.updateCollision(wall3.getSprite());
    }

    void updateGui()
    {
	    std::stringstream ss;

	    ss << " - Points: " << this->player.getShape().getGlobalBounds().top << "\n"
	    	<< " - Health: " << this->player.getHp() << " / " << this->player.getAnimationSystem().getCurrentAnimationName() << "\n";

	    this->guiText.setString(ss.str());
    }

    void renderGui(sf::RenderTarget* target)
    {
	    target->draw(this->guiText);
    }
    void update(sf::RenderWindow& window) override {
	    this->updatePlayer(window);
	    this->updateCollision();
	    this->updateGui();
	    this->updateObjects();
	    
    }
    void draw(sf::RenderWindow& window) override {
        window.clear();

	    //Render stuff
	    this->wall.render(&window);

		this->wall2.render(&window);

        this->wall3.render(&window);

        this->trigger.render(&window);

	    this->player.render(&window);

	    //Render gui
	    this->renderGui(&window);

	    window.display();
    }
    void handleInput(const sf::Event& event) override {
        // handle keyboard/mouse etc.
    }
    void loadNextScene(SceneManager& manager) override{
        if(this->player.getShape().getGlobalBounds().intersects(this->trigger.getSprite().getGlobalBounds())){
            manager.setScene("test");
        }
    }
};