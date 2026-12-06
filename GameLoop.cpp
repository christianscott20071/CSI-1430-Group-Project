/*Authors: Nate, Annika, Christian, Luciana
Assignment Title: Group Project - Candy Chase
Assignment Description: This program creates a maze
for the user to complete by progressing through all
3 levels.
Due Date: 12/06/2026
Date Created: 10/15/2026
Date Last Modified: 12/06/2026
*/

#include <climits>
#include <fstream>
#include "SDL_Plotter.h"
#include "Enemy.h"
#include "Player.h"
#include "Maze.h"
#include "Tile.h"
#include <cstdlib>
#include <vector>
using namespace std;

struct MoveOption {
    int x;
    int y;
};

//Description: This function updates the enemy position which
//is generally towards the player but sometimes random
//Return: none
//Precondition: an enemy, a player, and a maze exist
//Postcondition: the enemy position is updated
void updateEnemy(Enemy &enemy, Player player, Maze maze);

//Description: This function draws a PPM image
//Return: none
//Precondition: a plotter, string, and two integers exist
//Postcondition: the image is drawn
void drawImage(SDL_Plotter &p, string filename, int startX, int startY);

//Description: This function draws the maze
//Return: none
//Precondition: a plotter and maze exist
//Postcondition: the maze is drawn
void drawMaze(SDL_Plotter &p, Maze m);

//Description: This function draws the player
//Return: none
//Precondition: a plotter and player exist
//Postcondition: the player is drawn
void drawPlayer(SDL_Plotter &p, Player &play);

//Description: This function draws the enemy
//Return: none
//Precondition: a plotter and enemy exist
//Postcondition: the enemy is drawn
void drawEnemy(SDL_Plotter &p, Enemy &en);

//Description: This function draws the hearts
//and coins
//Return: none
//Precondition: a plotter, and two integers exist
//Postcondition: the HUD is drawn
void drawHUD(SDL_Plotter &p, int coins, int hp);

int main(int argc, char **argv) {
    bool onTitleScreen = true;
    int level = 1;
    Maze maze;
    maze.setMaze(level);
    SDL_Plotter plot(maze.getHeight() * maze.getTileSize() + 50,
                     maze.getWidth() * maze.getTileSize(), true);
    Player player(maze.playerStartX(), maze.playerStartY());
    Enemy enemy(maze.playerStartX(), maze.playerStartY());
    bool level_complete = false;
    char key;
    int newX = 0;
    int newY = 0;
    int changeX = 0;
    int changeY = 0;
    bool isHiddenSpike = false;
    bool changeToSpike = false;
    bool hiddenTile = false;
    bool changeTile = false;
    bool skip = false;
    int moveEnemy = 0;
    int numCoins = 0;
    const int totalCoins = 6;
    int health = 3;
    int dy;
    int dx;
    int safeFrames = 20;
    bool hardMode = false;
    char mode;

    plot.initSound("sounds/Coin.wav");
    plot.initSound("sounds/hidden.wav");
    plot.initSound("sounds/hitHurt.wav");
    plot.initSound("sounds/key.wav");
    plot.initSound("sounds/lava.wav");
    plot.initSound("sounds/hiddenLava.wav");
    plot.initSound("sounds/levelUp.wav");
    plot.initSound("sounds/mud.wav");
    plot.initSound("sounds/speed.wav");
    plot.initSound("sounds/tele.wav");
    plot.initSound("sounds/Step.wav");
    plot.initSound("sounds/wall.wav");
    plot.initSound("sounds/win.wav");
    plot.initSound("sounds/lose.wav");

    drawImage(plot, "candyTitleS.PPM",
              0, 0);
    plot.update();

    while (!plot.getQuit() && onTitleScreen) {
        if (plot.kbhit()) {
            mode = plot.getKey();
            if (mode == 'H' || mode == 'h') {
                hardMode = true;
                health = 1;
                onTitleScreen = false;
            } else if (mode == 'E' || mode == 'e') {
                hardMode = false;
                onTitleScreen = false;
            }
        }
        plot.Sleep(30);
    }


    while (!plot.getQuit()) {
        if (plot.kbhit()) {
            key = plot.getKey();
            newX = player.getX();
            newY = player.getY();
            dy = 0;
            dx = 0;

            switch (key) {
                case 'w':
                case UP_ARROW:
                    dy = -1;
                    break;
                case 's':
                case DOWN_ARROW:
                    dy = 1;
                    break;
                case 'a':
                case LEFT_ARROW:
                    dx = -1;
                    break;
                case 'd':
                case RIGHT_ARROW:
                    dx = 1;
                    break;
            }

            newY += dy;
            newX += dx;
            isHiddenSpike = false;
            level_complete = false;

            if (!maze.getTile(newX, newY).getIsWall()) {
                switch (maze.getTile(newX, newY).getTileState()) {
                    case 0:
                        plot.playSound("sounds/Step.wav");
                        break;
                    case 2:
                        plot.playSound("sounds/lava.wav");
                        newX = maze.playerStartX();
                        newY = maze.playerStartY();
                        health--;
                        break;
                    case 3:
                        plot.playSound("sounds/speed.wav");
                        if (maze.getTile(newX + dx, newY + dy).
                            getTileState() == 0 ||
                            maze.getTile(newX + dx, newY + dy).
                            getTileState() == 3) {
                            newY += dy;
                            newX += dx;
                        }
                        break;
                    case 4:
                        plot.playSound("sounds/mud.wav");
                        skip = !skip;
                        if (skip) {
                            newY += -1 * dy;
                            newX += -1 * dx;
                        }
                        break;

                    case 5:
                        plot.playSound("sounds/tele.wav");
                        newX = maze.getTele2X();
                        newY = maze.getTele2Y();
                        break;
                    case 6:
                        plot.playSound("sounds/tele.wav");
                        newX = maze.getTele1X();
                        newY = maze.getTele1Y();
                        break;

                    case 7:
                        plot.playSound("sounds/tele.wav");
                        newX = maze.getTele4X();
                        newY = maze.getTele4Y();
                        break;
                    case 8:
                        plot.playSound("sounds/tele.wav");
                        newX = maze.getTele3X();
                        newY = maze.getTele3Y();
                        break;
                    case 9:
                        plot.playSound("sounds/hiddenLava.wav");
                        hiddenTile = true;
                        isHiddenSpike = true;
                        break;
                    case 10:
                        plot.playSound("sounds/hidden.wav");
                        hiddenTile = true;
                        isHiddenSpike = false;
                        break;
                    case 11:
                        maze.setTile(Tile(Tile::PATH), newX, newY);
                        maze.setTile(Tile(Tile::PATH), maze.getDoorX(),
                                     maze.getDoorY());
                        plot.playSound("sounds/key.wav");
                        break;
                    case 14:
                        plot.playSound("sounds/levelUp.wav");
                        level_complete = true;
                        break;
                    case 15:
                        plot.playSound("sounds/Coin.wav");
                        numCoins++;
                        maze.setTile(Tile(Tile::PATH), newX, newY);
                        break;
                }

                player.updatePosition(newX, newY);

                if (changeTile && (changeX != player.getX()
                                   || changeY != player.getY())) {
                    if (changeToSpike) {
                        maze.setTile(Tile(Tile::LAVA),
                                     changeX, changeY);
                    } else if (!changeToSpike) {
                        maze.setTile(Tile(Tile::WALL),
                                     changeX, changeY);
                    }
                    changeTile = false;
                    changeToSpike = false;
                }

                if (hiddenTile == true) {
                    changeX = player.getX();
                    changeY = player.getY();
                    changeTile = true;
                    if (isHiddenSpike) changeToSpike = true;
                    else changeToSpike = false;
                }
                hiddenTile = false;
                isHiddenSpike = false;

                if (level_complete) {
                    if (!hardMode) {
                        health = 3;
                    }
                    safeFrames = 5;
                    level++;
                    changeTile = false;
                    skip = false;
                    enemy.updatePosition(1, 1);

                    if (level > 3) {
                        plot.clear();
                        if (numCoins == totalCoins) {
                            drawImage(plot,
                                      "YouWinPerfect.ppm"
                                      , 0, 0);
                        } else {
                            drawImage(plot,
                                      "YouWin.ppm"
                                      , 0, 0);
                        }
                        plot.playSound("sounds/win.wav");
                        plot.update();
                        plot.setQuit(true);
                        plot.Sleep(3000);
                    } else {
                        maze.setMaze(level);
                        player.updateStart(maze.playerStartX(),
                                           maze.playerStartY());
                        player.updatePosition(maze.playerStartX(),
                                              maze.playerStartY());
                    }
                }
            } else if (dx != 0 || dy != 0) {
                plot.playSound("sounds/wall.wav");
            }
        }
        plot.clear();
        drawMaze(plot, maze);
        drawPlayer(plot, player);
        moveEnemy++;
        if (moveEnemy % 2 != 0) updateEnemy(enemy, player, maze);
        drawEnemy(plot, enemy);
        drawHUD(plot, numCoins, health);
        if (safeFrames > 0) {
            safeFrames--;
        } else if (player.getX() == enemy.getX() && player.getY()
                   == enemy.getY()) {
            plot.playSound("sounds/hitHurt.wav");
            health--;
            player.startOver();
            safeFrames = 20;
        }
        if (health <= 0) {
            plot.clear();
            drawImage(plot, "YouLose.ppm",
                      0, 0);
            plot.playSound("sounds/lose.wav");
            plot.update();
            plot.Sleep(3000);
            plot.setQuit(true);
        }
        plot.update();
        plot.Sleep(10);
    }
    return 0;
}

void updateEnemy(Enemy &enemy, Player player, Maze maze) {
    int distance = INT_MAX;
    MoveOption bestOption;
    vector<MoveOption> options;

    if ((enemy.getY() - 1 >= 0 && enemy.getY() < maze.getHeight())
        && (enemy.getX() - 1 >= 0 && enemy.getX() < maze.getWidth())
        && maze.getTile(enemy.getX(), enemy.getY() - 1).getTileState() != Tile::WALL
        && enemy.getDirection() != 's') {
        options.push_back({enemy.getX(), enemy.getY() - 1});
    }

    if ((enemy.getX() + 1 >= 0 && enemy.getX() < maze.getWidth())
        && (enemy.getY() - 1 >= 0 && enemy.getY() < maze.getHeight())
        && maze.getTile(enemy.getX() + 1, enemy.getY()).getTileState() != Tile::WALL
        && enemy.getDirection() != 'w') {
        options.push_back({enemy.getX() + 1, enemy.getY()});
    }

    if (enemy.getY() + 1 >= 0 && enemy.getY() < maze.getHeight()
        && (enemy.getX() - 1 >= 0 && enemy.getX() < maze.getWidth())
        && maze.getTile(enemy.getX(), enemy.getY() + 1).getTileState() != Tile::WALL
        && enemy.getDirection() != 'n') {
        options.push_back({enemy.getX(), enemy.getY() + 1});
    }

    if ((enemy.getX() - 1 >= 0 && enemy.getX() < maze.getWidth())
        && (enemy.getY() - 1 >= 0 && enemy.getY() < maze.getHeight())
        && maze.getTile(enemy.getX() - 1, enemy.getY()).getTileState() != Tile::WALL
        && enemy.getDirection() != 'e') {
        options.push_back({enemy.getX() - 1, enemy.getY()});
    }

    if (options.empty()) {
        if ((enemy.getY() - 1 >= 0 && enemy.getY() < maze.getHeight())
            && maze.getTile(enemy.getX(), enemy.getY() - 1).getTileState() != Tile::WALL) {
            options.push_back({enemy.getX(), enemy.getY() - 1});
        }

        if ((enemy.getX() + 1 >= 0 && enemy.getX() < maze.getWidth())
            && maze.getTile(enemy.getX() + 1, enemy.getY()).getTileState() != Tile::WALL) {
            options.push_back({enemy.getX() + 1, enemy.getY()});
        }

        if ((enemy.getY() + 1 >= 0 && enemy.getY() < maze.getHeight())
            && maze.getTile(enemy.getX(), enemy.getY() + 1).getTileState() != Tile::WALL) {
            options.push_back({enemy.getX(), enemy.getY() + 1});
        }

        if ((enemy.getX() - 1 >= 0 && enemy.getX() < maze.getWidth())
            && maze.getTile(enemy.getX() - 1, enemy.getY()).getTileState() != Tile::WALL) {
            options.push_back({enemy.getX() - 1, enemy.getY()});
        }
    }

    if (!options.empty()) {
        if (rand() % 100 < 15) {
            bestOption = options[rand() % options.size()];
        } else {
            for (int i = 0; i < options.size(); i++) {
                if (abs((options[i].x - player.getX())) +
                    abs(options[i].y - player.getY()) < distance) {
                    bestOption = options[i];
                    distance = abs((options[i].x - player.getX())) +
                               abs(options[i].y - player.getY());
                }
            }
        }

        if (bestOption.x > enemy.getX()) enemy.setDirection('e');
        if (bestOption.x < enemy.getX()) enemy.setDirection('w');
        if (bestOption.y < enemy.getY()) enemy.setDirection('n');
        if (bestOption.y > enemy.getY()) enemy.setDirection('s');

        enemy.updatePosition(bestOption.x, bestOption.y);
    }
}

void drawImage(SDL_Plotter &p, string filename, int startX, int startY) {
    string filepath = "images/" + filename;
    ifstream inFile;
    string line;
    int wid, height;
    int currX = startX;
    int currY = startY;
    int r, g, b;
    int maxVal;
    inFile.open(filepath);
    if (!inFile.is_open()) {
        cout << "File reading error" << filename;
        return;
    }
    getline(inFile, line);
    inFile >> wid >> height;
    inFile >> maxVal;
    for (int i = 0; i < height; i++) {
        for (int j = 0; j < wid; j++) {
            inFile >> r >> g >> b;
            p.plotPixel(currX, currY, r, g, b);
            currX++;
        }
        currY++;
        currX = startX;
    }
}

void drawMaze(SDL_Plotter &p, Maze m) {
    int xTracker = 0, yTracker = 0;
    for (int i = 0; i < m.getHeight(); i++) {
        for (int j = 0; j < m.getWidth(); j++) {
            if (m.getTile(j, i).getTileState() == 1) {
                drawImage(p, "brickWall.ppm",
                          xTracker, yTracker);
            }
            if (m.getTile(j, i).getTileState() == 2) {
                drawImage(p, "spike.ppm",
                          xTracker, yTracker);
            }
            if (m.getTile(j, i).getTileState() == 3) {
                drawImage(p, "peppermintCandy.ppm",
                          xTracker, yTracker);
            }
            if (m.getTile(j, i).getTileState() == 4) {
                drawImage(p, "muddySwamp.ppm",
                          xTracker, yTracker);
            }
            if (m.getTile(j, i).getTileState() == 5) {
                drawImage(p, "portalBlue.ppm",
                          xTracker, yTracker);
            }
            if (m.getTile(j, i).getTileState() == 6) {
                drawImage(p, "portalBlue.ppm",
                          xTracker, yTracker);
            }
            if (m.getTile(j, i).getTileState() == 7) {
                drawImage(p, "portalOrangeBlue.ppm",
                          xTracker, yTracker);
            }
            if (m.getTile(j, i).getTileState() == 8) {
                drawImage(p, "portalOrangeBlue.ppm",
                          xTracker, yTracker);
            }
            if (m.getTile(j, i).getTileState() == 9) {
                drawImage(p, "hiddenSpike.ppm",
                          xTracker, yTracker);
            }
            if (m.getTile(j, i).getTileState() == 10) {
                drawImage(p, "hiddenWall.ppm",
                          xTracker, yTracker);
            }
            if (m.getTile(j, i).getTileState() == 11) {
                drawImage(p, "key.ppm",
                          xTracker, yTracker);
            }
            if (m.getTile(j, i).getTileState() == 12) {
                drawImage(p, "chocolateDoor.ppm",
                          xTracker, yTracker);
            }
            if (m.getTile(j, i).getTileState() == 14) {
                drawImage(p, "endTile.ppm",
                          xTracker, yTracker);
            }
            if (m.getTile(j, i).getTileState() == 15) {
                drawImage(p, "coin.ppm",
                          xTracker, yTracker);
            }
            xTracker += 30;
        }
        yTracker += 30;
        xTracker = 0;
    }
}


void drawPlayer(SDL_Plotter &p, Player &play) {
    int x = play.getX() * 30;
    int y = play.getY() * 30;
    drawImage(p, "princessPlum.ppm", x, y);
}

void drawEnemy(SDL_Plotter &p, Enemy &en) {
    int x = en.getX() * 30;
    int y = en.getY() * 30;
    drawImage(p, "kingcandy.ppm", x, y);
}

void drawHUD(SDL_Plotter &p, int coins, int hp) {
    int hpX = 20;
    int coinsX = 400;

    for (int i = 0; i < hp; i++) {
        drawImage(p, "heart.ppm", hpX, 760);
        hpX += 40;
    }
    for (int i = 0; i < coins; i++) {
        drawImage(p, "coin.ppm", coinsX, 760);
        coinsX += 50;
    }
}
