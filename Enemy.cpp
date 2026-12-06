/*Authors: Nate, Annika, Christian, Luciana
Assignment Title: Group Project - Candy Chase
Assignment Description: This program creates a maze
for the user to complete by progressing through all
3 levels.
Due Date: 12/06/2026
Date Created: 10/15/2026
Date Last Modified: 12/06/2026
*/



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


