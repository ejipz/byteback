#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

int main(int argc, char *argv[])
{
    // Accept a single command-line argument
    if (argc != 2)
    {
        printf("Usage: ./byteback FILE\n");
        return 1;
    }

    // Open the memory card
    FILE *card = fopen(argv[1], "r");
    if (card == NULL)
    {
        printf("Unable to open file.");
        return 1;
    }

    // initialise vars
    uint8_t buffer[512];
    int count = 0;
    FILE *output = NULL;
    char *filename = malloc(8 * sizeof(char));

    // read data from card in blocks of 512 bytes
    while (fread(buffer, 1, 512, card) == 512)
    {
        // find jpg header
        if (buffer[0] == 0xff && buffer[1] == 0xd8 && buffer[2] == 0xff &&
            (buffer[3] & 0xf0) == 0xe0)
        {
            // first image
            if (count == 0)
            {
                // generate filename
                sprintf(filename, "%03i.jpg", count);

                // create and write to generated file
                output = fopen(filename, "w");
                fwrite(buffer, 1, 512, output);

                // increment count
                count++;
            }
            else
            {
                // not first image so we have to close the previous file first
                fclose(output);

                sprintf(filename, "%03i.jpg", count);
                output = fopen(filename, "w");
                fwrite(buffer, 1, 512, output);
                count++;
            }
        }
        // if byte does not contain the header but the first image has been found
        else if (count > 0)
        {
            // continue writing to the same file
            fwrite(buffer, 1, 512, output);
        }
    }

    // close all opened files and free allocated memory to prevent memory leak
    fclose(card);
    fclose(output);
    free(filename);
}