// Modifies the volume of an audio file

#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

// Number of bytes in .wav header
const int HEADER_SIZE = 44;

int main(int argc, char *argv[])
{
    // Check command-line arguments
    if (argc != 4)
    {
        printf("Usage: ./volume input.wav output.wav factor\n");
        return 1;
    }

    // Open files and determine scaling factor
    FILE *input = fopen(argv[1], "r");
    if (input == NULL)
    {
        printf("Could not open file.\n");
        return 1;
    }

    FILE *output = fopen(argv[2], "w");
    if (output == NULL)
    {
        printf("Could not open file.\n");
        return 1;
    }

    float factor = atof(argv[3]);

     // Create buffer for header
    uint8_t header[HEADER_SIZE];

    // Read header from input
    fread(header, HEADER_SIZE, 1, input);

    // Write header to output
    fwrite(header, HEADER_SIZE, 1, output);

    // Create buffer for one sample
    int16_t sample;

    // Read samples until end of file
    while (fread(&sample, sizeof(int16_t), 1, input))
    {
        // Scale sample
        sample = sample * factor;
 // Write updated sample to output
        fwrite(&sample, sizeof(int16_t), 1, output);
    }

    // Close files
    fclose(input);
    fclose(output);
}
