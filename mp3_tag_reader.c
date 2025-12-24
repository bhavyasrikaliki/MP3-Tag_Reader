#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include "mp3_tag_reader.h"

#define FRAME_HEADER 10          //Each frame header is 10 bytes

//Function to display help menu
void print_help()
{
    printf("Usage:\n");
    printf("./a.out --help                          : Help menu\n");
    printf("./a.out -v <filename.mp3>               : View all tags\n");
    printf("./a.out -e -t <title> <filename>        : Edit title\n");
    printf("./a.out -e -a <artist> <filename>       : Edit artist\n");
    printf("./a.out -e -A <album> <filename>        : Edit album\n");
    printf("./a.out -e -y <year> <filename>         : Edit year\n");
    printf("./a.out -e -m <genre> <filename>        : Edit genre\n");
    printf("./a.out -e -c <composer> <filename>     : Edit composer\n");
} 

//Funcion to get total tag size
unsigned int getSize(unsigned char bytes[4])
{
    return ((bytes[0] & 0x7F) << 21) |
           ((bytes[1] & 0x7F) << 14) |
           ((bytes[2] & 0x7F) << 7) |
           (bytes[3] & 0x7F);
}

//Function to get normal 4 byte integer size
unsigned int getNormalSize(unsigned char bytes[4])
{
    return (bytes[0] << 24) | (bytes[1] << 16) | (bytes[2] << 8) | bytes[3];
}

//Function to view tags
void view_tags(const char *filename)
{
    FILE *fp = fopen(filename, "rb");
    if (!fp)
    {
        printf("Error opening file!!!\n");
        return;
    }

    char header[3];
    fread(header, 1, 3, fp);      //Read ID3 header

    //check if file contains ID3 tag
    if (strncmp(header, "ID3", 3) != 0)
    {
        printf("No ID3v2 tag found.\n");
        fclose(fp);
        return;
    }

    unsigned char ver[2], flag, sizeBytes[4];
    fread(ver, 1, 2, fp);            //Read version bytes
    fread(&flag, 1, 1, fp);          //Read flag bytes
    fread(sizeBytes, 1, 4, fp);      //Read size bytes
    unsigned int tagSize = getSize(sizeBytes);
    
    printf("----------------------------------------------\n");
    printf("MP3 Tag Reader and Editor for ID3v2\n");
    printf("----------------------------------------------\n");
    
    unsigned int bytesRead = 10;
    //loop through all frames
    while (bytesRead < tagSize)
    {
        char frameID[5] = {0};
        unsigned char frameSizeBytes[4];
        unsigned char frameFlags[2];

        fread(frameID, 1, 4, fp);
        fread(frameSizeBytes, 1, 4, fp);
        fread(frameFlags, 1, 2, fp);

        bytesRead += FRAME_HEADER;
        unsigned int frameSize = getNormalSize(frameSizeBytes);

        if (frameID[0] == 0)        //stop if no frame found
        {
            break;
        }

        char *frameData = malloc(frameSize + 1);
        fread(frameData, 1, frameSize, fp);
        bytesRead += frameSize;

        frameData[frameSize] = '\0';

        //Display tags based on frame ID
        if (strncmp(frameID, "TIT2", 4) == 0)
        {
            printf("Title   : %s\n", frameData + 1);
        }
        else if (strncmp(frameID, "TPE1", 4) == 0)
        {
            printf("Artist  : %s\n", frameData + 1);
        }
        else if (strncmp(frameID, "TALB", 4) == 0)
        {
            printf("Album   : %s\n", frameData + 1);
        }
        else if (strncmp(frameID, "TYER", 4) == 0)
        {
            printf("Year    : %s\n", frameData + 1);
        }
        else if (strncmp(frameID, "TCON", 4) == 0)
        {
            printf("Genre   : %s\n", frameData + 1);
        }
        else if (strncmp(frameID, "COMM", 4) == 0)
        {
            printf("Comment : %s\n", frameData + 1);
        }

        free(frameData);
    }

    fclose(fp);
}

//Function to edit tag
void edit_tag(const char *filename, const char *frame, const char *new_value)
{
    FILE *src = fopen(filename, "rb");
    if (src == NULL)
    {
        printf("-------------------------------------------------\n");
        printf("ERROR : Unable to open file '%s'\n", filename);
        printf("Please check if the file exists and try again.\n");
        printf("-------------------------------------------------\n\n");
        return;
    }

    FILE *temp = fopen("temp.mp3", "wb");      //create a temp file
    if (temp == NULL)
    {
        printf("-------------------------------------------------\n");
        printf("ERROR : Unable to create temporary file!\n");
        printf("-------------------------------------------------\n\n");
        fclose(src);
        return;
    }

    // Display format
    printf("-------------Select Edit option--------------\n");

    if (strcmp(frame, "TIT2") == 0)
    {
        printf("---------Select Title change option-----------\n");
    }
    else if (strcmp(frame, "TPE1") == 0)
    {
        printf("---------Select Artist change option-----------\n");
    }
    else if (strcmp(frame, "TALB") == 0)
    {
        printf("---------Select Album change option-----------\n");
    }
    else if (strcmp(frame, "TYER") == 0)
    {
        printf("---------Select Year change option-----------\n");
    }
    else if (strcmp(frame, "TCON") == 0)
    {
        printf("---------Select Genre change option-----------\n");
    }
    else if (strcmp(frame, "TCOM") == 0)
    {
        printf("---------Select Composer change option-----------\n");
    }

    printf("                ");
    if (strcmp(frame, "TYER") == 0)
    {
        printf("Year : %s\n", new_value);
    }
    else if (strcmp(frame, "TIT2") == 0)
    {
        printf("Title : %s\n", new_value);
    }
    else if (strcmp(frame, "TPE1") == 0)
    {
        printf("Artist : %s\n", new_value);
    }
    else if (strcmp(frame, "TALB") == 0)
    {
        printf("Album : %s\n", new_value);
    }
    else if (strcmp(frame, "TCON") == 0)
    {
        printf("Genre : %s\n", new_value);
    }
    else if (strcmp(frame, "TCOM") == 0)
    {
        printf("Composer : %s\n", new_value);
    }

    // Copy firat 10 byte ID3 header
    unsigned char buffer[10];
    fread(buffer, 1, 10, src);
    fwrite(buffer, 1, 10, temp);

    unsigned int tagSize = getSize(&buffer[6]);
    unsigned int bytesRead = 10;
    int frameFound = 0;

    //loop through all frames in file
    while (bytesRead < tagSize)
    {
        char frameID[5] = {0};
        unsigned char sizeBytes[4];
        unsigned char flags[2];
        fread(frameID, 1, 4, src);
        fread(sizeBytes, 1, 4, src);
        fread(flags, 1, 2, src);

        unsigned int frameSize = getNormalSize(sizeBytes);
        bytesRead += 10;

        char *frameData = malloc(frameSize);
        fread(frameData, 1, frameSize, src);
        bytesRead += frameSize;

        //check for matching frame to edit
        if (strncmp(frameID, frame, 4) == 0)
        {
            frameFound = 1;
            unsigned int newSize = strlen(new_value) + 1;
            unsigned char newSizeBytes[4] = {
                (newSize >> 24) & 0xFF,
                (newSize >> 16) & 0xFF,
                (newSize >> 8) & 0xFF,
                newSize & 0xFF};

            //write updated frame
            fwrite(frameID, 1, 4, temp);
            fwrite(newSizeBytes, 1, 4, temp);
            fwrite(flags, 1, 2, temp);
            fputc(0, temp);
            fwrite(new_value, 1, strlen(new_value), temp);
        }
        else
        {
            //write unchanged frame
            fwrite(frameID, 1, 4, temp);
            fwrite(sizeBytes, 1, 4, temp);
            fwrite(flags, 1, 2, temp);
            fwrite(frameData, 1, frameSize, temp);
        }

        free(frameData);
    }

    //copy remaining bytes
    int ch;
    while ((ch = fgetc(src)) != EOF)
    {
        fputc(ch, temp);
    }
    fclose(src);
    fclose(temp);

    //Rename temp file if tag edited successfully
    if (frameFound)
    {
        remove(filename);
        rename("temp.mp3", filename);
        printf("---------%s changed successfully------------\n",
               (strcmp(frame, "TYER") == 0) ? "Year" :
               (strcmp(frame, "TIT2") == 0) ? "Title" :
               (strcmp(frame, "TPE1") == 0) ? "Artist" :
               (strcmp(frame, "TALB") == 0) ? "Album" :
               (strcmp(frame, "TCON") == 0) ? "Genre" :
               (strcmp(frame, "TCOM") == 0) ? "Composer" : "Tag");
    }
    else
    {
        printf("-------------------------------------------------\n");
        printf("ERROR : Frame '%s' not found in file.\n", frame);
        printf("-------------------------------------------------\n\n");
        remove("temp.mp3");
    }
}
