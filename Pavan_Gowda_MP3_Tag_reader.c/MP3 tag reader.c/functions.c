#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "functions.h"
#include "colors.h" //to implement user defined colored texts
// Convert 4 bytes to int
int bytes_to_int(unsigned char *bytes)
{
    return (bytes[0] << 21) | (bytes[1] << 14) | (bytes[2] << 7) | bytes[3];
}

// View function
void view(const char *filename)
{
    FILE *fp = fopen(filename, "rb");
    if (!fp)
    {
        perror("Error opening file");
        return;
    }

    // Check first 3 bytes for "ID3"
    char id[4] = {0};
    fread(id, 1, 3, fp);
    if (strcmp(id, "ID3") != 0)
    {
        printf("Not a valid MP3 with ID3v2 tag.\n");
        fclose(fp);
        return;
    }

    // Skip version(2), flags(1), size(4) = 7 bytes
    fseek(fp, 7, SEEK_CUR);

    // Print header once
    printf(YELLOW "\n|---------------------------------SELECTED VIEW DETAILS--------------------------------|\n\n" RESET);                     
    printf("|--------------------------------------------------------------------------------------|\n");
    printf("|------------------------------MP3 TAG READER AND EDITOR FOR ID3v2---------------------|\n");
    printf("|--------------------------------------------------------------------------------------|\n\n");

    // Loop through frames
    while (1)
    {
        char tag[5]; // 4 chars + null terminator
        unsigned char sizeBytes[4];
        unsigned char flags[2];

        if (fread(tag, 1, 4, fp) < 4)
            break; // EOF
        if (tag[0] == 0)
            break; // No more frames

        fread(sizeBytes, 1, 4, fp);
        fread(flags, 1, 2, fp);

        int size = bytes_to_int(sizeBytes);
        if (size <= 1)
            break; // invalid or empty frame

        // Text frames have an encoding byte
        unsigned char encoding;
        fread(&encoding, 1, 1, fp);
        size--;

        char *info = malloc(size + 1);
        fread(info, 1, size, fp);
        info[size] = '\0';

        if (strcmp(tag, "TIT2") == 0)
        {
            printf("| Title   : %s\n", info);
        }
        else if (strcmp(tag, "TPE1") == 0)
        {
            printf("| Artist  : %s\n", info);
        }
        else if (strcmp(tag, "TALB") == 0)
        {
            printf("| Album   : %s\n", info);
        }
        else if (strcmp(tag, "TYER") == 0)
        {
            printf("| Year    : %s\n", info);
        }
        else if (strcmp(tag, "TCON") == 0)
        {
            printf("| Genre   : %s\n", info);
        }
        else if (strcmp(tag, "TCOM") == 0)
        {
            printf("| Composer: %s\n", info);
        }
        else if (strcmp(tag, "COMM") == 0)
        {
            printf("| Comment : %s\n\n", info);
        }

        free(info);
    }

    fclose(fp);

    printf("--------------------------------------------------------------------------------------|\n");
    printf(GREEN"---------------------------DETAILS DISPLAYED SUCCESSFULLY-----------------------------|\n"RESET);
}

void int_to_bytes(int value, unsigned char *bytes)
{
    bytes[0] = (value >> 21) & 0x7F;
    bytes[1] = (value >> 14) & 0x7F;
    bytes[2] = (value >> 7) & 0x7F;
    bytes[3] = value & 0x7F;
}

// edit function
void edit(const char *filename, const char *frame, const char *new_value)
{
    char tempFile[] = "temp_edit.mp3";

    FILE *in = fopen(filename, "r");
    if (!in)
    {
        perror("Error opening input file");
        return;
    }

    FILE *out = fopen(tempFile, "w");
    if (!out)
    {
        perror("Error creating temp file");
        fclose(in);
        return;
    }

    // Copy ID3 header (10 bytes)
    unsigned char header[10];
    fread(header, 1, 10, in);
    fwrite(header, 1, 10, out);

    int frameEdited = 0;

    while (1)
    {
        char tag[5] = {0};
        unsigned char sizeBytes[4];
        unsigned char flags[2];

        if (fread(tag, 1, 4, in) < 4)
            break; // EOF
        if (tag[0] == 0)
            break; // Padding → stop

        fread(sizeBytes, 1, 4, in);
        fread(flags, 1, 2, in);

        int size = bytes_to_int(sizeBytes);
        if (size <= 0)
            break;

        if (strcmp(tag, frame) == 0 && !frameEdited)
        {
            printf("Editing frame: %s\n", tag);

            // Skip old frame data
            fseek(in, size, SEEK_CUR);

            // Write tag
            fwrite(tag, 1, 4, out);

            // Write new size
            int newSize = strlen(new_value) + 1; // encoding + string
            unsigned char newSizeBytes[4];
            int_to_bytes(newSize, newSizeBytes);
            fwrite(newSizeBytes, 1, 4, out);

            // Write old flags
            fwrite(flags, 1, 2, out);

            // Write encoding + new value
            unsigned char encoding = 0;
            fwrite(&encoding, 1, 1, out);
            fwrite(new_value, 1, strlen(new_value), out);

            // Copy rest of file till EOF
            int c;
            while ((c = fgetc(in)) != EOF)
            {
                fputc(c, out);
            }

            frameEdited = 1;
            break;
        }
        else
        {
            // Copy this frame unchanged
            unsigned char *buf = malloc(10 + size);
            if (!buf)
            {
                perror("Memory error");
                fclose(in);
                fclose(out);
                return;
            }
            memcpy(buf, tag, 4);
            memcpy(buf + 4, sizeBytes, 4);
            memcpy(buf + 8, flags, 2);
            fread(buf + 10, 1, size, in);
            fwrite(buf, 1, 10 + size, out);
            free(buf);
        }
    }

    fclose(in);
    fclose(out);

    // Replace old file with new one
    remove(filename);
    rename(tempFile, filename);

    if (frameEdited)
    {
        printf(GREEN "Changes saved successfully to %s\n" RESET, filename);
    }
    else
    {
        printf(RED "Frame %s not found in %s\n" RESET, frame, filename);
    }
}