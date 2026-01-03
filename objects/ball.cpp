#include <raylib.h>
#include <array>

using namespace std;

class Ball{
	private:
		float x,y;
		int speedX, speedY;
		int radius;
		Color color;
	public:
		//Draws the ball
		void Draw(){
			DrawCircle(x, y, radius, color);
		}

		//Move the ball
		void Update(int screen_width, int screen_height){
			x += speedX;
			y += speedY;

			if(y <= radius || y >= screen_height - radius)
				speedY *= -1;
			
			//if(x <= radius || x >= screen_width - radius)
			//	speedX *= -1;
		}

		//Getters and Setters
		//Color
		void setColor(Color color){
			this->color = color;
		}

		//Coords
		array<float, 2> getCoords(){
			return {x,y};
		}

		void setCoords(float x, float y){
			this->x = x;
			this->y = y;
		}

		//Radius
		int getRadius(){
			return radius;
		}

		void setRadius(int radius){
			this->radius = radius;
		}

		//Speed
		array<int, 2> getSpeed(){
			return {speedX, speedY};
		}

		void setSpeed(int speedX, int speedY){
			this->speedX = speedX;
			this->speedY = speedY;
		}
		
};
