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

class Enemy : public Entity {
private:
    char direction;

public:
    Enemy();

    Enemy(int, int);

    //Description: This function sets the direction
    //Return: none
    //Precondition: a char exists
    //Postcondition: the direction is set
    void setDirection(char);

    //Description: This function gets the direction
    //Return: char
    //Precondition: none
    //Postcondition: the direction is returned
    char getDirection();
};

#endif
