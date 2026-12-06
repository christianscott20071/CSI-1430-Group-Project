/*Authors: Nate, Annika, Christian, Luciana
Assignment Title: Group Project - Candy Chase
Assignment Description: This program creates a maze
for the user to complete by progressing through all
3 levels.
Due Date: 12/06/2026
Date Created: 10/15/2026
Date Last Modified: 12/06/2026
*/


#include "Entity.h"

    Entity::Entity(){
        
    }
    Entity::Entity(int x, int y) {
        xPos = x;
        yPos = y;
        startX = x;
        startY = y;
    }
    void Entity::updateStart(int newStartX, int newStartY) {
        startX = newStartX;
        startY = newStartY;
    }

    int Entity::getX(){
        return xPos;
    }
    int Entity::getY(){
        return yPos;
    }
    void Entity::updatePosition(int x, int y) {
        xPos = x;
        yPos = y;
    }

    void Entity::startOver() {
        xPos = startX;
        yPos = startY;
    }






