// This challenge is to build your own version of the Unix command line tool wc!
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define SIZE 4096

void read_lines(FILE *fptr)
{
    char *lines = 0;
    unsigned char buffer[SIZE];
    int line_count = 0;
    while ((lines = fgets(buffer, sizeof(buffer), fptr)) != NULL)
    {
        line_count++;
    }
    printf("%d : Line count\n", line_count);
}

void bytes_count(FILE *fptr)
{
    size_t count = 0;
    size_t bytes_read;
    unsigned char buffer[SIZE];

    while ((bytes_read = fread(buffer, sizeof(unsigned char), SIZE, fptr)) > 0)
    {
        count = count + bytes_read;
    }

    printf("%u : character count\n", count);
}

void read_words(FILE *fptr)
{
    char *lines = NULL;
    char *word = NULL;
    const char *delimiters = " \t\n\r";

    unsigned char buffer[SIZE];
    int word_count = 0, line_count = 1;
    while ((lines = fgets(buffer, sizeof(buffer), fptr)) != NULL)
    {
        word = strtok(lines, delimiters);
        while (word != NULL)

        {
            word = strtok(NULL, delimiters);

            word_count++;
        }
    }
    printf("%d : word count\n", word_count);
}

void which_command(char *command)
{
    printf("file as an stdin input\n");
    FILE *fptr = stdin;
    if (strcmp(command, "-c") == 0)
    {
        bytes_count(fptr);
    }

    if (strcmp(command, "-l") == 0)
    {
        read_lines(fptr);
    }

    if (strcmp(command, "-w") == 0)
    {
        read_words(fptr);
    }
}

int main(int argc, char *argv[])
{
    FILE *fptr;
    char *command = argv[1];

    if (argc == 2)
    {

        if (((strcmp(command, "-c") == 0)) || ((strcmp(command, "-l") == 0)) || ((strcmp(command, "-w") == 0)))
        {
            which_command(argv[1]);
            return 0;
        }
        else
        {
            printf("No flag passed\n", argv[0]);
            fptr = fopen(argv[1], "rb");
            if (fptr == NULL)
            {
                printf("failed to open the file\n");
                return 1;
            }
            bytes_count(fptr);
            rewind(fptr);

            read_lines(fptr);
            rewind(fptr);

            read_words(fptr);
            rewind(fptr);
        }
    }
    else if(argc == 3)
    {
        printf("flag passed\n", argv[0]);
        fptr = fopen(argv[2], "rb");
            if (strcmp(command, "-c") == 0)
    {
        bytes_count(fptr);
    }

    if (strcmp(command, "-l") == 0)
    {
        read_lines(fptr);
    }

    if (strcmp(command, "-w") == 0)
    {
        read_words(fptr);
    }
    }
}