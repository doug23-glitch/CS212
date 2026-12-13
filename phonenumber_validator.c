
#include <stdio.h>
#include <string.h>
#include <pthread.h>

#define MAX_LINE_LENGTH 100

/* Shared by both threads: the output file and the mutex that protects it */
FILE *output_file;
pthread_mutex_t file_mutex;

/* Returns 1 if the character is '0' to '9', otherwise 0 */
int is_digit_char(char c)
{
    return (c >= '0' && c <= '9');
}

/* Removes the newline (and carriage return) at the end of a line */
void remove_newline(char *line)
{
    int length = strlen(line);

    while (length > 0 && (line[length - 1] == '\n' || line[length - 1] == '\r'))
    {
        line[length - 1] = '\0';
        length--;
    }
}

/*
 * Checks if a phone number is valid.
 * Valid formats: XXXXXXXXXX  (10 digits)
 *                XXX-XXX-XXXX (12 characters, hyphens at index 3 and 7)
 * Returns 1 if valid, 0 if invalid.
 */
int is_valid_phone(const char *number)
{
    int length = strlen(number);
    int i;

    /* Format 1: exactly 10 characters, all digits */
    if (length == 10)
    {
        for (i = 0; i < 10; i++)
        {
            if (!is_digit_char(number[i]))
            {
                return 0;
            }
        }
        return 1;
    }

    /* Format 2: exactly 12 characters, hyphens at positions 3 and 7 */
    if (length == 12)
    {
        for (i = 0; i < 12; i++)
        {
            if (i == 3 || i == 7)
            {
                if (number[i] != '-')
                {
                    return 0;
                }
            }
            else if (!is_digit_char(number[i]))
            {
                return 0;
            }
        }
        return 1;
    }

    /* Any other length is invalid */
    return 0;
}

/* Writes one valid number to the output file, protected by the mutex */
void write_valid_number(const
