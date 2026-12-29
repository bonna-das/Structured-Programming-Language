#include <stdio.h>
#include <stdlib.h>
#include <conio.h>
#include <windows.h>
#include <time.h>

#define WIDTH 20
#define HEIGHT 20

int snakeX[400], snakeY[400];
int length = 3;

int foodX, foodY;
int score = 0;

int direction = 1;


int gameOver = 0;


void generateFood()
{
    int i, valid;

    do
    {
        valid = 1;

        foodX = rand() % (WIDTH - 2) + 1;
        foodY = rand() % (HEIGHT - 2) + 1;

        for (i = 0; i < length; i++)
        {
            if (snakeX[i] == foodX && snakeY[i] == foodY)
            {
                valid = 0;
                break;
            }
        }

    } while (!valid);
}


void draw()
{
    int x, y, i;

   COORD position;
position.X = 0;
position.Y = 0;

SetConsoleCursorPosition(
    GetStdHandle(STD_OUTPUT_HANDLE), position
);

    printf("SNAKE GAME\n");
    printf("Score: %d\n", score);

    for (y = 0; y < HEIGHT; y++)
    {
        for (x = 0; x < WIDTH; x++)
        {
            if (y == 0 || y == HEIGHT - 1 ||
                x == 0 || x == WIDTH - 1)
            {
                printf("#");
            }
            else if (x == foodX && y == foodY)
            {
                printf("*");
            }
            else
            {
                int found = 0;

                for (i = 0; i < length; i++)
                {
                    if (snakeX[i] == x && snakeY[i] == y)
                    {
                        if (i == 0)
                            printf("O");
                        else
                            printf("o");

                        found = 1;
                        break;
                    }
                }

                if (!found)
                    printf(" ");
            }
        }

        printf("\n");
    }

    printf("Controls: U = Up, D = Down, L = Left, R = Right\n");
}


void input()
{
    if (_kbhit())
    {
        char key = _getch();

        if ((key == 'r' || key == 'R') && direction != 2)
            direction = 1;

        else if ((key == 'l' || key == 'L') && direction != 1)
            direction = 2;

        else if ((key == 'u' || key == 'U') && direction != 4)
            direction = 3;

        else if ((key == 'd' || key == 'D') && direction != 3)
            direction = 4;
    }
}


void moveSnake()
{
    int newX = snakeX[0];
    int newY = snakeY[0];
    int i;

    if (direction == 1) newX++;
    else if (direction == 2) newX--;
    else if (direction == 3) newY--;
    else if (direction == 4) newY++;

    int ateFood = (newX == foodX && newY == foodY);

    if (newX <= 0 || newX >= WIDTH - 1 ||
        newY <= 0 || newY >= HEIGHT - 1)
    {
        gameOver = 1;
        return;
    }

   
    int limit = length;

    if (!ateFood)
        limit--;

    for (i = 0; i < limit; i++)
    {
        if (snakeX[i] == newX && snakeY[i] == newY)
        {
            gameOver = 1;
            return;
        }
    }

    if (ateFood)
    {
        length++;
        score += 10;
    }

    
    for (i = length - 1; i > 0; i--)
    {
        snakeX[i] = snakeX[i - 1];
        snakeY[i] = snakeY[i - 1];
    }

    snakeX[0] = newX;
    snakeY[0] = newY;

    if (ateFood)
        generateFood();
}


int main()
{
    srand(time(NULL));

    snakeX[0] = 5;
    snakeY[0] = 5;

    snakeX[1] = 4;
    snakeY[1] = 5;

    snakeX[2] = 3;
    snakeY[2] = 5;

    generateFood();
    system("cls");

    while (!gameOver)
    {
        draw();
        input();
        moveSnake();

        Sleep(500);
    }

    system("cls");

    printf("GAME OVER!\n");
    printf("Your final score: %d\n", score);
    printf("Thanks for playing!\n");

    return 0;
}
