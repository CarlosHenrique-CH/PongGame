#include "raylib.h"
#include "config.h"
#include "game.h"

int main() {
	InitWindow(winConfig::width, winConfig::height, "Pong Game - [raylib]");
	SetTargetFPS(winConfig::fps);

	pongBall p;
	pongPaddle p_;
	pongPaddleBot pb_;
	Game game;

	while (!WindowShouldClose()) {
		BeginDrawing();
		ClearBackground(BLACK);

		DrawLine(winConfig::width/2, 0, winConfig::width/2, winConfig::height, WHITE);
		DrawCircleLines(winConfig::width / 2, winConfig::height / 2, 80, WHITE);
		DrawCircle((int)p.ballPos.x, (int)p.ballPos.y, p.getRadius() + 3, GRAY);
		DrawCircle((int)p.ballPos.x, (int)p.ballPos.y, p.getRadius(), RAYWHITE);

		DrawRectangleRec(p_.paddle, WHITE);
		DrawRectangleRec(pb_.paddleBot, WHITE);
		DrawText(TextFormat("Player Score : %d", Game::playerScore), 4, 0, 30, MAROON);
		DrawText(TextFormat("Bot Score : %d", Game::botScore), winConfig::width - 208, 0, 30, DARKBLUE);
		
		game.update(p, p_, pb_);

		EndDrawing();
	}
	CloseWindow();
	return 0;
}