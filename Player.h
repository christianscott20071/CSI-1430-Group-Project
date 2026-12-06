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

class Player : public Entity {
public:
    Player();

    Player(int, int);

    //Description: This function resets x and y
    //to the start position
    //Return: none
    //Precondition: none
    //Postcondition: x and y are reset
    void startOver();
};
