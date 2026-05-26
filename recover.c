#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>

typedef uint8_t BYTE;

int main(int argc, char *argv[])
{
    // Check command-line arguments
    if (argc != 2)
    {
        printf("Usage: ./recover image\n");
        return 1;
    }

    // Open forensic image
    FILE *input = fopen(argv[1], "r");

    if (input == NULL)
    {
        printf("Could not open file.\n");
        return 1;
    }

    // Buffer for reading 512 bytes
    BYTE buffer[512];

    // File pointer for recovered JPEGs
    FILE *output = NULL;

    // Filename array
    char filename[8];

    int jpg_count = 0;

    // Read blocks of 512 bytes
    while (fread(buffer, 1, 512, input) == 512)
    {
        // Check for JPEG signature
        if (buffer[0] == 0xff &&
            buffer[1] == 0xd8 &&
            buffer[2] == 0xff &&
            (buffer[3] & 0xf0) == 0xe0)
        {
            // Close previous JPEG if open
            if (output != NULL)
            {
                fclose(output);
            }

            // Create filename
            sprintf(filename, "%03i.jpg", jpg_count);

            // Open new JPEG file
            output = fopen(filename, "w");

            jpg_count++;
        }

        // Write to JPEG if found
        if (output != NULL)
        {
            fwrite(buffer, 1, 512, output);
        }
    }

    // Close remaining files
    if (output != NULL)
    {
        fclose(output);
    }

    fclose(input);

    return 0;
}
