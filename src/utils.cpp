#include <raylib.h>
#include "utils.h"
#include <raymath.h>
#include <deque>

// Definición de variables globales
Color green = {173, 204, 96, 255};
Color darkGreen = {43, 51, 24, 255};
int cellSize = 30;
int cellCount = 25;
int screenWidth = cellSize * cellCount;
int screenHeight = cellSize * cellCount;
int offset = 75;
double lastUpdateTime = 0;
bool allowMove = false;

// deque<Vector2>& deq es el deque donde buscamos
// Vector2& element es el elemento que buscamos
bool ElementInDeque(const std::deque<Vector2>& deq, const Vector2& element) {
    for (const auto& item : deq) {
        if (Vector2Equals(item, element)) {
            return true; // Encontrado
        }
    }
    return false; // No encontrado
}

bool eventTriggered(double interval)
{
    double currentTime = GetTime();
    if (currentTime - lastUpdateTime >= interval)
    {
        lastUpdateTime = currentTime;
        return true;
    }
    return false;
}
