#ifndef GAME_ENGINE_H
#define GAME_ENGINE_H

//NEW added topscore.h
#include "topscore.h"
#include "map.h"
#include "common.h"
#include "level.h"
#include "player.h"
#include "inputhandler.h"
#include "toxin.h"
#include <thread>
#include <vector>
#include <memory>

// declaration for Player and Toxin class
class Player;
class ToxinManager;


class GameEngine{
private:
    std::atomic<int> curr_level;
    std::atomic<int> total_score;
    TopScore topScore;
    Map gameMap;
    Player player;
    ToxinManager toxins;
    std::vector<std::thread> gameThreads;
    std::unique_ptr<InputHandler> inputHandler;
    std::atomic<bool> gameRunning{false};
    std::atomic<bool> levelCompleted{false};
    
public:
    GameEngine();
    ~GameEngine();
    // main loop
    void initializeGame();
    void startGame();
    void stopGame();
    void cleanup();
    // thread management
    void startAllThread();
    void stopAllThread();
    //thread
    void inputThread();
    void gameControllerThread();
    void toxinThread();
    void freezeThread();

    
    // fetch toxin parameters here! 
    int getToxinSpeed() const;
    int getToxinDetectionRange() const;

    // game state
    void setGameState(GameState state);
    bool isGameRunning() const {return gameRunning.load();}
    int getCurrentLevel() const{return curr_level.load();}
    int getTotalScore() const{return total_score.load();}
    
    // game logic
    void checkCookieCollection();
    void levelComplete();
    void renderGame();

    //NEW: added top score method:
    TopScore& getTopScore() { return topScore; } 

    // this is left for other thread
    Map& getMap() {return gameMap;}
};

#endif