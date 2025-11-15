/*
Name: Pavan Gowda A.Y
Date:20-09-2025
Project name:MP3 Tag reader
Batch:17A
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "functions.h"
#include "colors.h" //to implement user defined colored texts
int main(int argc, char *argv[])
{
    if (argc < 2)
    {
        printf(RED "Error: Useage should be : %s [-v <file.mp3> OR -e <TAG code u wanna edit> <file.mp3> <new_value> | -h]\n " RESET, argv[0]);
        return 1;
    }

    // HELP

if (strcmp(argv[1], "-h") == 0)
{
    printf(YELLOW "You have selected Help menu\n"RESET);
    printf("-------------------------------------------------------------------------------\n");
    printf("| Option | Usage                                      | Meaning               |\n");
    printf("-------------------------------------------------------------------------------\n");
    printf("| -v     | %-42s | View MP3 contents       |\n", "./a.out -v <file.mp3>");
    printf("| -e -t  | %-42s | Edit Song Title         |\n", "./a.out -e -t <file.mp3> <new_title>");
    printf("| -e -a  | %-42s | Edit Artist Name        |\n", "./a.out -e -a <file.mp3> <new_artist>");
    printf("| -e -A  | %-42s | Edit Album Name         |\n", "./a.out -e -A <file.mp3> <new_album>");
    printf("| -e -y  | %-42s | Edit Year               |\n", "./a.out -e -y <file.mp3> <new_year>");
    printf("| -e -m  | %-42s | Edit Genre/Content      |\n", "./a.out -e -m <file.mp3> <new_genre>");
    printf("| -e -c  | %-42s | Edit Comment            |\n", "./a.out -e -c <file.mp3> <new_comment>");
    printf("| -h     | %-42s | Show Help Menu          |\n", "./a.out -h");
    printf("-------------------------------------------------------------------------------\n");
    return 0;
}


    // VIEW MODE
    if (strcmp(argv[1], "-v") == 0)
    {
        if (argc < 3 || strcmp(argv[2], "sample.mp3") != 0)
        {
            printf(RED "Error: Useage should be : %s -v <file.mp3>\n" RESET, argv[0]);
            return 1;
        }

        const char *filename = argv[2];

        // Check file extension
        if (strlen(filename) < 4 || strcmp(filename + strlen(filename) - 4, ".mp3") != 0)
        {
            printf("Error: File must be an .mp3 file.\n");
            return 1;
        }

        printf(YELLOW "View mode selected.\n" RESET);
        view(filename);
        return 0;
    }

    // EDIT MODE
    if (strcmp(argv[1], "-e") == 0)
    {
        if (argc < 5)
        {
            printf(RED "Error: Useage should be :%s -e <TAG code u wanna edit> <filename.mp3> <new_value>\n" RESET, argv[0]);
            return 1;
        }

        const char *option = argv[2];
        const char *filename = argv[3];
        const char *new_value = argv[4];

        const char *frame = NULL;

        if (strcmp(option, "-t") == 0)
            frame = "TIT2"; // Title
        else if (strcmp(option, "-a") == 0)
            frame = "TPE1"; // Artist
        else if (strcmp(option, "-A") == 0)
            frame = "TALB"; // Album
        else if (strcmp(option, "-y") == 0)
            frame = "TYER"; // Year
        else if (strcmp(option, "-m") == 0)
            frame = "TCON"; // Genre
        else if (strcmp(option, "-c") == 0)
            frame = "COMM"; // Comment
        else
        {
            printf(RED "Invalid edit option.\n" RESET);
            return 1;
        }

        // Check file extension
        if (strlen(filename) < 4 || strcmp(filename + strlen(filename) - 4, ".mp3") != 0)
        {
            printf(RED "Error: File must be an .mp3 file.\n" RESET);
            return 1;
        }

        printf(YELLOW "Edit mode selected.\n" RESET);
        edit(filename, frame, new_value);
        return 0;
    }

    printf(RED "Invalid option. Use -h for help.\n" RESET);
    return 1;
}
