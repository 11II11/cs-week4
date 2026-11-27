#include <stdint.h>
#include <stdio.h>

int main(int argc, char *argv[])
{
    if (argc != 2)
    {
        fprintf(stderr, "Usage: ./recover card.raw\n");
        return 1;
    }

    FILE *card = fopen(argv[1], "rb");

    if (card == NULL)
    {
        perror("Input file");
        return 1;
    }

    uint8_t buffer[512];

    int count = 0;

    FILE *output = NULL;

    char filename[8];


    while (fread(buffer, 1, 512, card) == 512)
    {
        if (buffer[0] == 0xff &&
            buffer[1] == 0xd8 &&
            buffer[2] == 0xff &&
            (buffer[3] & 0xf0) == 0xe0)
        {
            if (output != NULL)
            {
                if (fclose(output) != 0)
                {
                    perror("Could not close output file");
                    fclose(card);
                    return 1;
                }

                output = NULL;
            }

            snprintf(filename, sizeof(filename), "%03i.jpg", count);

            output = fopen(filename, "wb");

            if (output == NULL)
            {
                perror("Could not create output file");
                fclose(card);
                return 1;
            }

            count++;
        }

        if (output != NULL)
        {
            if (fwrite(buffer, 1, 512, output) != 512)
            {
                perror("Could not write output file");
                fclose(output);
                fclose(card);
                return 1;
            }
        }
    }

    if (ferror(card))
    {
        perror("Could not read input file");

        if (output != NULL)
        {
            fclose(output);
        }

        fclose(card);
        return 1;
    }

    if (output != NULL)
    {
        if (fclose(output) != 0)
        {
            perror("Could not close output file");
            fclose(card);
            return 1;
        }
    }

    if (fclose(card) != 0)
    {
        perror("Could not close input file");
        return 1;
    }

    return 0;
}