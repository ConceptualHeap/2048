#include "Game.h"

int main() {

    Game game;
    
    if (!game.init()) {
        return EXIT_FAILURE;
    }
    game.run();
    game.destroy();

    return EXIT_SUCCESS;

}
