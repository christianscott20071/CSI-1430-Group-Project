/*Authors: Nate, Annika, Christian, Luciana
Assignment Title: Group Project - Candy Chase
Assignment Description: This program creates a maze
for the user to complete by progressing through all
3 levels.
Due Date: 12/06/2026
Date Created: 10/15/2026
Date Last Modified: 12/06/2026
*/


#ifndef Enemy_h
#define Enemy_h
#include "Entity.h"

class Enemy : public Entity{
private:
    char direction;
public:
    Enemy();
    Enemy(int, int);
    void setDirection(char);
    char getDirection();
};

#endif