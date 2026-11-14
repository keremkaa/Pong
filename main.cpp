#include<iostream>
#include<raylib.h>
//REMEMBER! Needs to be added to tasks.json, needed for tmrw
using namespace std;

int playerScore = 0;
int cpuScore = 0;

class Ball
{
    public:
        float x, y;
        float velocityX, velocityY;
        float radius;
        //different from guide, floats instead of ints!
    void Draw()
    {
         DrawCircle(x, y, radius, WHITE);
    }

    void Act()
    {
        x += velocityX;
        y += velocityY;

        //Handles ball reflection 
        if(y + radius >= GetScreenHeight() || y - radius <= 0)
        {
            velocityY *= -1;
        }
        if(x + radius >= GetScreenWidth())
        {
            cpuScore++;
        }

        if(x - radius <= 0)
        {
            playerScore++;
        }
    }
};

class Paddle
{
    
    protected:

    void limitMovement()
    {
        if(y <= 0)
        {
            y = 0;
        }
        if(y + height >= GetScreenHeight())
        {
            y = GetScreenHeight() - height;
        }
    }

    public:
    float x,y;
    float width,height;
    float velocity;

    void Draw()
    {
        DrawRectangle(x, y, width, height, WHITE);
    }
    void Act()
    {
        if(IsKeyDown(KEY_UP))
        {
            y = y - velocity;
        }
        if(IsKeyDown(KEY_DOWN))
        {
            y  = y + velocity;
        }
        
        limitMovement();
    }

};

class cpuPaddle: public Paddle
{
    public:

    void Act(int ballY)
    {
        if(y + height/2 > ballY)
        {
            y = y - velocity;
        }
        if(y + height/2 <= ballY)
        {
            y = y + velocity;
        }
        limitMovement();
    }
};

cpuPaddle cpu;
Ball ball;
Paddle player;

int main()
{
    cout<<"Starting game"<<endl;
    const int screenWidth = 1200;
    const int screenHeight = 800;
    InitWindow(screenWidth, screenHeight, "Pong Game v1");
    SetTargetFPS(60);

    cpu.height = 120;
    cpu.width = 25;
    cpu.x = 10;
    cpu.y = screenHeight/2 - cpu.height/2;
    cpu.velocity = 6;

    ball.radius = 20;
    ball.x = screenWidth/2;   
    ball.y = screenHeight/2;
    ball.velocityX = 7;
    ball.velocityY = 7;

    player.width = 25;
    player.height = 120;
    player.x = screenWidth - player.width - 10;
    player.y = screenHeight/2 - player.height/2;
    player.velocity = 6;

    while(WindowShouldClose() == false)
    {
        BeginDrawing();
        
        //Acting happens here 
        ball.Act();
        player.Act();
        cpu.Act(ball.y);

        //Checking for collisions
        if(CheckCollisionCircleRec(Vector2{ball.x, ball.y}, ball.radius, Rectangle{player.x, player.y, player.width, player.height}))
        {
            ball.velocityX *= -1;   
        }

        if(CheckCollisionCircleRec(Vector2{ball.x, ball.y}, ball.radius, Rectangle{cpu.x, cpu.y, cpu.width, cpu.height}))
        {
            ball.velocityX *= -1;
        }

        //Creates elements
        ClearBackground(BLACK);
        ball.Draw();
        cpu.Draw();
        player.Draw();
        DrawLine(screenWidth/2, 0, screenWidth/2, screenHeight, WHITE);
        DrawText(TextFormat("%i",cpuScore), screenWidth/4 -20, 20, 80, WHITE);
        DrawText(TextFormat("%i",cpuScore), 3 * screenWidth/4 -20, 20, 80, WHITE);


        EndDrawing();
    }
}