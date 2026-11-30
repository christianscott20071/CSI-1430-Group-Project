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