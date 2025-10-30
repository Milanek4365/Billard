
#include <iostream>
#include <raylib.h>
#include <raymath.h>

using namespace std;

const int SCREEN_WIDTH = 800;
const int SCREEN_HEIGHT = 600;
const float BALL_RADIUS = 10.0f;
const float BALL_DIAMETER = 2 * BALL_RADIUS;
const float BALL_DECELARTAAION = 2*9.81 * 0.01/0.028575;
const int LEFT_BOUNDARY = 100;
const int RIGHT_BOUNDARY = 700;
const int UPPER_BOUNDARY = 100;
const int BOTTOM_BOUNDARY = 500;
const int NUM_OF_BALLS = 11;
const int POS_X = 300;
const int POS_Y = 300;


class Bila {
public:
    void ustaw(float posX, float posY, float velX, float velY, Color col) {
        position.x = posX;
        position.y = posY;
        velocity.x = velX;
        velocity.y = velY;
        color = col;
    }
    void Step(float dt) {
        if (!(velocity.x == 0 && velocity.y == 0)) {
            float vel = sqrt(velocity.x * velocity.x + velocity.y * velocity.y);
            float k = BALL_DECELARTAAION*dt/vel; //warosc specjalnie wyliczona jako stale opoznienie bili pomnozona przez inne wartosci aby zmniejszyc ilosc obliczen
            float dVelX = k * velocity.x;
            float dVelY = k * velocity.y;
            position.x += velocity.x * dt - dVelX * dt / 2.0; //wzor na droge przy stalym przyspieszeniu
            position.y += velocity.y * dt - dVelY * dt / 2.0;
            if (k < 1) {
                velocity.x -= dVelX;
                velocity.y -= dVelY;
            }
            else {
                velocity = { 0,0 };
            }
            
        }
        if (position.x < LEFT_BOUNDARY || position.x > RIGHT_BOUNDARY) {
            if (position.y < UPPER_BOUNDARY + 1.5 * BALL_RADIUS || position.y > BOTTOM_BOUNDARY - 1.5 * BALL_RADIUS) inGame = false;
            position.x = 2 * ((position.x < LEFT_BOUNDARY) ? LEFT_BOUNDARY : RIGHT_BOUNDARY) - position.x;
            velocity.x *= -0.7;
        }
        if (position.y < UPPER_BOUNDARY || position.y > BOTTOM_BOUNDARY) {
            if (position.x < LEFT_BOUNDARY + 1.5 * BALL_RADIUS || position.x > RIGHT_BOUNDARY - 1.5 * BALL_RADIUS || (position.x > (SCREEN_WIDTH/2.0) -BALL_RADIUS && position.x < (SCREEN_WIDTH /2.0) + BALL_RADIUS)) inGame = false;
            position.y = 2 * ((position.y < UPPER_BOUNDARY) ? UPPER_BOUNDARY : BOTTOM_BOUNDARY) - position.y;
            velocity.y *= -0.7;
        }

    }

    Vector2 position = { 0,0 };
    Vector2 velocity = { 0,0 };
    Color color = BLACK;
    bool inGame = true;

};



int main()
{
    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "billard");
    //Bila bila1(100.0f, 450.0f, 20.0f, 20.0f, RED);
    Bila bile[NUM_OF_BALLS];
    Bila bileMemo[NUM_OF_BALLS];
    bile[0].ustaw(150.0f, 300.0f, 0.0f, 0.0f, LIGHTGRAY);
    bile[1].ustaw(POS_X, 300.0f, 0.0f, 0.0f, BLUE);
    bile[2].ustaw(POS_X + 2.6 * BALL_RADIUS, POS_Y + 1.5*BALL_RADIUS, 0.0f, 0.0f, GREEN);
    bile[3].ustaw(POS_X + 2.6 * BALL_RADIUS, POS_Y - 1.5 * BALL_RADIUS, 0.0f, 0.0f, RED);
    bile[4].ustaw(POS_X + 5.2* BALL_RADIUS, POS_Y, 0.0f, 0.0f, GOLD);
    bile[5].ustaw(POS_X + 5.2 * BALL_RADIUS, POS_Y + 3 * BALL_RADIUS, 0.0f, 0.0f, MAROON);
    bile[6].ustaw(POS_X + 5.2 * BALL_RADIUS, POS_Y - 3 * BALL_RADIUS, 0.0f, 0.0f, BROWN);
    bile[7].ustaw(POS_X + 7.8 * BALL_RADIUS, POS_Y + 4.5 * BALL_RADIUS, 0.0f, 0.0f, VIOLET );
    bile[8].ustaw(POS_X + 7.8 * BALL_RADIUS, POS_Y + 1.5 * BALL_RADIUS, 0.0f, 0.0f, BLACK);
    bile[9].ustaw(POS_X + 7.8 * BALL_RADIUS, POS_Y - 1.5 * BALL_RADIUS, 0.0f, 0.0f, DARKPURPLE);
    bile[10].ustaw(POS_X + 7.8 * BALL_RADIUS, POS_Y - 4.5 * BALL_RADIUS, 0.0f, 0.0f, DARKBLUE);

    
    SetTargetFPS(60);
    Vector2 mousePos = { 0,0 };
    while (!WindowShouldClose()) {
        if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) mousePos = GetMousePosition();
        if (IsMouseButtonReleased(MOUSE_BUTTON_LEFT)) bile[0].velocity = {GetMousePosition().x - mousePos.x, GetMousePosition().y - mousePos.y};
        if (IsKeyPressed(KEY_SPACE)) for (int i = 0; i < NUM_OF_BALLS; i++) bileMemo[i] = bile[i];
        if (IsMouseButtonPressed(MOUSE_BUTTON_RIGHT)) for (int i = 0; i < NUM_OF_BALLS; i++) bile[i] = bileMemo[i];
        if (IsKeyPressed(KEY_F)) bile[0].velocity = { 300.0, 0.0 };
        for (int i = 0; i < NUM_OF_BALLS; i++) {
            if (!bile[i].inGame) continue;
            bile[i].Step(1 / 60.0);
            for (int j = i+1; j < NUM_OF_BALLS; j++) {
                if (!bile[j].inGame) continue;
                if (CheckCollisionPointCircle(bile[j].position, bile[i].position, BALL_DIAMETER)) {
                    float change = -(2 * BALL_RADIUS / Vector2Distance(bile[j].position, bile[i].position) - 1) / 2.0;
                    Vector2 distances = { bile[j].position.x - bile[i].position.x, bile[j].position.y - bile[i].position.y};
                    float changeX = change * distances.x;
                    float changeY = change * distances.y;
                    bile[i].position.x += changeX;
                    bile[j].position.x -= changeX;
                    bile[i].position.y += changeY;
                    bile[j].position.y -= changeY;
                    float vel1 = Vector2DotProduct(bile[i].velocity, distances) / (BALL_DIAMETER);
                    float vel2 = Vector2DotProduct(bile[j].velocity, distances) / (BALL_DIAMETER);
                    float vel1End = (0.05 * vel1 + 1.95 * vel2) / 2;
                    float vel2End = (0.05 * vel2 + 1.95 * vel1) / 2;
                    float dVel1 = (vel1End - vel1) / BALL_DIAMETER;
                    float dVel2 = (vel2End - vel2) / BALL_DIAMETER;
                    bile[i].velocity.x += distances.x * dVel1;
                    bile[i].velocity.y += distances.y * dVel1;
                    bile[j].velocity.x += distances.x * dVel2;
                    bile[j].velocity.y += distances.y * dVel2;

                }
            }
        }


        BeginDrawing();
        ClearBackground(LIME);
        DrawLine(LEFT_BOUNDARY-BALL_RADIUS, UPPER_BOUNDARY - BALL_RADIUS, RIGHT_BOUNDARY + BALL_RADIUS, UPPER_BOUNDARY - BALL_RADIUS, BLACK);
        DrawLine(LEFT_BOUNDARY - BALL_RADIUS, UPPER_BOUNDARY - BALL_RADIUS, LEFT_BOUNDARY - BALL_RADIUS, BOTTOM_BOUNDARY + BALL_RADIUS, BLACK);
        DrawLine(RIGHT_BOUNDARY + BALL_RADIUS, UPPER_BOUNDARY - BALL_RADIUS, RIGHT_BOUNDARY + BALL_RADIUS, BOTTOM_BOUNDARY + BALL_RADIUS, BLACK);
        DrawLine(LEFT_BOUNDARY - BALL_RADIUS, BOTTOM_BOUNDARY + BALL_RADIUS, RIGHT_BOUNDARY + BALL_RADIUS, BOTTOM_BOUNDARY + BALL_RADIUS, BLACK);
        for (int i = 0; i < NUM_OF_BALLS; i++) {
            if(bile[i].inGame)DrawCircle(bile[i].position.x, bile[i].position.y, BALL_RADIUS, ((bile[i].inGame)?bile[i].color:BLACK));
            //DrawLine(bile[i].position.x, bile[i].position.y, bile[i].position.x + bile[i].velocity.x, bile[i].position.y + bile[i].velocity.y, DARKBLUE);
        }
        if (IsMouseButtonDown(MOUSE_BUTTON_LEFT)) DrawLine(bile[0].position.x, bile[0].position.y, GetMousePosition().x- mousePos.x+bile[0].position.x, GetMousePosition().y - mousePos.y + bile[0].position.y, BLACK);
        
        EndDrawing();
    }
}
