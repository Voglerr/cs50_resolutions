#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

typedef uint8_t BYTE;

void find_first_jpeg(FILE *memory, const int block_size, BYTE buffer[block_size]);

int main(int argc, char *argv[])
{
    // Ensure proper usage
    if (argc != 2)
    {
        printf("Usage: ./recover file\n");
        return 1;
    }

    // Open memory card
    FILE *file = fopen(argv[1], "r");
    if (file == NULL)
    {
        printf("%s couldn't be opened\n", argv[1]);
        return 1;
    }

    // Initializing variables
    const int BLOCK_SIZE = 512;
    BYTE buffer[BLOCK_SIZE];
    char file_name[8];
    int jpegs_found = 0;
    FILE *new_jpeg = NULL;

    // Search for first JPEG
    find_first_jpeg(file, BLOCK_SIZE, buffer);

    // Open new JPEG file
    sprintf(file_name, "%03i.jpg", jpegs_found);
    new_jpeg = fopen(file_name, "w");
    if (new_jpeg == NULL)
    {
        printf("Couldn't open %s\n", file_name);
        fclose(file);
        return 1;
    }

    jpegs_found += 1;

    // Save bytes
    fwrite(buffer, BLOCK_SIZE, 1, new_jpeg);

    // Save all JPEGS
    while (fread(buffer, BLOCK_SIZE, 1, file) != 0)
    {
        // Beginning of a new JPEG found
        if (buffer[0] == 255 && buffer[1] == 216 && buffer[2] == 255 &&
            (buffer[3] >= 224 && buffer[3] <= 239))
        {
            // Close previous JPEG
            fclose(new_jpeg);

            // Create new file
            sprintf(file_name, "%03i.jpg", jpegs_found);
            new_jpeg = fopen(file_name, "w");
            if (new_jpeg == NULL)
            {
                printf("Couldn't open %s\n", file_name);
                fclose(file);
                return 1;
            }

            jpegs_found += 1;
        }

        // Save bytes
        fwrite(buffer, BLOCK_SIZE, 1, new_jpeg);
    }

    // Close last JPEG and memory card
    fclose(new_jpeg);
    fclose(file);
    return 0;
}

void find_first_jpeg(FILE *memory, const int block_size, BYTE buffer[block_size])
{
    // Search for first JPEG
    while (fread(buffer, block_size, 1, memory) != 0)
    {
        // Beginning of a JPEG found
        if (buffer[0] == 255 && buffer[1] == 216 && buffer[2] == 255 &&
            (buffer[3] >= 224 && buffer[3] <= 239))
        {
            return;
        }
    }
}
