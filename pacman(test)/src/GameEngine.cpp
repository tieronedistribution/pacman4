#include "../include/GameEngine.h"
#include<iostream>
#include<chrono>
#include<thread>
#include<memory>

SharedGameData g_sharedData; // use 'extern' to fetch the date!
std::mutex g_displayMutex;
std::atomic<bool> gameRunning(false);

GameEngine::GameEngine()
    : gameMap(), player(), gameRunning(false), curr_level(1), total_score(0),
    topScore("topscore.txt") // NEW: add score text 
    {
    initializeGame();
}

 
GameEngine::~GameEngine(){
    // this will stop the game as soon as the object is not in scope.
    cleanup();
}

void GameEngine::initializeGame(){
    //initialize the game
    std::cout << "Initializing Pacman Game..." << std::endl;
    gameRunning = true;
    curr_level = 1;
    total_score = 0;
    g_sharedData.score.store(0);
    g_sharedData.lives.store(3);
    g_sharedData.currentLevel.store(1); //
    g_sharedData.gameState.store(GameState::RUNNING);
    g_sharedData.freezeEffect.deactivate();  // NEW: Reset freeze effect
    gameMap.initializeLevel(curr_level);
    player.resetPosition();
    inputHandler.reset(new InputHandler(player, gameMap, gameRunning));
    std::cout << "Game initialized successfully! level: " << curr_level << std::endl;

    //NEW: Show top score
    std::cout << "\n Top Score: " << topScore.getScore() 
              << " Name: " << topScore.getName() << " ---\n\n";

    // NEW: Generate cookies 
    auto cookies = Cookie::generateRandomCookies(
        curr_level, 
        gameMap.getWidth(), 
        gameMap.getHeight()
    );
    
    // NEW: create regular and power-up cookies
    for (const auto& cookie : cookies) {
        gameMap.addCookie(cookie);
    }

    // NEW: create freeze cookie by the corners
    auto freezeCookies = Cookie::generateFreezeCookies(
        gameMap.getWidth(), 
        gameMap.getHeight()
    );
    for (const auto& freezeCookie : freezeCookies) {
        gameMap.addCookie(freezeCookie);
    }

    // NEW: generate and validate the random walls
    int playerX = player.getX();
    int playerY = player.getY();
    gameMap.generateRandomWalls(curr_level, playerX, playerY);
    // generate toxins
    toxins.initializeToxins(curr_level * 2, gameMap);

    // output initialize result
    std::cout << "Player starting position: (" << player.getX() << ", " << player.getY() << ")" << std::endl;
    std::cout << "Walls count: " << gameMap.getWall().size() << std::endl;
    std::cout << "Cookies count: " << gameMap.getCookies().size() << std::endl;
    std::cout << "Toxins count: " << toxins.getToxinCount() << std::endl;
    gameRunning = true;

}

//void GameEngine::select_level(){
    // level selection and display
   // std::cout << "Level chose:" << LevelSelector::level_to_string(curr_level) << std::endl;
//}



void GameEngine::startGame(){
    std::cout << "Starting game threads..." << std::endl;
    startAllThread();
}

void GameEngine::stopGame(){
    std::cout << "Stopping game..." << std::endl;
    gameRunning = false;
    g_sharedData.gameState = GameState::GAME_OVER;
    stopAllThread();
}

// thread 2: input handler
void GameEngine::inputThread(){
    //std::cout << "Input Thread (Thread 2) started" << std::endl;
    inputHandler->startInputThread();
    while(gameRunning){
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
        if (player.getLives() <= 0){
            gameRunning = false;
            break;
        }
    }
    inputHandler->stopInputThread();
    //std::cout << "Input Thread (Thread 2) stopped" << std::endl;
}

// thread 3: game controller
void GameEngine::gameControllerThread(){
    //std::cout << "Game Controller Thread (Thread 3) started" << std::endl;
    auto lastUpdateTime = std::chrono::steady_clock::now();
    const std::chrono::milliseconds updateInterval(100); // 10 FPS for game logic
    bool levelCompleted = false;
    while(gameRunning){
        auto currentTime = std::chrono::steady_clock::now();
        auto elapsedTime = currentTime - lastUpdateTime;
        if (elapsedTime >= updateInterval){
            checkCookieCollection();
            renderGame();
            lastUpdateTime = currentTime;
            if (gameMap.getCookies().empty() && !levelCompleted){
                levelCompleted = true;
                levelComplete();
            }
        }
        std::this_thread::sleep_for(std::chrono::milliseconds(10));
        if (player.getLives() <= 0){
            gameRunning = false;
            break;
        }
    }
    //std::cout << "Game Controller Thread (Thread 3) stopped" << std::endl;
}

// thread 4: toxins
void GameEngine::toxinThread(){
    //std::cout<< "toxin thread (Thread 4) started" << std::endl;
    while (g_sharedData.gameState == GameState::RUNNING){
            if(!g_sharedData.freezeEffect.isActive()){
                toxins.updateToxins(gameMap, player.getPosition(), getToxinDetectionRange());
            }
            // check for collision
            if(toxins.checkPlayerCollision(player.getPosition())){
                int currentLives = g_sharedData.lives.load();
                g_sharedData.lives.store(currentLives - 1);
                std::cout << "You are caught by toxin! Lives left: " << g_sharedData.lives << std::endl;
                g_sharedData.redrawNeeded = true;
            }
            std::this_thread::sleep_for(std::chrono::milliseconds(getToxinSpeed()));
        }
    //std::cout << "toxin Thread (Thread 4) stopped" << std::endl;
}

// thread 5: freeze thread (exists for only 5 secs)
void GameEngine::freezeThread(){
    g_sharedData.freezeEffect.activate();
    std::chrono::seconds freezeInterval(5);
    if(g_sharedData.freezeEffect.getRemainingSeconds() <= 0){
        g_sharedData.freezeEffect.deactivate();
    }
}

void GameEngine::startAllThread(){
    gameThreads.emplace_back(&GameEngine::inputThread, this);
    gameThreads.emplace_back(&GameEngine::gameControllerThread, this);
    gameThreads.emplace_back(&GameEngine::toxinThread, this);
    std::cout << "All game threads started!" << std::endl;
}

void GameEngine::stopAllThread(){
    // stop all the thread
    for (auto& thread : gameThreads){
        if (thread.joinable()){
            thread.join();
        }
    }
    gameThreads.clear();
}

// game logic

void GameEngine::checkCookieCollection() {
    Position player_pos = player.getPosition();
    Cookie* cookie = gameMap.getCookieAt(player_pos.x, player_pos.y);
    if(cookie){
        int points = cookie->getPoints();
        player.addScore(points);
        total_score += points;
        g_sharedData.score.store(total_score);
        // deal with power up cookie
        if(cookie -> isPowerUpCookie()){
            player.addScore(50);
            total_score += 50;
        }
        if(cookie->isFreezeCookie()){
            //Message text;
            //text.addMessage("toxins are now freezed for 5s!!!", std::chrono::seconds(5));
            //text.activate();
            //g_sharedData.messages.push_back(text);
            std::cout << "toxins are now freeze for 5 sec!!!" << std::endl;
            gameThreads.emplace_back(&GameEngine::freezeThread, this);
        }
        // remove cookie
        gameMap.removeCookie(player_pos.x, player_pos.y);
    }
}

void GameEngine::levelComplete(){
    if(levelCompleted)return;
    levelCompleted = true;
    std::cout << "=== LEVEL " << curr_level << " COMPLETE! ===" << std::endl;
    int curr_total_score = total_score;
    total_score += curr_level * 100; // bonus point
    int levelBonus = curr_level * 100;
    total_score += levelBonus;
    player.addScore(levelBonus);
    curr_level++;

    // check if all level completed
    if(curr_level > 3){
        std::cout << "=== Congratulations ! You beat the game ! ===" << std::endl;
        gameRunning = false;
        return;
    }
    
    std::cout << "Advancing to level " << curr_level << std::endl;
    //std::cout << "Total score: " << total_score << std::endl;
    gameMap.initializeLevel(curr_level);
    player.resetPosition();
    auto cookies = Cookie::generateRandomCookies(
        curr_level,
        gameMap.getWidth(),
        gameMap.getHeight()
    );
    for(const auto& cookie : cookies){
        gameMap.addCookie(cookie);
    }
    auto freezeCookies = Cookie::generateFreezeCookies(
        gameMap.getWidth(),
        gameMap.getHeight()
    );
    for(const auto& freezeCookie : freezeCookies){
        gameMap.addCookie(freezeCookie);
    }
    int playerX = player.getX();
    int playerY = player.getY();
    gameMap.generateRandomWalls(curr_level, playerX, playerY);
    toxins.initializeToxins(curr_level * 2, gameMap);
    
    g_sharedData.currentLevel.store(curr_level);
    g_sharedData.score.store(total_score);
    levelCompleted = false;
}

int GameEngine::getToxinSpeed() const{
    //fetch the toxin speed for different level (in millisecond here!)
    switch(curr_level){
        case level::EASY: return 500;// you can change the value as you want!
        case level::MODERATE: return 300;// you can change the value as you want!
        case level::HARD: return 100;// you can change the value as you want!
        default: return 500;// you can change the value as you want!
    }
}

int GameEngine::getToxinDetectionRange() const{
    switch(curr_level){
        case level::EASY: return 2;// you can change the value as you want!
        case level::MODERATE: return 5;// you can change the value as you want!
        case level::HARD: return 8;// you can change the value as you want!
        default: return 2;// you can change the value as you want!
    }
}

void GameEngine::setGameState(GameState state){
    g_sharedData.gameState = state;
}

void GameEngine::renderGame(){
    system("clear");
    std::cout << "=== PACMAN === Level: " << curr_level << " Score: " << total_score << " Lives: " << player.getLives() << " Top Score: "<< topScore.getScore() << std::endl;
    std::cout << "Controls: WASD to move, Q to quit" << std::endl << std::endl;
    //for(auto& m: g_sharedData.messages){
    //    if(!m.ifExpired()){
    //        m.display();
    //    }else{
    //        m.expire();
    //    }
    //}
    if(g_sharedData.freezeEffect.isActive()){
        std::cout << "Toxins frozen for " << g_sharedData.freezeEffect.getRemainingSeconds() << "seconds" << std::endl;
    }
    gameMap.display(player, toxins);
    std::cout << std::endl;
}

void GameEngine::cleanup(){
    stopGame();
    //std::cout << "Game engine cleaned up!" << std::endl;
}