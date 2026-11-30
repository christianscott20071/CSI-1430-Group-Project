#include "Enemy.h"
    char direction;
    Enemy::Enemy() : Entity(0, 0) {}


    Enemy::Enemy(int x, int y){
        xPos = x;
        yPos = y;
        direction = '0';
    }

    void Enemy::setDirection(char dir){
        direction = dir;
    }
    char Enemy::getDirection(){
        return direction;
    }


