#include "game.h"
#include <raylib.h>
#include <raymath.h>
#include "../resources/sounds/wall.h"
#include "../resources/sounds/eatingfood.h"

Game::Game()
{
    InitAudioDevice();
    // Cargar sonido de comiendo comida desde el array de bytes embebido
    Wave eatWave = { 0 };
    eatWave.frameCount = EATINGFOOD_FRAME_COUNT;
    eatWave.sampleRate = EATINGFOOD_SAMPLE_RATE;
    eatWave.sampleSize = EATINGFOOD_SAMPLE_SIZE;
    eatWave.channels = EATINGFOOD_CHANNELS;
    eatWave.data = EATINGFOOD_DATA;

    eatSound = LoadSoundFromWave(eatWave);
    // Cargar sonido de colisión con la pared desde el array de bytes embebido
    Wave wallWave = { 0 };
    wallWave.frameCount = WALL_FRAME_COUNT;
    wallWave.sampleRate = WALL_SAMPLE_RATE;
    wallWave.sampleSize = WALL_SAMPLE_SIZE;
    wallWave.channels = WALL_CHANNELS;
    // The exported array contains the raw PCM data (unsigned bytes)
    wallWave.data = WALL_DATA;

    wallSound = LoadSoundFromWave(wallWave);
}

Game::~Game()
{
    UnloadSound(eatSound);
    UnloadSound(wallSound);
    CloseAudioDevice();
}

// ============= MÉTODOS DE ACTUALIZACIÓN POR ESTADO =============

// ============= MÉTODOS DE JUEGO =============

void Game::ChangeState(GameState newState) {
    currentState = newState;
}

void Game::Update() {
    // Actualizar el screen shake en todos los estados
    screenShake.Update(GetFrameTime());
    
    switch (currentState) {
        case GameState::MENU:
            UpdateMenu();
            break;
        case GameState::PLAYING:
            UpdatePlaying();
            break;
        case GameState::PAUSED:
            UpdatePaused();
            break;
        case GameState::GAME_OVER:
            UpdateGameOver();
            break;
    }
}

void Game::UpdateMenu() {
    // Lógica del menú se manejará en main.cpp
}

void Game::UpdatePlaying() {
    if (running) {
        snake.Move();
        CheckCollisionWithFood();
        CheckCollisionWithWalls();
        CheckCollisionWithSnake();
    }
}

void Game::UpdatePaused() {
    // No hacer nada mientras está pausado
}

void Game::UpdateGameOver() {
    // Lógica de game over se manejará en main.cpp
}

// ============= MÉTODOS DE DIBUJO POR ESTADO =============

void Game::Draw() {
    switch (currentState) {
        case GameState::MENU:
            DrawMenu();
            break;
        case GameState::PLAYING:
            DrawPlaying();
            break;
        case GameState::PAUSED:
            DrawPaused();
            break;
        case GameState::GAME_OVER:
            DrawGameOver();
            break;
    }
}

void Game::DrawMenu() {
    int centerX = offset + (cellSize * cellCount) / 2;
    int centerY = offset + (cellSize * cellCount) / 2;
    
    // Título
    const char* titleText = "RETRO SNAKE";
    int titleWidth = MeasureText(titleText, 70);
    DrawText(titleText, centerX - titleWidth / 2, centerY - 100, 70, darkGreen);
    
    // Instrucciones
    const char* startText = "Press ESPACIO to play";
    int startWidth = MeasureText(startText, 30);
    DrawText(startText, centerX - startWidth / 2, centerY, 30, darkGreen);
    
    // Controles
    const char* controlsText = "Use the arrow keys to move";
    int controlsWidth = MeasureText(controlsText, 25);
    DrawText(controlsText, centerX - controlsWidth / 2, centerY + 50, 25, DARKGRAY);

    const char* pauseText = "P to pause";
    int pauseWidth = MeasureText(pauseText, 25);
    DrawText(pauseText, centerX - pauseWidth / 2, centerY + 80, 25, DARKGRAY);
}

void Game::DrawPlaying() {
    food.Draw();
    snake.Draw();
}

void Game::DrawPaused() {
    // Dibujar el juego en el fondo
    food.Draw();
    snake.Draw();
    
    // Overlay de pausa
    DrawRectangle(0, 0, 2 * offset + cellSize * cellCount, 2 * offset + cellSize * cellCount, Fade(BLACK, 0.5f));
    
    int centerX = offset + (cellSize * cellCount) / 2;
    int centerY = offset + (cellSize * cellCount) / 2;
    
    const char* pausedText = "PAUSED";
    int pausedWidth = MeasureText(pausedText, 60);
    DrawText(pausedText, centerX - pausedWidth / 2, centerY - 40, 60, YELLOW);

    const char* resumeText = "Press P to resume";
    int resumeWidth = MeasureText(resumeText, 30);
    DrawText(resumeText, centerX - resumeWidth / 2, centerY + 30, 30, WHITE);
}

void Game::DrawGameOver() {
    // Dibujar el juego en el fondo
    food.Draw();
    snake.Draw();
    
    // Dibujar semi-transparente sobre el juego
    DrawRectangle(0, 0, 2 * offset + cellSize * cellCount, 2 * offset + cellSize * cellCount, Fade(BLACK, 0.7f));
    
    // Calcular centro de la pantalla
    int centerX = offset + (cellSize * cellCount) / 2;
    int centerY = offset + (cellSize * cellCount) / 2;
    
    // Texto GAME OVER
    const char* gameOverText = "GAME OVER";
    int gameOverWidth = MeasureText(gameOverText, 60);
    DrawText(gameOverText, centerX - gameOverWidth / 2, centerY - 80, 60, RED);
    
    // Mostrar puntuación
    const char* scoreText = TextFormat("Tu puntuacion: %i", score);
    int scoreWidth = MeasureText(scoreText, 40);
    DrawText(scoreText, centerX - scoreWidth / 2, centerY - 10, 40, WHITE);
    
    // Mensaje de continuar
    const char* continueText = "Presiona C para continuar";
    int continueWidth = MeasureText(continueText, 30);
    DrawText(continueText, centerX - continueWidth / 2, centerY + 50, 30, GREEN);
}

// ============= MÉTODOS DE JUEGO =============

void Game::CheckCollisionWithFood()
{
    // Verificar si la serpiente ha comido la comida
    if (Vector2Equals(snake.body.front(), food.position)) {
        snake.Grow();
        food.position = food.GenerateRandomPos(snake.body);
        snake.addSegment = true; // Indicar que se debe agregar un segmento en el próximo movimiento
        score ++;
        
        float randomPitch = GetRandomValue(80, 120) / 100.0f;
        SetSoundPitch(eatSound, randomPitch);
        PlaySound(eatSound);
    }
}

void Game::CheckCollisionWithWalls()
{
    // Verificar colisión con las paredes
    if (snake.body.front().x < 0 || snake.body.front().x >= cellCount ||
        snake.body.front().y < 0 || snake.body.front().y >= cellCount) {
        GameOver();
    }
}

void Game::CheckCollisionWithSnake()
{
    // Verificar colisión con sí misma
    std::deque<Vector2> headlessBody = snake.body;
    headlessBody.pop_front();
    if (ElementInDeque(headlessBody, snake.body.front())) {
        GameOver();
    }
}

void Game::GameOver() {
    running = false;
    ChangeState(GameState::GAME_OVER);
    
    // Activar screen shake al morir
    screenShake.Start(15.0f, 0.10f); // intensidad 15, duración 0.10 segundos
    
    PlaySound(wallSound);
}

void Game::Reset() {
    snake.Reset();
    food.position = food.GenerateRandomPos(snake.body);
    running = true;
    gameOver = false;
    score = 0;
    ChangeState(GameState::PLAYING);
}

Vector2 Game::GetCameraOffset() const {
    return screenShake.GetOffset();
}
