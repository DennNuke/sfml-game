#include "../Scene/SceneManager.h"

class BattleScene : public Scene{
    protected:

	Soul player;
	sf::RectangleShape battleBox;
    Object fight,act;

	sf::Font font;
	sf::Text guiText;
    void battleInitVariables()
    {
		player = Soul(400.f,400.f,RED);
	    #pragma region battle box
		battleBox.setPosition({300,300});
		battleBox.setSize({200.f,200.f});
		battleBox.setOutlineColor(sf::Color::White);
		battleBox.setOutlineThickness(4.f);
		battleBox.setFillColor(sf::Color::Black);
	    #pragma endregion
        sf::Sprite battleSprite;
        battleSprite.setScale(1.f,1.f);
        battleSprite.setPosition(150,500);
        Animation battleAnim("./sprites/fight/battle.png",sf::IntRect({0,0},{696,697}),0.f);
        battleAnim.addKeyFrame(sf::IntRect({8,111},{110,42}));
        AnimationSystem battleAnimSys;
        battleAnimSys.addAnimation(battleAnim,"fight");

        this->fight.setSprite(battleSprite);
        this->fight.setAnimationSystem(battleAnimSys);
        this->fight.setAnimation("fight");

        battleAnim.deleteKeyFrame(0);
        battleAnim.addKeyFrame(sf::IntRect({8,9},{110,42}));
        battleAnimSys.addAnimation(battleAnim,"act");
        battleSprite.setPosition(200,500);

        this->act.setSprite(battleSprite);
        this->act.setAnimationSystem(battleAnimSys);
        this->act.setAnimation("act");
    }

    void battleInitFonts()
    {
	    if (!this->font.loadFromFile("./fonts/Freshman.ttf"))
	    {
		    std::cout << " ! ERROR::GAME::INITFONTS::COULD NOT LOAD Freshman.ttf" << "\n";
	    }
    }

    void battleInitText()
    {  
	    //Gui text init
	    this->guiText.setFont(this->font);
	    this->guiText.setFillColor(sf::Color::White);
	    this->guiText.setCharacterSize(32);
    }

    public:


    void battleUpdatePlayer(sf::RenderWindow& window)
    {
	    this->player.update(&window);
    }   
    void battleUpdateObjects(){
        this->fight.updateAnim();
        this->act.updateAnim();
    }
    void battleUpdateCollision()
    {
        sf::FloatRect battleBoxFixed(this->battleBox.getGlobalBounds().left + 4,
        this->battleBox.getGlobalBounds().top + 4,
        this->battleBox.getGlobalBounds().width- 8,
        this->battleBox.getGlobalBounds().height- 8);
		this->player.updateCollisionWithBox(battleBoxFixed);
    }

    void battleUpdateGui()
    {
	    
    }

    void battleRenderGui(sf::RenderTarget* target)
    {
	    target->draw(this->guiText);
    }
    void update(sf::RenderWindow& window) override {
	    
    }
    void battleDraw(sf::RenderTarget* target){
        this->battleRenderGui(target);
        target->draw(battleBox);
        this->player.render(target);
        this->fight.render(target);
        this->act.render(target);
    }
    void draw(sf::RenderWindow& window) override {

    }
    void handleInput(const sf::Event& event) override {
        // handle keyboard/mouse etc.
    }
	void loadNextScene(SceneManager& manager) override{}
};