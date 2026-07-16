#include <cs50.h>
#include <stdio.h>

int get_input(void);
void print_pyramid(int height);

int main(void)
{
    int height = get_input();
    print_pyramid(height);
}

int get_input(void)
{
    int input;

    // Get input between 1 and 8 inclusive
    do
    {
        input = get_int("Height: ");
    }
    while (input < 1 || input > 8);

    return input;
}

void print_pyramid(int height)
{
    for (int row = 0; row < height; row++)
    {
        // First pyramid
        // col1 starts greater than row so that the spaces can be added before the hashs are added
        for (int col1 = height - 1; col1 >= 0; col1--)
        {
            if (col1 > row)
            {
                printf(" ");
            }
            else
            {
                printf("#");
            }
        }

        // Spaces between the pyramids
        for (int spaces = 0; spaces < 2; spaces++)
        {
            printf(" ");
        }

        // Second pyramid
        for (int col2 = 0; col2 <= row; col2++)
        {
            printf("#");
        }

        printf("\n");
    }
}
