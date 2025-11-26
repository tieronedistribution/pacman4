#include "../include/toxin.h"
#include <iostream>
#include <algorithm>
#include <chrono>

// === Toxin 类实现 ===

Toxin::Toxin(int id, int startX, int startY, int detection_range) 
    :Component(startX, startY, true), id(id), active(true), detection_range(detection_range) {
    position.x = startX;
    position.y = startY;
    previousPosition = position;
}

void Toxin::move(const Map& map, const Position& playerPosition, int detectionRange) {
    if (!active) return;
    
    previousPosition = position;
    
    Position newPosition = position;
    
    // 如果能看到玩家，就追逐玩家
    if (canSeePlayer(map, playerPosition, detectionRange)) {
        newPosition = findPlayerDirection(map, playerPosition, detectionRange);
    } else {
        // 随机移动
        newPosition = getRandomDirection(map);
    }
    
    // 验证移动是否有效
    if (map.isValidMove(newPosition.x, newPosition.y)) {
        position = newPosition;
    }
}

Position Toxin::findPlayerDirection(const Map& map, const Position& playerPosition, int detectionRange) const {
    Position direction = position;
    
    // 简单的追逐算法：向玩家方向移动
    if (position.x < playerPosition.x && map.isValidMove(position.x + 1, position.y)) {
        direction.x = position.x + 1;
    } else if (position.x > playerPosition.x && map.isValidMove(position.x - 1, position.y)) {
        direction.x = position.x - 1;
    } else if (position.y < playerPosition.y && map.isValidMove(position.x, position.y + 1)) {
        direction.y = position.y + 1;
    } else if (position.y > playerPosition.y && map.isValidMove(position.x, position.y - 1)) {
        direction.y = position.y - 1;
    }
    
    return direction;
}

Position Toxin::getRandomDirection(const Map& map) const {
    static std::vector<Position> directions = {
        Position(1, 0),   // 右
        Position(-1, 0),  // 左
        Position(0, 1),   // 下
        Position(0, -1)   // 上
    };
    
    std::vector<Position> validMoves;
    
    // 找出所有有效的移动方向
    for (const auto& dir : directions) {
        int newX = position.x + dir.x;
        int newY = position.y + dir.y;
        
        if (map.isValidMove(newX, newY)) {
            validMoves.push_back(Position(newX, newY));
        }
    }
    
    // 如果有有效移动，随机选择一个
    if (!validMoves.empty()) {
        std::random_device rd;
        std::mt19937 gen(rd());
        std::uniform_int_distribution<int> dist(0, validMoves.size() - 1);
        return validMoves[dist(gen)];
    }
    
    // 没有有效移动，保持原地
    return position;
}

bool Toxin::canSeePlayer(const Map& map, const Position& playerPosition, int range) const {
    int distance = calculateDistance(position, playerPosition);
    return distance <= range;
}

int Toxin::calculateDistance(const Position& pos1, const Position& pos2) const {
    return std::abs(pos1.x - pos2.x) + std::abs(pos1.y - pos2.y);
}

// === ToxinManager 类实现 ===

ToxinManager::ToxinManager() {
    // 初始化随机数生成器
    rng.seed(std::chrono::steady_clock::now().time_since_epoch().count());
}

void ToxinManager::initializeToxins(int count, const Map& map) {
    toxins.clear();
    
    for (int i = 0; i < count; ++i) {
        // 随机生成毒素位置（避开墙壁和边界）
        int x, y;
        bool validPosition = false;
        
        while (!validPosition) {
            std::uniform_int_distribution<int> xDist(1, map.getWidth() - 2);
            std::uniform_int_distribution<int> yDist(1, map.getHeight() - 2);
            
            x = xDist(rng);
            y = yDist(rng);
            
            // 检查位置是否有效（不是墙壁，且不与其他毒素重叠）
            if (map.isValidMove(x, y)) {
                validPosition = true;
                // 检查是否与其他毒素位置重叠
                for (const auto& toxin : toxins) {
                    if (toxin.getPosition().x == x && toxin.getPosition().y == y) {
                        validPosition = false;
                        break;
                    }
                }
            }
        }
        
        toxins.push_back(Toxin(i + 1, x, y, 3));
    }
}

void ToxinManager::updateToxins(const Map& map, const Position& playerPosition, int detectionRange) {
    for (auto& toxin : toxins) {
        if (toxin.isActive()) {
            toxin.move(map, playerPosition, detectionRange);
        }
    }
}

void ToxinManager::drawToxins(Map& map) const {
    for (const auto& toxin : toxins) {
        if (toxin.isActive()) {
            map.setCell(toxin.getPosition().x, toxin.getPosition().y, '#');
        }
    }
}

bool ToxinManager::checkPlayerCollision(const Position& playerPosition) const {
    for (const auto& toxin : toxins) {
        if (toxin.isActive() && toxin.getPosition() == playerPosition) {
            return true;
        }
    }
    return false;
}