#include <raylib.h>
#include <array>
#include <string>
#include "objects/ball.cpp"
#include "objects/paddle.cpp"

using namespace std;

Color Green = Color{38, 185, 154, 255};
Color Dark_Green = Color{20, 160, 133, 255};
Color Light_Green = Color{129, 204, 184, 255};
Color Yellow = Color{243, 213, 91, 255};


int main()
{
	//Creating the window
	const int screen_width = 1280;
	const int screen_height = 800;

	InitWindow(screen_width, screen_height, "Pong");

	//setting the FPS
	SetTargetFPS(60);

	//Game objects
	Ball ball;
	Paddle player;
	AiPaddle ai;
	array<int, 2> score = {0, 0};
	
	//setting the initial ball stats
	ball.setRadius(20);
	ball.setCoords(screen_width / 2, screen_height/2);
	ball.setSpeed(5, 5);
	ball.setColor(Yellow);

	//setting the initial player paddle stats
	player.setCoords(screen_width - 35, screen_height / 2 - 60);
	player.setSize(25,120);
	player.setSpeed(7);

	//setting the initial player paddle stats
	ai.setCoords(10, screen_height / 2 - 60);
	ai.setSize(25,120);
	ai.setSpeed(7);



	//GameLoop
	while(WindowShouldClose() == false){
		BeginDrawing();
		DrawRectangle(screen_width / 2, 0, screen_width/2, screen_height, Green);
                DrawCircle(screen_width/2, screen_height/2, 150, Light_Green);
		//Drawing the middle line
        DrawLine(screen_width/2, 0, screen_width/2, screen_height, WHITE);

		//Displaying the score
		DrawText(TextFormat("%i",score[0]), screen_width / 2 - 40, 10, 30, WHITE);
		DrawText(TextFormat("%i",score[1]), screen_width / 2 + 25, 10, 30, WHITE);


		//Drawing the Ball
		ball.Draw();


		//Moving the ball
		ball.Update(screen_width, screen_height);

		//Drawing the paddles
		player.Draw();
		ai.Draw();

		//Paddle Control
		player.Update();
		ai.UpdateAi(ball.getCoords()[0], ball.getCoords()[1]);

		//Paddle and Ball collision 
		if(CheckCollisionCircleRec(Vector2{ball.getCoords()[0], ball.getCoords()[1]},ball.getRadius(), Rectangle{player.getCoords()[0],player.getCoords()[1], player.getSize()[0],player.getSize()[1]})){
			ball.setSpeed(ball.getSpeed()[0] * -1, ball.getSpeed()[1] );
		}else if(ball.getCoords()[0] > screen_width){
			ball.setCoords(screen_width / 2, screen_height / 2);
			score[0] += 1;
		}
		if(CheckCollisionCircleRec(Vector2{ball.getCoords()[0], ball.getCoords()[1]},ball.getRadius(), Rectangle{ai.getCoords()[0],ai.getCoords()[1], ai.getSize()[0],ai.getSize()[1]})){
			ball.setSpeed(ball.getSpeed()[0] * -1, ball.getSpeed()[1]);
		}else if(ball.getCoords()[0] < 0){
			ball.setCoords(screen_width / 2, screen_height / 2);
			score[1] += 1;
		}
		//Clearing the screen every frame
		ClearBackground(Dark_Green);
		
		EndDrawing();
	}


	//Destroying the window
	CloseWindow();
	return 0;
}
