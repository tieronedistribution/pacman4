#ifndef MAP_H
#define MAP_H

#include "common.h"
#include "wall.h"
#include "cookie.h"
#include "player.h"
#include "toxin.h"
#include <vector>
#include <set>

class Player;
class ToxinManager;

class Map{
private:
    static const int WIDTH = 22;
    static const int HEIGHT = 22;
    char grid[HEIGHT][WIDTH];
    std::vector<Wall> walls;
    std::vector<Cookie> cookies;

    //NEW: methods for wall generation
    bool isPositionOccupied(int x, int y) const; //check if has cookies
    bool isReachable(int startX, int startY, int targetX, int targetY) const; //BFS pathway verification
    bool areAllCookiesReachable(int playerX, int playerY) const;
     
public:
    Map();
    
    // map adjustment
    void initializeLevel(int level = 1);
    void addWall(const Wall& wall);
    void addCookie(const Cookie& cookie);
    char getCell(int x, int y) const;
    void setCell(int x, int y, char value);
    void clearCell(int x, int y);
    void display(const Player& player, const ToxinManager& toxins) const;
    // movement validation
    bool isValidMove(int x, int y) const;
    // map info fetch
    bool isEdge(int x, int y) const;
    bool isWall(int x, int y) const;
    bool isCookie(int x, int y) const;
    bool isFreezeCookie(int x, int y) const;  // NEW: Check for freeze cookie
    int getWidth() const {return WIDTH;}
    int getHeight() const {return HEIGHT;}
    Cookie* getCookieAt(int x, int y) const;
    void removeCookie(int x, int y);

    const std::vector<Wall>& getWall() const{return walls;}
    const std::vector<Cookie>& getCookies() const{return cookies;}

    // NEW: Wall generation methods
    void generateRandomWalls(int level, int playerX, int playerY);
    void clearWalls();  // NEW: reset walls
};



#endif