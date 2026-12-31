#include <raylib.h>
#include <stdio.h>
#include <stdbool.h>

struct Player
{
    bool p1[3][3];
    bool p2[3][3];
    int currentplayer;
    int winningplayer;
};

int map(int turn, int currentplayer, bool p1[3][3], bool p2[3][3]);
int win(bool p1[3][3], bool p2[3][3]);
void drawgrid(bool p1[3][3], bool p2[3][3]);
void drawx(int x, int y);
void drawo(int x, int y);



int main(void)
{
    bool gameover = false;

    struct Player player = {0};
    player.currentplayer = 1;

    const int screenWidth = 800;
    const int screenHeight = 450;

    InitWindow(screenWidth, screenHeight, "Tic Tac Toe");

    SetTargetFPS(60);

    while (!WindowShouldClose())
    {
        BeginDrawing();
        ClearBackground(RAYWHITE);

        if (gameover)
            DrawText(TextFormat("Player %d won!", player.winningplayer), 20, 20, 20, BLACK);
        else
            DrawText(TextFormat("Player %d's turn:", player.currentplayer), 20, 20, 20, BLACK);

        DrawLine(350, 75, 350, 375, BLACK);
        DrawLine(450, 75, 450, 375, BLACK);
        DrawLine(250, 175, 550, 175, BLACK);
        DrawLine(250, 275, 550, 275, BLACK);

        for (int row = 0; row < 3; row++)
        {
            for (int col = 0; col < 3; col++)
            {
                int x = 250 + col * 100;
                int y = 75 + row * 100;

                if (player.p1[row][col])
                    drawx(x, y);
                else if (player.p2[row][col])
                    drawo(x, y);
            }
        }

        EndDrawing();

        if (!gameover && IsMouseButtonPressed(MOUSE_LEFT_BUTTON))
        {
            int mouseX = GetMouseX();
            int mouseY = GetMouseY();
            int turn = 0;

            if (mouseX >= 250 && mouseX < 550 && mouseY >= 75 && mouseY < 375)
                turn = ((mouseY - 75) / 100) * 3 + (mouseX - 250) / 100 + 1;

            if (turn != 0 && map(turn, player.currentplayer, player.p1, player.p2) == 0)
            {
                player.winningplayer = win(player.p1, player.p2);
                if (player.winningplayer != 0)
                    gameover = true;
                else
                    player.currentplayer = player.currentplayer == 1 ? 2 : 1;
            }
        }
    }

    if (player.winningplayer != 0)
        printf("Player %d won!\n", player.winningplayer);
    CloseWindow();

    return 0;
}

void drawx(int x, int y)
{
    DrawLine(x, y, x + 100, y + 100, BLACK);
    DrawLine(x + 100, y, x, y + 100, BLACK);
}

void drawo(int x, int y)
{
    DrawCircle(x + 50, y + 50, 50, BLACK);
}

int map(int turn, int currentplayer, bool p1[3][3], bool p2[3][3])
{
    bool (*player)[3] = currentplayer == 1 ? p1 : p2;

    switch (turn)
    {
    case 1:
        if (p1[0][0] == true)
        {
            return 1;
        }
        else if (p2[0][0] == true)
        {
            return 2;
        }
        else
        {
            player[0][0] = true;
            break;
        }
    case 2:
        if (p1[0][1] == true)
        {
            return 1;
        }
        else if (p2[0][1] == true)
        {
            return 2;
        }
        else
        {
            player[0][1] = true;
            break;
        }
    case 3:
        if (p1[0][2] == true)
        {
            return 1;
        }
        else if (p2[0][2] == true)
        {
            return 2;
        }
        else
        {
            player[0][2] = true;
            break;
        }
    case 4:
        if (p1[1][0] == true)
        {
            return 1;
        }
        else if (p2[1][0] == true)
        {
            return 2;
        }
        else
        {
            player[1][0] = true;
            break;
        }
    case 5:
        if (p1[1][1] == true)
        {
            return 1;
        }
        else if (p2[1][1] == true)
        {
            return 2;
        }
        else
        {
            player[1][1] = true;
            break;
        }
    case 6:
        if (p1[1][2] == true)
        {
            return 1;
        }
        else if (p2[1][2] == true)
        {
            return 2;
        }
        else
        {
            player[1][2] = true;
            break;
        }
    case 7:
        if (p1[2][0] == true)
        {
            return 1;
        }
        else if (p2[2][0] == true)
        {
            return 2;
        }
        else
        {
            player[2][0] = true;
            break;
        }
    case 8:
        if (p1[2][1] == true)
        {
            return 1;
        }
        else if (p2[2][1] == true)
        {
            return 2;
        }
        else
        {
            player[2][1] = true;
            break;
        }
    case 9:
        if (p1[2][2] == true)
        {
            return 1;
        }
        else if (p2[2][2] == true)
        {
            return 2;
        }
        else
        {
            player[2][2] = true;
            break;
        }
    default:
        return 0;
    }

    return 0;
}

int win(bool p1[3][3], bool p2[3][3])
{
    if ((p1[0][0] && p1[0][1] && p1[0][2]) ||
        (p1[1][0] && p1[1][1] && p1[1][2]) ||
        (p1[2][0] && p1[2][1] && p1[2][2]) ||
        (p1[0][0] && p1[1][0] && p1[2][0]) ||
        (p1[0][1] && p1[1][1] && p1[2][1]) ||
        (p1[0][2] && p1[1][2] && p1[2][2]) ||
        (p1[0][0] && p1[1][1] && p1[2][2]) ||
        (p1[0][2] && p1[1][1] && p1[2][0]))
    {
        return 1;
    }

    if ((p2[0][0] && p2[0][1] && p2[0][2]) ||
        (p2[1][0] && p2[1][1] && p2[1][2]) ||
        (p2[2][0] && p2[2][1] && p2[2][2]) ||
        (p2[0][0] && p2[1][0] && p2[2][0]) ||
        (p2[0][1] && p2[1][1] && p2[2][1]) ||
        (p2[0][2] && p2[1][2] && p2[2][2]) ||
        (p2[0][0] && p2[1][1] && p2[2][2]) ||
        (p2[0][2] && p2[1][1] && p2[2][0]))
    {
        return 2;
    }

    return 0;
}











