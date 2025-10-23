#include "snake.h"

Snake::Snake()
{
    position = { 5, 5 };
    direction = { 1, 0 };
    size = body.size(); // Inicializar con el tamaño real del body
}

void Snake::Move()
{
    // Agrega una nueva cabeza en la dirección actual sin eliminar la última cola
    body.push_front(Vector2{body.front().x + direction.x, body.front().y + direction.y});
    if (addSegment) {
        addSegment = false;
    } else
    {
        if (body.size() > size) body.pop_back(); // Elimina la última cola
    }
}

void Snake::Grow()
{
    size++; // Increase the size of the snake by 1
}

void Snake::Draw()
{
    for (const auto& segment : body) // para cada segment del body hacer esto
    {
        Rectangle segmentRect = { offset + segment.x * (float)cellSize, offset + segment.y * (float)cellSize, (float)cellSize, (float)cellSize };
        DrawRectangleRounded(segmentRect, 0.5, 6, darkGreen);
    }
}

void Snake::Reset() {
    position = { 5, 5 };
    direction = { 1, 0 };
    body = {Vector2{6,9}, Vector2{5,9}, Vector2{4,9}};
    size = body.size();
    addSegment = false;
}
