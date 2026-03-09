#include "helpers.h"
#include <math.h>

// Convert image to grayscale
void grayscale(int height, int width, RGBTRIPLE image[height][width])
{
    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width; j++)
        {
            int newRGB =
                round((image[i][j].rgbtBlue + image[i][j].rgbtGreen + image[i][j].rgbtRed) / 3.0);
            image[i][j].rgbtBlue = newRGB;
            image[i][j].rgbtGreen = newRGB;
            image[i][j].rgbtRed = newRGB;
        }
    }
    return;
}

// Convert image to sepia
void sepia(int height, int width, RGBTRIPLE image[height][width])
{
    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width; j++)
        {
            int R = round((0.393 * image[i][j].rgbtRed) + (0.769 * image[i][j].rgbtGreen) +
                          (0.189 * image[i][j].rgbtBlue));

            int G = round((0.349 * image[i][j].rgbtRed) + (0.686 * image[i][j].rgbtGreen) +
                          (0.168 * image[i][j].rgbtBlue));

            int B = round((0.272 * image[i][j].rgbtRed) + (0.534 * image[i][j].rgbtGreen) +
                          (0.131 * image[i][j].rgbtBlue));

            if (R > 255)
            {
                R = 255;
            }
            if (G > 255)
            {
                G = 255;
            }
            if (B > 255)
            {
                B = 255;
            }

            image[i][j].rgbtRed = R;

            image[i][j].rgbtGreen = G;

            image[i][j].rgbtBlue = B;
        }
    }
    return;
}

// Reflect image horizontally
void reflect(int height, int width, RGBTRIPLE image[height][width])
{
    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width / 2; j++)
        {
            RGBTRIPLE pene = image[i][width - (j + 1)];
            RGBTRIPLE guebo = image[i][j];
            image[i][width - (j + 1)] = guebo;
            image[i][j] = pene;
        }
    }
    return;
}

// Blur image
void blur(int height, int width, RGBTRIPLE image[height][width])
{
    RGBTRIPLE semen[height][width];
    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width; j++)
        {
            semen[i][j] = image[i][j];
        }
    }

    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width; j++)
        {
            int r = 0;
            float cunt = 0;
            for (int p = (i - 1); p < (i - 1) + 3; p++)
            {
                if (p >= 0 && p < height)
                {
                    for (int x = (j - 1); x < (j - 1) + 3; x++)
                    {
                        if (x >= 0 && x < width)
                        {
                            r = r + image[p][x].rgbtRed;
                            cunt++;
                        }
                    }
                }
            }
            r = round(r / cunt);
            semen[i][j].rgbtRed = r;

            int g = 0;
            float cuntt = 0;
            for (int p = (i - 1); p < (i - 1) + 3; p++)
            {
                if (p >= 0 && p < height)
                {
                    for (int x = (j - 1); x < (j - 1) + 3; x++)
                    {
                        if (x >= 0 && x < width)
                        {
                            g = g + image[p][x].rgbtGreen;
                            cuntt++;
                        }
                    }
                }
            }
            g = round(g / cuntt);
            semen[i][j].rgbtGreen = g;

            int b = 0;
            float cunttt = 0;
            for (int p = (i - 1); p < (i - 1) + 3; p++)
            {
                if (p >= 0 && p < height)
                {
                    for (int x = (j - 1); x < (j - 1) + 3; x++)
                    {
                        if (x >= 0 && x < width)
                        {
                            b = b + image[p][x].rgbtBlue;
                            cunttt++;
                        }
                    }
                }
            }
            b = round(b / cunttt);
            semen[i][j].rgbtBlue = b;
        }
    }
    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width; j++)
        {
            image[i][j] = semen[i][j];
        }
    }

    return;
}
