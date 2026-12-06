/*Authors: Nate, Annika, Christian, Luciana
Assignment Title: Group Project - Candy Chase
Assignment Description: This program creates a maze
for the user to complete by progressing through all
3 levels.
Due Date: 12/06/2026
Date Created: 10/15/2026
Date Last Modified: 12/06/2026
*/


# pragma once
#include "Entity.h"
class Player : public Entity{
    private:
    int health;

    public:
    Player();
    Player(int, int);
    int getHealth();
    void damagePlayer(int);
    void startOver();
};