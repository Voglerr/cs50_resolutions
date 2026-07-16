#include "helpers.h"
#include <math.h>
#include <stdio.h>
#include <strings.h>

// Convert image to grayscale
void grayscale(int height, int width, RGBTRIPLE image[height][width])
{
    for (int i = 0; i < height; i++)
    {
        BYTE average;
        for (int j = 0; j < width; j++)
        {
            // Taking the average of red, green and blue
            average =
                round((image[i][j].rgbtBlue + image[i][j].rgbtGreen + image[i][j].rgbtRed) / 3.0);
            image[i][j].rgbtBlue = average;
            image[i][j].rgbtGreen = average;
            image[i][j].rgbtRed = average;
        }
    }
}

// Convert image to sepia
void sepia(int height, int width, RGBTRIPLE image[height][width])
{
    // Copy the image so the code can use the original values in the calculation
    RGBTRIPLE copy_image[height][width];
    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width; j++)
        {
            copy_image[i][j] = image[i][j];
        }
    }

    int sepiaRed, originalRed;
    int sepiaGreen, originalGreen;
    int sepiaBlue, originalBlue;

    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width; j++)
        {
            originalRed = copy_image[i][j].rgbtRed;
            originalGreen = copy_image[i][j].rgbtGreen;
            originalBlue = copy_image[i][j].rgbtBlue;

            sepiaRed = round(.393 * originalRed + .769 * originalGreen + .189 * originalBlue);
            if (sepiaRed > 255)
            {
                sepiaRed = 255;
            }

            sepiaGreen = round(.349 * originalRed + .686 * originalGreen + .168 * originalBlue);
            if (sepiaGreen > 255)
            {
                sepiaGreen = 255;
            }

            sepiaBlue = round(.272 * originalRed + .534 * originalGreen + .131 * originalBlue);
            if (sepiaBlue > 255)
            {
                sepiaBlue = 255;
            }

            image[i][j].rgbtRed = sepiaRed;
            image[i][j].rgbtGreen = sepiaGreen;
            image[i][j].rgbtBlue = sepiaBlue;
        }
    }
}

// Reflect image horizontally
void reflect(int height, int width, RGBTRIPLE image[height][width])
{
    RGBTRIPLE temp;
    int width_distance = width / 2;
    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width_distance; j++)
        {
            temp = image[i][width - j - 1];
            image[i][width - j - 1] = image[i][j];
            image[i][j] = temp;
        }
    }
}

// Blur image
void blur(int height, int width, RGBTRIPLE image[height][width])
{
    // Copy the image so the code can use the original values in the calculation
    RGBTRIPLE copy_image[height][width];
    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width; j++)
        {
            copy_image[i][j] = image[i][j];
        }
    }

    // Initializing variables
    int avg_red;
    int avg_green;
    int avg_blue;
    BYTE pixels_counted;

    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width; j++)
        {
            // Consider the actual pixel in the calculation
            avg_red = copy_image[i][j].rgbtRed;
            avg_green = copy_image[i][j].rgbtGreen;
            avg_blue = copy_image[i][j].rgbtBlue;
            pixels_counted = 1;

            // Pixels above
            if (i - 1 >= 0)
            {
                // In the same column
                avg_red += copy_image[i - 1][j].rgbtRed;
                avg_green += copy_image[i - 1][j].rgbtGreen;
                avg_blue += copy_image[i - 1][j].rgbtBlue;
                pixels_counted += 1;

                // In the left column
                if (j - 1 >= 0)
                {
                    avg_red += copy_image[i - 1][j - 1].rgbtRed;
                    avg_green += copy_image[i - 1][j - 1].rgbtGreen;
                    avg_blue += copy_image[i - 1][j - 1].rgbtBlue;
                    pixels_counted += 1;
                }

                // In the right column
                if (j + 1 < width)
                {
                    avg_red += copy_image[i - 1][j + 1].rgbtRed;
                    avg_green += copy_image[i - 1][j + 1].rgbtGreen;
                    avg_blue += copy_image[i - 1][j + 1].rgbtBlue;
                    pixels_counted += 1;
                }
            }

            // In the same row
            // In the left column
            if (j - 1 >= 0)
            {
                avg_red += copy_image[i][j - 1].rgbtRed;
                avg_green += copy_image[i][j - 1].rgbtGreen;
                avg_blue += copy_image[i][j - 1].rgbtBlue;
                pixels_counted += 1;
            }

            // In the right column
            if (j + 1 < width)
            {
                avg_red += copy_image[i][j + 1].rgbtRed;
                avg_green += copy_image[i][j + 1].rgbtGreen;
                avg_blue += copy_image[i][j + 1].rgbtBlue;
                pixels_counted += 1;
            }

            // Pixels below
            if (i + 1 < height)
            {
                avg_red += copy_image[i + 1][j].rgbtRed;
                avg_green += copy_image[i + 1][j].rgbtGreen;
                avg_blue += copy_image[i + 1][j].rgbtBlue;
                pixels_counted += 1;

                // In the left column
                if (j - 1 >= 0)
                {
                    avg_red += copy_image[i + 1][j - 1].rgbtRed;
                    avg_green += copy_image[i + 1][j - 1].rgbtGreen;
                    avg_blue += copy_image[i + 1][j - 1].rgbtBlue;
                    pixels_counted += 1;
                }

                // In the right column
                if (j + 1 < width)
                {
                    avg_red += copy_image[i + 1][j + 1].rgbtRed;
                    avg_green += copy_image[i + 1][j + 1].rgbtGreen;
                    avg_blue += copy_image[i + 1][j + 1].rgbtBlue;
                    pixels_counted += 1;
                }
            }

            // Take the average values
            avg_red = round(avg_red / (float) pixels_counted);
            avg_green = round(avg_green / (float) pixels_counted);
            avg_blue = round(avg_blue / (float) pixels_counted);

            // Change the image
            image[i][j].rgbtRed = avg_red;
            image[i][j].rgbtGreen = avg_green;
            image[i][j].rgbtBlue = avg_blue;
        }
    }
}
