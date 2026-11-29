#include "heist.h"
int main() {
    GameEngine& game = GameEngine::getInstance();
    game.run();
    return 0;
}