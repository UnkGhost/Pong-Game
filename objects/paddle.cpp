#include <raylib.h>
#include <array>

using namespace std;

class Paddle{
	private:
		float x,y;
		float width, height;
		int speed;
	
	public:
		//Drawing the paddle
		void Draw(){
			DrawRectangleRounded(Rectangle{x, y, width, height}, 0.8, 0, WHITE);
		}

	        //Moving the paddle

        	void Update(){
            		if(IsKeyDown(KEY_W) && y >= 0)
                		y -= speed;
            		else if (IsKeyDown(KEY_S) && y <= GetScreenHeight() - height)
                		y += speed;
        	}

		//Getters and Setters
		//Coords	
		array<float, 2> getCoords(){
			return {x, y};
		}

		void setCoords(float x, float y){
			this->x = x;
			this->y = y;
		}

		//Width and height
		array<float, 2> getSize(){
			return {width, height};
		}

		void setSize(float width, float height){
			this->width = width;
			this->height = height;
		}

		//Speed
		int getSpeed(){
			return speed;
		}

		void setSpeed(int speed){
			this->speed = speed;
		}
};

class AiPaddle : public Paddle{
    public:
        void UpdateAi(float ballX, float ballY){
            if(ballX <= GetScreenWidth() / 2){
                if(this->getCoords()[1] + this->getSize()[1] / 2 < ballY)
                    this->setCoords(this->getCoords()[0], this->getCoords()[1] + this->getSpeed());
                else 
                    this->setCoords(this->getCoords()[0], this->getCoords()[1] - this->getSpeed());
            }
        };
};
