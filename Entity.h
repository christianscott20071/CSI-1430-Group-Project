/*Authors: Nate, Annika, Christian, Luciana
Assignment Title: Group Project - Candy Chase
Assignment Description: This program creates a maze
for the user to complete by progressing through all
3 levels.
Due Date: 12/06/2026
Date Created: 10/15/2026
Date Last Modified: 12/06/2026
*/

#ifndef Entity_h
#define Entity_h

class Entity {
public:
    Entity();

    Entity(int, int);

    //Description: This function resets x and y
    //to the start position
    //Return: none
    //Precondition: none
    //Postcondition: x and y are reset
    void startOver();

    //Description: This function returns x
    //Return: int
    //Precondition: none
    //Postcondition: x is returned
    int getX();

    //Description: This function returns y
    //Return: int
    //Precondition: none
    //Postcondition: y is returned
    int getY();

    //Description: This function updates the position
    //Return: none
    //Precondition: two integers exist
    //Postcondition: the position is updated
    void updatePosition(int, int);

    //Description: This function updates the start position
    //Return: none
    //Precondition: two integers exist
    //Postcondition: the start is updated
    void updateStart(int, int);

protected:
    int xPos;
    int yPos;
    int startX;
    int startY;
};
#endif
