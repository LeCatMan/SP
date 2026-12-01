#include <stdio.h>
#include <stdbool.h>
#include <unistd.h>
#include <time.h>
#include <stdlib.h>
#include "raylib.h"


int m = 40;
int gridsize = 25;
Texture2D Human;
bool TextureOn = false;
bool SquareOn = true;

int cell(int x,int y,bool alive)
{
    if (alive)
    {
        
        DrawTexture(Human, x*m, y*m, (Color){255.0f, 255.0f ,255.0f, 255.0f});
    
        if (SquareOn)
        {
            DrawRectangle(x*m,y*m,m,m,WHITE);
        }
        if (TextureOn)
        {
            DrawTexture(Human, x*m, y*m, (Color){255.0f, 255.0f ,255.0f, 255.0f});
        }
        if (!TextureOn && !SquareOn)
        {
            DrawRectangle(x*m,y*m,m,m,WHITE);
        }

    }
    else
    {
        return 0;
    }
    return 0;
}

int main()
{
    InitWindow(gridsize*m,gridsize*m,"The Game Of Life");
    srand(time(NULL));
    bool array[gridsize][gridsize];
    bool next[gridsize][gridsize];
    int neighbors = 0;
    SetTargetFPS(10);
    SetExitKey(KEY_ESCAPE);
    Human = LoadTexture("Human.png");

    for (int x = 0; x < gridsize; x++)
    {
        for (int y = 0; y < gridsize; y++)
        {
            array[x][y] = false;
        }
    }

    for (int y = 0; y < gridsize; y++)
    {
        for (int x = 0; x < gridsize; x++)
        {
            array[x][y] = rand() % 2;
        }
    }

    while (!WindowShouldClose())
    {
        BeginDrawing();
        ClearBackground(BLACK);

        if (IsKeyPressed(KEY_R))
        {
            for (int x = 0; x < gridsize; x++)
            {
                for (int y = 0; y < gridsize; y++)
                {
                    array[x][y] = false;
                }
            }

            for (int y = 0; y < gridsize; y++)
            {
                for (int x = 0; x < gridsize; x++)
                {
                    array[x][y] = rand() % 2;
                }
            }
        }
        
        if (IsKeyPressed(KEY_H))
        {
            if (TextureOn)
            {
                TextureOn = false;
            }
            else
            {
                TextureOn = true;
            }
        }
        
        if (IsKeyPressed(KEY_S))
        {
            if (SquareOn)
            {
                SquareOn = false;
            }
            else
            {
                SquareOn = true;
            }
        }
        
        
        for (int y = 0; y < gridsize; y++)
        {
            for (int x = 0; x < gridsize; x++)
            {
                int neighbors = 0; // Reset for this cell

                for (int dy = -1; dy <= 1; dy++)
                {
                    for (int dx = -1; dx <= 1; dx++)
                    {
                        if (dx == 0 && dy == 0)
                            continue;

                        int nx = x + dx;
                        int ny = y + dy;

                        if (nx < 0 || nx >= gridsize ||
                            ny < 0 || ny >= gridsize)
                            continue;

                        if (array[nx][ny])
                        {
                            neighbors++;
                        }
                    }
                }
                if (array[x][y])
                {
                    if (neighbors == 2 || neighbors == 3)
                        next[x][y] = true;
                    else
                        next[x][y] = false;
                }
                else
                {
                    if (neighbors == 3)
                        next[x][y] = true;
                    else
                        next[x][y] = false;
                }

                //printf("Cell (%d,%d) has %d neighbors\n", x, y, neighbors);
            }
        }

        for (int x = 0; x < gridsize; x++)
        {
            for (int y = 0; y < gridsize; y++)
            {
                cell(x,y,array[x][y]);
            }
        }

        for (int x = 0; x < gridsize; x++)
        {
            for (int y = 0; y < gridsize; y++)
            {
                array[x][y] = next[x][y];
            }
        }

        EndDrawing();
    }
    return 0;
}
