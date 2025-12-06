#include "Game.h"


int main(){

    srand(static_cast<unsigned>(time(0)));

    //Init game enggne
    Game game;

    //Game loop
    while(game.running()){

        // Update
        game.update();

        // Render
        game.render();
    }
    return 0;
}
