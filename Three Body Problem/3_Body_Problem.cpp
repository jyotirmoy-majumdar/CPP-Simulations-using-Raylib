#include "raylib.h"
#include "raymath.h"
#include <cmath>

struct Body
{
    Vector2 position;
    Vector2 velocity;
    float mass;
    float radius;
    Color color;
    float flashTimer;
    bool isFlashing;
};

struct Trail
{
    int maximum_trail_points = 300;
    Vector2 Trail_Array[300];
    int count = 0;
};

void PlanetInitialization(Body b[3])
{
    // Initializing each bodies
    // For Jupiter
    b[0].position = {400.0, 200.0};
    b[0].velocity = {};
    b[0].mass = 2186;
    b[0].radius = 22;
    b[0].color = BROWN;
    b[0].flashTimer = 0.0;
    b[0].isFlashing = false;
    // For Saturn
    b[1].position = {275.0, 416.50635};
    b[1].velocity = {0, 0};
    b[1].mass = 655;
    b[1].radius = 18;
    b[1].color = YELLOW;
    b[1].flashTimer = 0.0;
    b[1].isFlashing = false;
    // For Uranus
    b[2].position = {525.0, 416.50635};
    b[2].velocity = {0, 0};
    b[2].mass = 100;
    b[2].radius = 12;
    b[2].color = BLUE;
    b[2].flashTimer = 0.0;
    b[2].isFlashing = false;
}

void Planet_InitialVel_Initialization(Body b[3], float G, float softening, Vector2 COM)
{
    double omega; // angular velocity
    Vector2 r[3]; // relative position of each planet from the COM
    COM.x = (b[0].mass * b[0].position.x + b[1].mass * b[1].position.x + b[2].mass * b[2].position.x) / (b[0].mass + b[1].mass + b[2].mass);
    COM.y = (b[0].mass * b[0].position.y + b[1].mass * b[1].position.y + b[2].mass * b[2].position.y) / (b[0].mass + b[1].mass + b[2].mass);
    for (int i = 0; i < 3; i++)
    {
        r[i] = Vector2Subtract(b[i].position, COM);
    }
    // float mass_and_g = sqrtf(G * (b[0].mass + b[1].mass + b[2].mass));
    double radius_and_softening = (double)pow((250.0 * 250.0) + (softening * softening), 1.5);
    omega = (double)sqrt((G * (b[0].mass + b[1].mass + b[2].mass)) / (radius_and_softening));
    // Calculing velocity after finding out omega
    for (int i = 0; i < 3; i++)
    {
        b[i].velocity.x = omega * (r[i].y * -1);
        b[i].velocity.y = omega * (r[i].x);
    }
}

void PrintingTexts(Body b[3], Font f)
{
    // Drawing The HUD Positions and the velocity for each planet
    DrawTextEx(f, TextFormat("Jupiter's Position : %.1f, %.1f", b[0].position.x, b[0].position.y), {0.0, 0.0}, 20, 0, WHITE);
    DrawTextEx(f, TextFormat("Saturn's Position : %.1f, %.1f", b[1].position.x, b[1].position.y), {0.0, 20.0}, 20, 0, WHITE);
    DrawTextEx(f, TextFormat("Uranus's Position : %.1f, %.1f", b[2].position.x, b[2].position.y), {0.0, 40.0}, 20, 0, WHITE);

    DrawTextEx(f, TextFormat("Jupiter's Velocity : %.1f, %.1f", b[0].velocity.x, b[0].velocity.y), {0.0, 70.0}, 20, 0, WHITE);
    DrawTextEx(f, TextFormat("Saturn's Velocity : %.1f, %.1f", b[1].velocity.x, b[1].velocity.y), {0.0, 90.0}, 20, 0, WHITE);
    DrawTextEx(f, TextFormat("Uranus's Velocity : %.1f, %.1f", b[2].velocity.x, b[2].velocity.y), {0.0, 110.0}, 20, 0, WHITE);

    // Drawing the fps and the simulation time
    float time = GetTime();
    float fps = GetFPS();
    DrawTextEx(f, TextFormat("Simulation Running Time : %.2f", time), {0.0, 140.0}, 20, 0, WHITE);
    DrawTextEx(f, TextFormat("FPS : %.2f", fps), {0.0, 160.0}, 20, 0, WHITE);

    bool anyCollision = false;

    if (b[0].isFlashing && b[1].isFlashing)
    {
        DrawTextEx(f, "Jupiter and Saturn Collided", {0.0, 190.0}, 20, 0, WHITE);
        anyCollision = true;
    }

    if (b[0].isFlashing && b[2].isFlashing)
    {
        DrawTextEx(f, "Jupiter and Uranus Collided", {0.0, 210.0}, 20, 0, WHITE);
        anyCollision = true;
    }

    if (b[2].isFlashing && b[1].isFlashing)
    {
        DrawTextEx(f, "Uranus and Saturn Collided", {0.0, 230.0}, 20, 0, WHITE);
        anyCollision = true;
    }

    if (!anyCollision)
    {
        DrawTextEx(f, "No such Collision", {0.0, 190.0}, 20, 0, WHITE);
    }
}

Vector2 COM_Calculation(Body b[3])
{
    Vector2 CentreofMass;
    CentreofMass.x = (b[0].mass * b[0].position.x + b[1].mass * b[1].position.x + b[2].mass * b[2].position.x) / (b[0].mass + b[1].mass + b[2].mass);
    CentreofMass.y = (b[0].mass * b[0].position.y + b[1].mass * b[1].position.y + b[2].mass * b[2].position.y) / (b[0].mass + b[1].mass + b[2].mass);
    return CentreofMass;
}

Vector2 Triangle_Centre_Calculation(Body b[3])
{
    Vector2 Triangle_Centre;
    Triangle_Centre.x = (b[0].position.x + b[1].position.x + b[2].position.x) / 3.0;
    Triangle_Centre.y = (b[0].position.y + b[1].position.y + b[2].position.y) / 3.0;
    return Triangle_Centre;
}

void Drawing_The_Lines(Body b[3], Vector2 COM, Vector2 Tri_COM)
{
    // Drawing the lines from each planet to planet
    DrawLineV(b[0].position, b[1].position, DARKGRAY);
    DrawLineV(b[1].position, b[2].position, DARKGRAY);
    DrawLineV(b[2].position, b[0].position, DARKGRAY);

    // Drawing the lines from each planet to the Triangle's COM
    DrawLineV(Tri_COM, b[0].position, DARKGRAY);
    DrawLineV(Tri_COM, b[1].position, DARKGRAY);
    DrawLineV(Tri_COM, b[2].position, DARKGRAY);

    // Drawing the COM
    DrawCircleV(COM, 5.0, GRAY);
    // Drawing the Triangle COM
    DrawCircleV(Tri_COM, 5.0, DARKGRAY);
}

void Drawing_Planets_With_Glow(Body b[3])
{
    for (int i = 0; i < 3; i++)
    {
        for (int j = 0; j < 3; j++)
        {
            if (b[i].isFlashing == true)
            {
                DrawCircleV(b[i].position, (b[i].radius + 3 * (3 - j)), Fade(WHITE, 0.10 * (j + 1)));
            }
            else
            {
                DrawCircleV(b[i].position, (b[i].radius + 3 * (3 - j)), Fade(b[i].color, 0.10 * (j + 1)));
            }
        }
        if (b[i].isFlashing == true)
        {
            DrawCircleV(b[i].position, b[i].radius, WHITE);
        }
        else
        {
            DrawCircleV(b[i].position, b[i].radius, b[i].color);
        }
    }
}

void Drawing_The_Trails(Body b[3], Trail t[3])
{
    float thickness = 2.0;
    float alpha;
    float fj;
    for (int i = 0; i < 3; i++)
    {
        for (int j = 0; j + 1 < t[i].count; j++)
        {
            fj = (float)j;
            alpha = 1.0 - (float)(fj / (t[i].count - 1));
            DrawLineEx(t[i].Trail_Array[j], t[i].Trail_Array[j + 1], thickness, Fade(b[i].color, alpha));
        }
    }
}

void Update_Trails(Body b[3], Trail t[3])
{
    for (int i = 0; i < 3; i++)
    {
        float distance = Vector2Distance(
            b[i].position,
            t[i].Trail_Array[0]);

        if (distance >= 2.0f)
        {
            int lastIndex = (t[i].count < t[i].maximum_trail_points)
                                ? t[i].count
                                : t[i].maximum_trail_points - 1;

            for (int j = lastIndex; j > 0; j--)
            {
                t[i].Trail_Array[j] = t[i].Trail_Array[j - 1];
            }

            t[i].Trail_Array[0] = b[i].position;

            if (t[i].count < t[i].maximum_trail_points)
            {
                t[i].count++;
            }
        }
    }
}

int main()
{
    const int window_height = 800;
    const int window_width = 800;

    SetConfigFlags(FLAG_WINDOW_RESIZABLE);

    InitWindow(window_width, window_height, "3 Body Problem");

    Font HUDfont = LoadFont("CAMBRIAB.TTF");

    // Creating the three bodies array
    Body bodies[3];

    // Trails array
    Trail trails[3];

    PlanetInitialization(bodies);

    // Initializing the trails
    for (int i = 0; i < 3; i++)
    {
        trails[i].Trail_Array[0] = bodies[i].position;
        trails[i].count = 1;
    }

    // Gravitational Constant and Min Distance
    float softening = bodies[0].radius + bodies[1].radius;
    float G = 2200.0;
    float F;
    Vector2 force;
    Vector2 acceleration;

    Planet_InitialVel_Initialization(bodies, G, softening, COM_Calculation(bodies));
    bodies[1].velocity.x = bodies[1].velocity.x + 1.0; // introducing a slight chaoticism

    Camera2D camera;
    camera.target = {COM_Calculation(bodies).x, COM_Calculation(bodies).y};
    camera.rotation = 0.0;

    bool collision[3] = {false, false, false};
    bool previousCollision[3] = {false, false, false};

    // Fixed Delta Time for less error
    const float fixeddt = 1.0 / 240.0;
    float accumulator = 0.0;
    float simulation_speed = 2.0;

    SetTargetFPS(60);
    while (!WindowShouldClose())
    {
        Vector2 COM_forcam = COM_Calculation(bodies);
        camera.target = COM_forcam;
        camera.offset = {GetScreenWidth() / 2.0f, GetScreenHeight() / 2.0f};
        camera.zoom = fminf((float)GetScreenWidth() / 800.0f, (float)GetScreenHeight() / 800.0f);
        float frametime = GetFrameTime();

        accumulator = accumulator + (frametime * simulation_speed);

        while (accumulator >= fixeddt)
        {
            // Array of accelerations and acceleration loop
            Vector2 A[3];
            for (int i = 0; i < 3; i++)
            {
                Vector2 Total_Acceleration = {};
                Vector2 direction;
                Vector2 nrml_direction;
                float distance;
                for (int j = 0; j < 3; j++)
                {
                    if (i != j)
                    {
                        direction = Vector2Subtract(bodies[j].position, bodies[i].position);
                        distance = Vector2Length(direction);
                        nrml_direction = Vector2Normalize(direction);
                        F = (G * bodies[i].mass * bodies[j].mass) / ((distance * distance) + (softening * softening));
                        force = Vector2Scale(nrml_direction, F);
                        acceleration = force / bodies[i].mass;
                        Total_Acceleration = Vector2Add(Total_Acceleration, acceleration);
                    }
                }
                A[i] = Total_Acceleration;
            }

            // Velocity calculation loop and updation
            for (int i = 0; i < 3; i++)
            {
                Vector2 Final_Velocity;
                Final_Velocity = {Vector2Add(bodies[i].velocity, (Vector2Scale(A[i], fixeddt)))};
                bodies[i].velocity = Final_Velocity;
            }

            // Position calculation loop and updation
            for (int i = 0; i < 3; i++)
            {
                Vector2 Final_Pos;
                Final_Pos = {Vector2Add(bodies[i].position, (Vector2Scale(bodies[i].velocity, fixeddt)))};
                bodies[i].position = Final_Pos;
            }

            int pairIndex = 0;
            for (int i = 0; i < 3; i++)
            {
                for (int j = i + 1; j < 3; j++)
                {
                    collision[pairIndex] = CheckCollisionCircles(
                        bodies[i].position, bodies[i].radius,
                        bodies[j].position, bodies[j].radius);

                    // Detect a new collision
                    if (collision[pairIndex] && !previousCollision[pairIndex])
                    {
                        bodies[i].isFlashing = true;
                        bodies[j].isFlashing = true;

                        bodies[i].flashTimer = 0.30f;
                        bodies[j].flashTimer = 0.30f;
                    }
                    previousCollision[pairIndex] = collision[pairIndex];
                    pairIndex++;
                }
            }

            for (int i = 0; i < 3; i++)
            {
                if (bodies[i].isFlashing == true)
                {
                    bodies[i].flashTimer = bodies[i].flashTimer - fixeddt;
                    if (bodies[i].flashTimer <= 0)
                    {
                        bodies[i].flashTimer = 0;
                        bodies[i].isFlashing = false;
                    }
                }
            }

            accumulator = accumulator - fixeddt;
        }

        Update_Trails(bodies, trails);

        BeginDrawing();
        BeginMode2D(camera);
        ClearBackground(BLACK);

        Drawing_The_Trails(bodies, trails);

        Drawing_The_Lines(bodies, COM_Calculation(bodies), Triangle_Centre_Calculation(bodies));

        Drawing_Planets_With_Glow(bodies);

        EndMode2D();

        PrintingTexts(bodies, HUDfont);

        EndDrawing();
    }
    UnloadFont(HUDfont);
}