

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
void write_valid_number(const char *number)
{
    pthread_mutex_lock(&file_mutex);
    fprintf(output_file, "%s\n", number);
    pthread_mutex_unlock(&file_mutex);
}

/* Thread function: reads one input file and writes its valid numbers */
void *process_file(void *arg)
{
    const char *filename = (const char *)arg;
    char line[MAX_LINE_LENGTH];
    FILE *input = fopen(filename, "r");

    if (input == NULL)
    {
        fprintf(stderr, "Error: cannot open %s\n", filename);
        return NULL;
    }

    while (fgets(line, MAX_LINE_LENGTH, input) != NULL)
    {
        remove_newline(line);

        if (is_valid_phone(line))
        {
            write_valid_number(line);
        }
    }

    fclose(input);
    return NULL;
}

int main(void)
{
    pthread_t thread1, thread2;

    output_file = fopen("valid_phones.txt", "w");
    if (output_file == NULL)
    {
        fprintf(stderr, "Error: cannot open valid_phones.txt\n");
        return 1;
    }

    pthread_mutex_init(&file_mutex, NULL);

    if (pthread_create(&thread1, NULL, process_file, (void *)"phone1.txt") != 0 ||
        pthread_create(&thread2, NULL, process_file, (void *)"phone2.txt") != 0)
    {
        fprintf(stderr, "Error: could not create threads\n");
        fclose(output_file);
        return 1;
    }

    pthread_join(thread1, NULL);
    pthread_join(thread2, NULL);

    pthread_mutex_destroy(&file_mutex);
    fclose(output_file);

    printf("Done. Valid numbers written to valid_phones.txt\n");
    return 0;
}
