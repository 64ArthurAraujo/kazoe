#include <stdio.h>
#include <string.h>
#include <locale.h>

#define MAX_CHAR_BYTES 4

typedef struct
{
    char character[MAX_CHAR_BYTES + 1];
    int frequency;
} char_entry;

int file_size(FILE *file)
{
    fseek(file, 0, SEEK_END);
    int size = ftell(file);
    rewind(file);
    return size;
}

int utf8_byte_count(unsigned char byte)
{
    if (byte < 0x80) return 1;
    if (byte < 0xE0) return 2;
    if (byte < 0xF0) return 3;
    return 4;
}

int read_utf8_char(FILE *file, char out[MAX_CHAR_BYTES + 1])
{
    int first = fgetc(file);
    if (first == EOF) return 0;

    int len = utf8_byte_count((unsigned char)first);
    out[0] = (char)first;

    for (int i = 1; i < len; i++)
    {
        int b = fgetc(file);
        if (b == EOF) break;
        out[i] = (char)b;
    }
    out[len] = '\0';
    return len;
}

void print_entries(char_entry entries[], int entries_size)
{
    for (int i = 0; i < entries_size; i++)
    {
        printf("%s: %i\n", entries[i].character, entries[i].frequency);
    }
}

/**
 * Checks if the character is already present in entries, if it is it returns the index if not returns -1
 */
int char_already_present(char_entry entries[], int entries_size, char *character)
{
    for (int i = 0; i < entries_size; i++)
    {
        if (strcmp(entries[i].character, character) == 0)
            return i;
    }
    return -1;
}

int main(int argc, char *argv[])
{
    setlocale(LC_ALL, "");

    if (argc == 1)
    {
        printf("Usage: kazoe [file]\n");
        return 1;
    }

    FILE *file = fopen(argv[argc - 1], "rb");

    if (file == NULL)
    {
        printf("Error: could not open file '%s'\n", argv[argc - 1]);
        return 1;
    }

    unsigned char bom[3];
    if (fread(bom, 1, 3, file) == 3)
    {
        if (!(bom[0] == 0xEF && bom[1] == 0xBB && bom[2] == 0xBF))
            rewind(file);
    }

    int size = file_size(file);
    char_entry entries[size];
    int entries_size = 0;

    char current[MAX_CHAR_BYTES + 1];

    while (read_utf8_char(file, current))
    {
        int idx = char_already_present(entries, entries_size, current);
        if (idx == -1)
        {
            strcpy(entries[entries_size].character, current);
            entries[entries_size].frequency = 1;
            entries_size++;
        }
        else
        {
            entries[idx].frequency += 1;
        }
    }

    fclose(file);

    print_entries(entries, entries_size);

    return 0;
}