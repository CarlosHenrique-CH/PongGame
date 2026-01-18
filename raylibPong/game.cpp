#include "game.h"

int Game::playerScore = 0;
int Game::botScore = 0;

// -- Misc
float clamp(float value, float minValue, float maxValue) {
	if (value < minValue) {return minValue;}
	if (value > maxValue) {return maxValue;}
	return value;	
}
float sign(double x) {
	if (x < 0) { return -1; }
	if (x > 0) { return 1; }
	return 1;
}

// -- Pong Ball
bool ballPaddleCollision(const pongBall& x, const pongPaddle& y) {
	return CheckCollisionCircleRec(x.ballPos, x.getRadius(), y.paddle);
}
bool ballPaddleCollision(const pongBall& x, const pongPaddleBot& y) {
	return CheckCollisionCircleRec(x.ballPos, x.getRadius(), y.paddleBot);
}

Vector2& pongBall :: velocity() {
	return velp;
}

float pongBall::getRadius() const{
	return radius;
}

void pongBall::move(const pongPaddle& y, const pongPaddleBot& z) {
	velocity().x = speedX * sign(randomDirX) * GetFrameTime();
	velocity().y = speedY * sign(randomDirY) *  GetFrameTime();
	ballPos.x += velocity().x;
	ballPos.y += velocity().y;
	if (ballPos.x > winConfig::width - getRadius() || ballPos.x < 0 + getRadius()) {
		ballPos.x = (float)winConfig::width / 2;
		ballPos.y = (float)winConfig::height / 2;
		speedX *= -1; speedY *= -1;
		
		if (lastHit == true) {
			Game::playerScore++;
			lastHit = false;
		}
		else {
			Game::botScore++;
			lastHit = true;
		}
	}
	if (ballPos.y > winConfig::height - getRadius() || ballPos.y < 0 + getRadius()) {
		speedY *= -1;
	}
	if (ballPaddleCollision(*this, y)) {
		speedX *= -1;
		ballPos.x += y.paddle.width;
		lastHit = true;
	}
	if(ballPaddleCollision(*this, z)){
		speedX *= -1;
		ballPos.x -= z.paddleBot.width;
		lastHit = false;
	}
}

// -- Pong Paddle
Vector2& pongPaddle::velocity() {
	return velp_;
}

void pongPaddle::move(){
	int dir = (int)(IsKeyDown(KEY_S)) - (int)(IsKeyDown(KEY_W));
	velocity().y = dir * speed * GetFrameTime();
	paddlePos.y += velocity().y;
	paddlePos.y = clamp(paddlePos.y, 0, winConfig::height - paddle.height);
	paddle.y = paddlePos.y;
}

// -- Pong Paddle Bot
void pongPaddleBot::moveBot(const pongBall& x){
	float dir{};
	if (x.ballPos.y + paddleBot.height / 2.0f > this->paddlePos.y && x.ballPos.x > (float)winConfig::width / 1.5) { dir = 1; }
	if (x.ballPos.y - paddleBot.height / 2.0f < this->paddlePos.y && x.ballPos.x > (float)winConfig::width / 1.5) { dir = -1; }
	velocity().y = dir * speed * GetFrameTime();
	paddlePos.y += velocity().y;
	paddlePos.y = clamp(paddlePos.y, 0, winConfig::height - paddle.height);
	paddleBot.y = paddlePos.y;
}


// -- Game
void Game::update(pongBall& x, pongPaddle& y, pongPaddleBot& z) {
	x.move(y, z);
	y.move();
	z.moveBot(x);
}
