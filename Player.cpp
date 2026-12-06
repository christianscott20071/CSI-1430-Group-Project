/*Authors: Nate, Annika, Christian, Luciana
Assignment Title: Group Project - Candy Chase
Assignment Description: This program creates a maze
for the user to complete by progressing through all
3 levels.
Due Date: 12/06/2026
Date Created: 10/15/2026
Date Last Modified: 12/06/2026
*/


#include "Player.h"
    Player::Player(){

    }
    Player::Player(int x, int y){
        xPos = x;
        yPos = y;

    }
    int Player::getHealth(){
        return health;
    }
    void Player::damagePlayer(int dmg){
        health -= dmg;
    }
    void Player::startOver(){
        xPos = 1;
        yPos = 1;
    }
    