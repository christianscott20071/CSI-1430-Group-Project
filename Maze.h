/*Authors: Nate, Annika, Christian, Luciana
Assignment Title: Group Project - Candy Chase
Assignment Description: This program creates a maze
for the user to complete by progressing through all
3 levels.
Due Date: 12/06/2026
Date Created: 10/15/2026
Date Last Modified: 12/06/2026
*/


#ifndef Maze_h
#define Maze_h
#include "Tile.h"
#include <string>
using namespace std;
class Maze{

private:
    std::string line;
    static const int MAZE_SIZE = 25;

    Tile mazeMat[MAZE_SIZE][MAZE_SIZE];
    int height = 25;
    int width = 25;
    int tileSize = 30;
    int startX = 1;
    int startY = 1;
    int endX = 0;
    int endY = 0;
    int tele1X = 0;
    int tele1Y = 0;
    int tele2X = 0;
    int tele2Y = 0;
    int tele3X = 0;
    int tele3Y = 0;
    int tele4X = 0;
    int tele4Y = 0;
    int keyX = 0;
    int keyY = 0;
    int doorX = 0;
    int doorY = 0;

    public:
    Maze();
    //Description: This function sets the tile type
    //for a specific coordinate
    //Return: none
    //Precondition: a tile and two integers exist
    //Postcondition: that tile is set
    void setTile(Tile, int, int);
    //Description: This function returns the start x
    //Return: int
    //Precondition: none
    //Postcondition: the start x is returned
    int playerStartX();
    //Description: This function returns the start y
    //Return: int
    //Precondition: none
    //Postcondition: the start y is returned
    int playerStartY();
    //Description: This function returns the end x
    //Return: int
    //Precondition: none
    //Postcondition: the end x is returned
    int playerEndX();
    //Description: This function returns the end y
    //Return: int
    //Precondition: none
    //Postcondition: the end y is returned
    int playerEndY();
    //Description: This function returns the teleport1 x
    //Return: int
    //Precondition: none
    //Postcondition: the teleport1 x is returned
    int getTele1X();
    //Description: This function returns the teleport1 y
    //Return: int
    //Precondition: none
    //Postcondition: the teleport1 y is returned
    int getTele1Y();
    //Description: This function returns the teleport2 x
    //Return: int
    //Precondition: none
    //Postcondition: the teleport2 x is returned
    int getTele2X();
    //Description: This function returns the teleport2 y
    //Return: int
    //Precondition: none
    //Postcondition: the teleport2 y is returned
    int getTele2Y();
    //Description: This function returns the teleport3 x
    //Return: int
    //Precondition: none
    //Postcondition: the teleport3 x is returned
    int getTele3X();
    //Description: This function returns the teleport3 y
    //Return: int
    //Precondition: none
    //Postcondition: the teleport3 y is returned
    int getTele3Y();
    //Description: This function returns the teleport4 x
    //Return: int
    //Precondition: none
    //Postcondition: the teleport4 x is returned
    int getTele4X();
    //Description: This function returns the teleport4 y
    //Return: int
    //Precondition: none
    //Postcondition: the teleport4 y is returned
    int getTele4Y();
    //Description: This function returns the door x
    //Return: int
    //Precondition: none
    //Postcondition: the door x is returned
    int getDoorX();
    //Description: This function returns the door y
    //Return: int
    //Precondition: none
    //Postcondition: the door y is returned
    int getDoorY();
    //Description: This function clears the maze
    //Return: none
    //Precondition: none
    //Postcondition: the maze is cleared
    void clearMazeMat();
    //Description: This function returns the tile size
    //Return: int
    //Precondition: none
    //Postcondition: the tile size is returned
    int getTileSize();
    //Description: This function returns the height
    //Return: int
    //Precondition: none
    //Postcondition: the height is returned
    int getHeight();
    //Description: This function returns the width
    //Return: int
    //Precondition: none
    //Postcondition: the width is returned
    int getWidth();
    //Description: This function returns the tile at a
    //specific coordinate
    //Return: Tile
    //Precondition: two integers exist
    //Postcondition: the tile is returned
    Tile getTile(int, int);
    //Description: This function sets the maze by reading
    //a file and processing the data
    //Return: none
    //Precondition: an integer exists
    //Postcondition: the maze is set
    void setMaze(int);
};
#endif