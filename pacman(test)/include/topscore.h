#ifndef TOPSCORE_H
#define TOPSCORE_H

#include <string>

class TopScore {
private:
    int score;
    std::string name;
    std::string filename;

public:
    TopScore(const std::string& file = "topscore.txt");
    
    void load();
    void save();
    
    int getScore() const { return score; }
    std::string getName() const { return name; }
    
    bool isBeaten(int newScore) const { return newScore > score; }
    void update(int newScore, const std::string& newName = "Player");
};

#endif
