#include <cs50.h>
#include <ctype.h>
#include <stdio.h>
#include <string.h>

int calculate_points(string word, const int points_array[]);
string scrabble(string player1, string player2, const int points_array[]);

int main(void)
{
    // How many points each letter is worth, from A to Z (it would be better to use something like
    // dictionary)
    const int POINTS[] = {1, 3, 3, 2,  1, 4, 2, 4, 1, 8, 5, 1, 3,
                          1, 1, 3, 10, 1, 1, 1, 1, 4, 4, 8, 4, 10};

    string player1 = get_string("Player 1: ");
    string player2 = get_string("Player 2: ");

    printf("%s\n", scrabble(player1, player2, POINTS));
}

// Return how many points a word is worth
int calculate_points(string word, const int points_array[])
{
    int points = 0;
    for (int i = 0; i < strlen(word); i++)
    {
        if (islower(word[i]))
        {

            points += points_array[word[i] - 'a'];
        }

        else if (isupper(word[i]))
        {
            points += points_array[word[i] - 'A'];
        }
    }

    return points;
}

// Return the winner of the game or a tie
string scrabble(string player1, string player2, const int points_array[])
{
    int points_p1 = calculate_points(player1, points_array);
    int points_p2 = calculate_points(player2, points_array);

    if (points_p1 > points_p2)
    {
        return "Player 1 wins!";
    }

    else if (points_p1 < points_p2)
    {
        return "Player 2 wins!";
    }

    else
    {
        return "Tie!";
    }
}
