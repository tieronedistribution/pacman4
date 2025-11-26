#ifndef COOKIE_H
#define COOKIE_H

#include "component.h"
#include <vector>
#include <string>

// NEW : Introduce different cookies for better organisation
// NORMAL 10 pts, POWERUP 50 pts, FREEZE freeze enemy
enum class CookieType {
    NORMAL, 
    POWERUP,
    FREEZE
};

class Cookie : public Component {
    int points;
    CookieType cookieType;

public:
    Cookie(int xPos, int yPos, int pts = 10, CookieType type = CookieType::NORMAL);

    std::string getType() const override;
    int getPoints() const;

    bool isPowerUpCookie() const;
    bool isFreezeCookie() const; // NEW: to check if freeze
    CookieType getCookieType() const { return cookieType; }

    static std::vector<Cookie> generateRandomCookies(
        int level, int width, int height,
        int baseCookies = 20, int cookiesPerLevel = 10,
        int basePowerUps = 2);

    // NEW: Generate freeze cookies at the corner
    static std::vector<Cookie> generateFreezeCookies(
        int width, int height);
};


#endif

