#include "food.h"

Food::Food(std::deque<Vector2> snakeBody) {
    Image image = LoadImage("resources/graphics/food.png");
    texture = LoadTextureFromImage(image);
    UnloadImage(image);
    position = GenerateRandomPos(snakeBody);
}

// alt 126 ~
Food::~Food() {
    UnloadTexture(texture);
}

void Food::Draw()
{
    // DrawRectangle(position.x * cellSize, position.y * cellSize, cellSize, cellSize, WHITE);
    DrawTexture(texture, offset + position.x * cellSize, offset + position.y * cellSize, WHITE);
}

Vector2 Food::GenerateRandomCell()
{
    float x = GetRandomValue(0, cellCount - 1);
    float y = GetRandomValue(0, cellCount - 1);
    return Vector2{ x, y };
}

Vector2 Food::GenerateRandomPos(std::deque<Vector2> snakeBody)
{
    Vector2 newPos = GenerateRandomCell();

    // Asegurarse de que la comida no aparezca en el cuerpo de la serpiente
    while (ElementInDeque(snakeBody, newPos))
    {
        newPos = GenerateRandomCell();
    }
    return newPos;
}
