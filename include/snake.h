#pragma once

#include <raylib.h>
#include <deque>
#include "utils.h"

class Snake
{
public:
    Vector2 position;
    Vector2 direction;
    std::deque<Vector2> body = {Vector2{6,9}, Vector2{5,9}, Vector2{4,9}};
    bool addSegment = false;
    int size;

    Snake();
    void Move();
    void Grow();
    void Draw();
    void Reset();
};
