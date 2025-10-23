#pragma once

#include <raylib.h>
#include <snake.h>
#include "food.h"
#include "utils.h"
#include "game_state.h"
#include <effects/screen_shake.h>

class Game
{
public:
    Snake snake = Snake();
    Food food = Food(snake.body);
    GameState currentState = GameState::MENU;
    bool running = true;
    bool gameOver = false;
    int score = 0;
    Sound eatSound;
    Sound wallSound;
    ScreenShake screenShake;

    Game();
    ~Game();
    
    // Métodos de actualización por estado
    void Update();
    void UpdateMenu();
    void UpdatePlaying();
    void UpdatePaused();
    void UpdateGameOver();
    
    // Métodos de dibujo por estado
    void Draw();
    void DrawMenu();
    void DrawPlaying();
    void DrawPaused();
    void DrawGameOver();
    
    // Métodos de juego
    void CheckCollisionWithFood();
    void CheckCollisionWithWalls();
    void CheckCollisionWithSnake();
    void GameOver();
    void Reset();
    void ChangeState(GameState newState);
    
    Vector2 GetCameraOffset() const;
};
