#pragma once
#include "raylib.h"
#include "config.h"

class pongBall;

// -- PongPaddle class
class pongPaddle {
protected:
	const float width{ 15 }, height{ 185 };
	Vector2 paddlePos{ 0, (float)winConfig::height / 2 - height / 2 };
	const int speed{410};
public:
	Rectangle paddle = {25, paddlePos.y, width, height};
	Vector2 velp_{ 0, 0 };

	Vector2& velocity();
	void move();
};

// -- PaddleBot
class pongPaddleBot : public pongPaddle {
public:
	Rectangle paddleBot = { winConfig::width - width - 25 , paddlePos.y, width, height };
	void moveBot(const pongBall& x);
};


// -- PongBall class
class pongBall {
private:
	const float radius{ 15 };
	float speedX{ 500 };
	float speedY{ 500 };

public:
	Vector2 ballPos { (float)winConfig::width / 2, (float)winConfig::height / 2 };
	Vector2 velp{ 0, 0 };
	double randomDirX = GetRandomValue(-1, 1), randomDirY = GetRandomValue(-1, 1);
	bool lastHit{};

	float getRadius() const;
	Vector2& velocity();
	void move(const pongPaddle&, const pongPaddleBot&);
};
// -- Game class

class Game {
public:
	static int playerScore, botScore;

	void update(pongBall& x, pongPaddle& y, pongPaddleBot& z);
};