#include "../Scene/BattleScene.cpp"

class SoulTest : public BattleScene{
    private:
	public:
	SoulTest(){
        battleInitVariables();
		battleInitFonts();
		battleInitText();
    } 
	void update(sf::RenderWindow& window) override {
	    battleUpdateCollision();
		battleUpdateGui();
		battleUpdateObjects();
		battleUpdatePlayer(window);
    }
    void draw(sf::RenderWindow& window) override {
        window.clear();
		battleDraw(&window);
		window.display();
    }
};