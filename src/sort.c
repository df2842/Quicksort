#include <errno.h>
#include <getopt.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "quicksort.h"

#define MAX_STRLEN     64 // Not including '\0' or '\n'
#define MAX_ELEMENTS 1024

void free_string_array(char **array, int len)
{
    while (len-- > 0)
    {
        free(*array++);
    }
}

int parse_integers(int *array, char *buf, FILE *input)
{
    int len = 0;
    while (fgets(buf, MAX_STRLEN + 2, input))
    {
        *strchr(buf, '\n') = '\0';

        char *endptr;
        array[len++] = (int)strtol(buf, &endptr, 10);
    }

    return len;
}

int parse_doubles(double *array, char *buf, FILE *input)
{
    int len = 0;
    while (fgets(buf, MAX_STRLEN + 2, input))
    {
        *strchr(buf, '\n') = '\0';

        char *endptr;
        array[len++] = strtod(buf, &endptr);
    }

    return len;
}

int parse_strings(char **array, char *buf, FILE *input)
{
    int len = 0;
    while (fgets(buf, MAX_STRLEN + 2, input))
    {
        *strchr(buf, '\n') = '\0';

        array[len] = malloc((strlen(buf) + 1) * sizeof(char));
        if (!array[len])
        {
            fprintf(stderr, "Error: malloc failed.\n");
            free_string_array(array, len);
            exit(EXIT_FAILURE);
        }
        strcpy(array[len++], buf);
    }

    return len;
}

void print_integers(int *array, int len)
{
    while (len-- > 0)
    {
        printf("%d\n", *array++);
    }
}

void print_doubles(double *array, int len)
{
    while (len-- > 0)
    {
        printf("%f\n", *array++);
    }
}

void print_strings(char **array, int len)
{
    while (len-- > 0)
    {
        printf("%s\n", *array++);
    }
}

int main(int argc, char **argv)
{
    int sort_integers = 0;
    int sort_doubles = 0;

    opterr = 0;
    int opt;
    while ((opt = getopt(argc, argv, ":id")) != -1)
    {
        switch (opt)
        {
            case 'i':
                sort_integers = 1;
                break;
            case 'd':
                sort_doubles = 1;
                break;
            case '?':
                fprintf(stderr, "Error: Unknown option '-%c' received.\n"
                                "Usage: ./sort [-i|-d] [filename]\n"
                                "   -i: Specifies the input contains ints.\n"
                                "   -d: Specifies the input contains doubles.\n"
                                "   filename: The file to sort. If no file is supplied, input is read from\n"
                                "             stdin.\n"
                                "   No flags defaults to sorting strings.\n",
                                optopt);
                return EXIT_FAILURE;
        }
    }

    if (sort_integers == 1 && sort_doubles == 1)
    {
        fprintf(stderr, "Error: Too many flags specified.\n");
        return EXIT_FAILURE;
    }
    if (argc - optind > 1)
    {
        fprintf(stderr, "Error: Too many files specified.\n");
        return EXIT_FAILURE;
    }

    FILE *input;
    if (argc - optind == 1)
    {
        input = fopen(*(argv + optind), "r");
        if (!input)
        {
            fprintf(stderr, "Error: Cannot open '%s'. %s.\n", *(argv + optind), strerror(errno));
            return EXIT_FAILURE;
        }
    }
    else
    {
        input = stdin;
        printf("stdin");
    }

    char buf[MAX_STRLEN + 2];
    if (sort_integers == 1)
    {
        int array[MAX_ELEMENTS];
        int len = parse_integers(array, buf, input);
        quicksort((void *)array, len, sizeof(int), int_cmp);
        print_integers(array, len);
    }
    else if (sort_doubles == 1)
    {
        double array[MAX_ELEMENTS];
        int len = parse_doubles(array, buf, input);
        quicksort((void *)array, len, sizeof(double), dbl_cmp);
        print_doubles(array, len);
    }
    else
    {
        char *array[MAX_ELEMENTS];
        int len = parse_strings(array, buf, input);
        quicksort((void *)array, len, sizeof(char *), str_cmp);
        print_strings(array, len);
        free_string_array(array, len);
    }

    return EXIT_SUCCESS;
}