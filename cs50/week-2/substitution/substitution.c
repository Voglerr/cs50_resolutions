#include <cs50.h>
#include <ctype.h>
#include <stdio.h>
#include <string.h>

string get_cipher_text(string text, string key);

int main(int argc, string argv[])
{
    // Checking correct usage of program
    if (argc != 2)
    {
        printf("Usage: ./substitution key\n");
        return 1;
    }

    // Checking command line argument in two stages
    string key = argv[1];
    int key_length = strlen(key);
    if (key_length != 26)
    {
        printf("Error: Key must contain 26 characters.\n");
        return 1;
    }

    // Checking if all 26 characters are alphabetical and if every one of them appears a single time
    int alphabet_size = 26;
    int letters[alphabet_size];
    for (int i = 0; i < alphabet_size; i++)
    {
        letters[i] = 0;
    }
    for (int i = 0; i < key_length; i++)
    {
        if (!(isalpha(key[i])))
        {
            printf("Error: Key must contain only alphabetical characters.\n");
            return 1;
        }

        int letter_index;
        if (islower(key[i]))
        {
            letter_index = key[i] - 'a';
        }
        else
        {
            letter_index = key[i] - 'A';
        }

        letters[letter_index] += 1;
        if (letters[letter_index] > 1)
        {
            printf("Error: Key contains repeated characters.\n");
            return 1;
        }
    }

    string input_text = get_string("plaintext: ");
    printf("ciphertext: %s\n", get_cipher_text(input_text, key));

    return 0;
}

string get_cipher_text(string text, string key)
{
    int text_length = strlen(text);
    for (int i = 0; i < text_length; i++)
    {
        int index_key;
        if (islower(text[i]))
        {
            index_key = text[i] - 'a';
            text[i] = tolower(key[index_key]);
        }
        else if (isupper(text[i]))
        {
            index_key = text[i] - 'A';
            text[i] = toupper(key[index_key]);
        }
    }

    return text;
}
