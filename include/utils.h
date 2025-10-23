#pragma once

#include <raylib.h>
#include <deque>
#include <raymath.h>

// Constantes globales
extern Color green;
extern Color darkGreen;
extern int cellSize;
extern int cellCount;
extern int screenWidth;
extern int screenHeight;
extern int offset;
extern double lastUpdateTime;
extern bool allowMove;

// Función para verificar si un elemento está en el deque
bool ElementInDeque(const std::deque<Vector2>& deq, const Vector2& element);

// Función para verificar si ha pasado un intervalo de tiempo
bool eventTriggered(double interval);
