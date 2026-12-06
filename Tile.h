/*Authors: Nate, Annika, Christian, Luciana
Assignment Title: Group Project - Candy Chase
Assignment Description: This program creates a maze
for the user to complete by progressing through all
3 levels.
Due Date: 12/06/2026
Date Created: 10/15/2026
Date Last Modified: 12/06/2026
*/


#ifndef Tile_h
#define Tile_h

class Tile{
    public:
    enum TileType{
        PATH,
        WALL,
        LAVA,
        SPEEDUP,
        MUD,
        TELEPORT_1,
        TELEPORT_2,
        TELEPORT_3,
        TELEPORT_4,
        HIDDEN_LAVA,
        HIDDEN_WALL,
        KEY,
        DOOR,
        START,
        FINISH,
        COIN
    };
    Tile();
    Tile(TileType);
    //Description: This function returns the tile state
    //Return: int
    //Precondition: none
    //Postcondition: the tile state is returned
    int getTileState();
    //Description: This function returns a bool
    //based on the presence of a wall
    //Return: bool
    //Precondition: none
    //Postcondition: the bool is returned
    bool getIsWall();

    private:
    TileType type;
};

#endif