#include "../include/cookie.h"
#include <random>
#include <vector>

Cookie::Cookie(int xPos, int yPos, int pts, CookieType type)
    : Component(xPos, yPos, false), points(pts), cookieType(type) {}

// NEW: updated constructor to use different cookie types
std::string Cookie::getType() const {
    switch(cookieType) {
        case CookieType::POWERUP:
            return "PowerUpCookie";
        case CookieType::FREEZE:
            return "FreezeCookie";
        case CookieType::NORMAL:
        default:
            return "Cookie";
    }
}

int Cookie::getPoints() const { return points; }

// NEW: Check if this is a freeze cookie or powerup
bool Cookie::isPowerUpCookie() const { 
    return cookieType == CookieType::POWERUP; 
}
bool Cookie::isFreezeCookie() const { 
    return cookieType == CookieType::FREEZE; 
}

//NEW: updated the random generation due to updated constructor
std::vector<Cookie> Cookie::generateRandomCookies(
    int level, int width, int height,
    int baseCookies, int cookiesPerLevel,
    int basePowerUps)
{
    std::vector<Cookie> cookies;

    int cookieCount = baseCookies + level * cookiesPerLevel;
    int powerUpCount = basePowerUps + level;

    std::mt19937 rng(level * 54321);
    std::uniform_int_distribution<int> distX(1, width - 2);
    std::uniform_int_distribution<int> distY(1, height - 2);

    for (int i = 0; i < cookieCount; i++)
    {
        int x = distX(rng);
        int y = distY(rng);
        cookies.emplace_back(x, y, 10, CookieType::NORMAL);
    }
    
    for (int i = 0; i < powerUpCount; i++)
    {
        int x = distX(rng);
        int y = distY(rng);
        cookies.emplace_back(x,y, 50, CookieType::POWERUP);
    }
    return cookies; 

}

//NEW: Generate freeze cookies at corners
std::vector<Cookie> Cookie::generateFreezeCookies(int width, int height) {
    std::vector<Cookie> freezeCookies;
    
    freezeCookies.emplace_back(1, 1, 0, CookieType::FREEZE);
    freezeCookies.emplace_back(width - 2, 1, 0, CookieType::FREEZE);
    freezeCookies.emplace_back(1, height - 2, 0, CookieType::FREEZE);
    freezeCookies.emplace_back(width - 2, height - 2, 0, CookieType::FREEZE);
    
    return freezeCookies;
}


