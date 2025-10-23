#include <raylib.h>
#include "game.h"
#include "utils.h"

void GameInit()
{
    SetConfigFlags(FLAG_VSYNC_HINT | FLAG_WINDOW_RESIZABLE);
    InitWindow(2 * offset + cellSize * cellCount, 2 * offset + cellSize * cellCount, "Retro Snake");
    SetTargetFPS(60);
}

void GameCleanup()
{
    CloseWindow();
}


int main()
{
    GameInit();

    Game game = Game();
    
    // Configurar cámara para el screen shake
    Camera2D camera = { 0 };
    camera.target = Vector2{ 0.0f, 0.0f };
    camera.offset = Vector2{ 0.0f, 0.0f };
    camera.rotation = 0.0f;
    camera.zoom = 1.0f;

    while (!WindowShouldClose())
    {
        BeginDrawing();

        // ============= MANEJO DE ENTRADA SEGÚN ESTADO =============
        
        switch (game.currentState) {
            case GameState::MENU:
                // En el menú: ESPACIO para comenzar
                if (IsKeyPressed(KEY_SPACE)) {
                    game.ChangeState(GameState::PLAYING);
                }
                break;
                
            case GameState::PLAYING:
                // Durante el juego
                if (IsKeyPressed(KEY_P)) {
                    game.ChangeState(GameState::PAUSED);
                }
                
                // Controles de movimiento
                if (IsKeyPressed(KEY_UP) && game.snake.direction.y == 0) {
                    game.snake.direction = Vector2{ 0, -1 };
                    game.running = true;
                }
                if (IsKeyPressed(KEY_DOWN) && game.snake.direction.y == 0) {
                    game.snake.direction = Vector2{ 0, 1 };
                    game.running = true;
                }
                if (IsKeyPressed(KEY_LEFT) && game.snake.direction.x == 0) {
                    game.snake.direction = Vector2{ -1, 0 };
                    game.running = true;
                }
                if (IsKeyPressed(KEY_RIGHT) && game.snake.direction.x == 0) {
                    game.snake.direction = Vector2{ 1, 0 };
                    game.running = true;
                }
                
                // Actualizar juego en intervalos
                if(eventTriggered(0.1)) allowMove = true;
                if(allowMove) {
                    game.Update();
                    allowMove = false;
                }
                break;
                
            case GameState::PAUSED:
                // En pausa: P para continuar
                if (IsKeyPressed(KEY_P)) {
                    game.ChangeState(GameState::PLAYING);
                }
                break;
                
            case GameState::GAME_OVER:
                // Game Over: C para volver al menú
                if (IsKeyPressed(KEY_C)) {
                    game.Reset();
                    game.ChangeState(GameState::MENU);
                }
                break;
        }
        
        // Actualizar efectos (screen shake, etc.)
        if (game.currentState != GameState::PLAYING) {
            game.screenShake.Update(GetFrameTime());
        }

        // ============= DIBUJO =============
        
        // Aplicar offset del screen shake a la cámara
        Vector2 shakeOffset = game.GetCameraOffset();
        camera.target = Vector2{ -shakeOffset.x, -shakeOffset.y };

        ClearBackground(green);
        
        // Comenzar modo cámara para aplicar el shake
        BeginMode2D(camera);
        
        // Dibujar borde y HUD
        DrawRectangleLinesEx(Rectangle{(float)offset - 5, (float)offset - 5, (float)cellSize * cellCount + 10, (float)cellSize * cellCount + 10}, 5, darkGreen);
        DrawText("Retro Snake", offset - 5, 20, 40, darkGreen);
        
        // Mostrar score solo si no estamos en el menú
        if (game.currentState != GameState::MENU) {
            DrawText(TextFormat("%i", game.score), offset - 5, offset + cellSize * cellCount + 10, 40, darkGreen);
        }
        
        // Dibujar según el estado actual
        game.Draw();
        
        EndMode2D();

        EndDrawing();
    }
    GameCleanup();

    return 0;
}