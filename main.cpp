#include <stdlib.h>
#include "raylib.h"
#include "raymath.h"

int main() {

    // Aqui considerei algumas medidas para tornar a visualização possível:
    // 10000km = 1 px = 10.0000.000 m
    // 1 unidade de massa = 10^24kg
    // O raio dos planetas é proporcional à massa, mas não necessariamente reflete a realidade
    // 1 segundo aqui equivale a 1 semana na vida real, ou 604800 segundos

    const double unm = pow(10, 24);
    const double und = 10000000;
    const double unt = 604800;

    const int width = 1800;
    const int height = 1000;
    InitWindow(width, height, "Simulação de gravitação");
    SetTargetFPS(60);

    const double G = 0.000000000066743;
    double Tforce = 0;
    double distance = 0;
    double dx, sen, cos, dy;
    Vector2 force;

    struct object{
        Vector2 position;
        Vector2 speed;
        Vector2 acceleration;
        double mass;
        double radius;
    };

    object A = {{300, 450},{1000, 2000},{0, 0}, 60 * unm ,20,};
    object B = {{600, 200},{0, 0},{0, 0}, 1000 * unm ,20};
    A.radius = cbrt((G * A.mass)/1e14);
    B.radius = cbrt((G * B.mass)/1e14);


    while (!WindowShouldClose()){

        double dt = GetFrameTime() * unt;
        dx = B.position.x * und - A.position.x * und;
        dy = B.position.y * und - A.position.y * und;
        distance = sqrt(dx * dx + dy * dy);
        Tforce = G * ((A.mass * B.mass)/(distance * distance));
        cos = dx / distance;
        sen = dy / distance;

        force.x = cos * Tforce;
        force.y = sen * Tforce;
        A.acceleration.x = (force.x) / A.mass;
        A.acceleration.y = (force.y) / A.mass;
        B.acceleration.x = -1 * (force.x) / B.mass;
        B.acceleration.y = -1 * (force.y) / B.mass;

        A.speed.x += A.acceleration.x * dt;
        A.speed.y += A.acceleration.y * dt;
        B.speed.x += B.acceleration.x * dt;
        B.speed.y += B.acceleration.y * dt;

        A.position.x += A.speed.x * dt / und;
        B.position.x += B.speed.x * dt / und;
        A.position.y += A.speed.y * dt / und;
        B.position.y += B.speed.y * dt / und;



        BeginDrawing();
        ClearBackground(BLACK);
        DrawCircleV(A.position, A.radius, RED);
        DrawCircleV(B.position, B.radius, YELLOW);
        DrawText(TextFormat("distance: %g M", distance), 10, 10, 20, WHITE);
        DrawText(TextFormat("force: %g N", force.x), 10, 35, 20, WHITE);
        DrawText(TextFormat("speed red: %g m/s", sqrt(A.speed.x * A.speed.x + A.speed.y * A.speed.y)), 10, 60, 20, WHITE);
        DrawText(TextFormat("speed yellow: %g", sqrt(B.speed.x * B.speed.x + B.speed.y * B.speed.y)), 10, 85, 20, WHITE);
        DrawText(TextFormat("acceleration yellow: %g", sqrt(A.acceleration.x * A.acceleration.x + A.acceleration.y * A.acceleration.y)), 10, 110, 20, WHITE);
        DrawText(TextFormat("acceleration blue: %g", sqrt(B.acceleration.x * B.acceleration.x + B.acceleration.y * B.acceleration.y)), 10, 135, 20, WHITE);
        DrawFPS(10, 160);
        EndDrawing();
    }

    CloseWindow();
    return 0;
}