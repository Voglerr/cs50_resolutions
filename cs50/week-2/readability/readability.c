#include <cs50.h>
#include <ctype.h>
#include <math.h>
#include <stdio.h>
#include <string.h>

int calculate_grade(string text);
int coleman_liau_index(float L, float S);

int main(void)
{
    string text = get_string("Text: ");
    int index = calculate_grade(text);

    if (index < 1)
    {
        printf("Before Grade 1\n");
    }
    else if (index < 16)
    {
        printf("Grade %i\n", index);
    }
    else
    {
        printf("Grade 16+\n");
    }
    return 0;
}

int calculate_grade(string text)
{
    int text_length = strlen(text);
    if (text_length == 0)
    {
        return 0;
    }

    // Calculate how many letters, words and sentences
    int letters = 0;
    int words = 1;
    int sentences = 0;
    for (int i = 0; i < text_length; i++)
    {
        if (isalpha(text[i]))
        {
            letters += 1;
        }
        // Words in this problem are every sequence of characters separated by spaces
        else if (text[i] == ' ')
        {
            words += 1;
        }
        // Sentences in this problem are every sequence of characters terminated by '!', '?' or '.'
        else if (text[i] == '!' || text[i] == '?' || text[i] == '.')
        {
            sentences += 1;
        }
    }
    // L: letters per 100 words
    // S: sentences per 100 words
    float L = letters * 100.0 / words;
    float S = sentences * 100.0 / words;
    return coleman_liau_index(L, S);
}

int coleman_liau_index(float L, float S)
{
    // index = 0.0588 * L - 0.296 * S - 15.8 where L is the average number of letters
    // per 100 words in the text, and S is the average number of sentences per 100 words in the
    // text.
    return round(0.0588 * L - 0.296 * S - 15.8);
}
