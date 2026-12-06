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

class Entity{
    public:
    Entity();
    Entity(int, int);
    void startOver();
    int getX();
    int getY();
    void updatePosition(int, int);
    void updateStart(int, int);

protected:
    int xPos;
    int yPos;
    int startX;
    int startY;

};
#endif