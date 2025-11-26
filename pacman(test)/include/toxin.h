#ifndef TOXIN_H
#define TOXIN_H

#include "common.h"
#include "map.h"
#include "component.h"
#include <vector>
#include <random>

class Toxin: public Component{
private:
    Position position;
    Position previousPosition;
    int id;
    bool active;
    int detection_range;
    
public:
    Toxin(int id, int startX, int startY, int detection_range = 3);
    
    // 移动和AI
    void move(const Map& map, const Position& playerPosition, int detectionRange);
    Position findPlayerDirection(const Map& map, const Position& playerPosition, int detectionRange) const;
    Position getRandomDirection(const Map& map) const;
    
    // 状态获取
    Position getPosition() const { return position; }
    Position getPreviousPosition() const { return previousPosition; }
    bool isActive() const { return active; }
    void setActive(bool state) { active = state; }
    
    // 实现纯虚函数
    std::string getType() const override { return "Toxin"; }
    
    // 工具函数
    bool canSeePlayer(const Map& map, const Position& playerPosition, int range) const;
    int calculateDistance(const Position& pos1, const Position& pos2) const;
};

class ToxinManager {
private:
    std::vector<Toxin> toxins;
    std::mt19937 rng;
    
public:
    ToxinManager();
    
    // 毒素管理
    void initializeToxins(int count, const Map& map);
    void updateToxins(const Map& map, const Position& playerPosition, int detectionRange);
    void drawToxins(Map& map) const;
    
    // 碰撞检测
    bool checkPlayerCollision(const Position& playerPosition) const;
    
    // 获取信息
    size_t getToxinCount() const { return toxins.size(); }
    const std::vector<Toxin>& getToxins() const { return toxins; }
};

#endif