/*
Documentation:
Name : K. Bhavya
Project Name : MP3 Tag Reader and Editor
Description : MP3 tag reader is a software which will read and display MP3 (ID3) tag information from MP3 files.
              It allows the user to view and edit metadata such as-
              -Title
              -Artist
              -Album
              -Year
              -Genre
              -Comment
Date : 05-11-2025
sample I/O : 
./a.out -v sample.mp3
----------------------------------------------
MP3 Tag Reader and Editor for ID3v2
----------------------------------------------
Title   : Sunny Sunny - Yo Yo Honey Singh - [SongsPk.CC]
Artist  : Yo Yo Honey Singh - [SongsPk.CC]
Album   : Yaariyan
Year    : 2014
Genre   : Bollywood Music - [SongsPk.CC]
Comment : eng

./a.out -e -y 2014 sample.mp3
-------------Select Edit option--------------
---------Select Year change option-----------
                Year : 2014
---------Year changed successfully------------
*/
#include<stdio.h>
#include<string.h>
#include "mp3_tag_reader.h"

int main(int argc, char *argv[])
{
    //check for no arguments
    if(argc < 2)
    {
        //Displays welcome and usage message
        printf("-------------------------------------------------\n");
        printf("Welcome to MP3 Tag Reader and Editor\n");
        printf("-------------------------------------------------\n");
        printf("ERROR : INVALID ARGUMENTS!!!\n");
        printf("Use this for help : ./a.out --help\n");
        printf("Use this for view : ./a.out -v <filename.mp3>\n");
        printf("Use this for edit : ./a.out -e -t/-a/-A/-y/-m/-c <value> <filename>\n");
        printf("-------------------------------------------------\n\n");
        return 0;
    }

    //Display help menu
    if(strcmp(argv[1], "--help") == 0)
    {
        print_help();
    }
    //checks for invalid help option(--h or -h)
    else if ((strcmp(argv[1], "--h") == 0) || (strcmp(argv[1], "-h") == 0))
    {
        printf("------------------------------------------\n");
        printf("ERROR : INVALID OPTION!!!\n");
        printf("Use this for help : ./a.out --help\n");
        printf("-------------------------------------------\n");
        return 0;
    }

    //view option
    else if(strcmp(argv[1], "-v") == 0)
    {
        //checks for missing file name
        if(argc < 3)
        {
            printf("--------------------------------------------\n");
            printf("ERROR: MISSING FILE NAME FOR VIEW!!!\n");
            printf("Usage : ./a.out -v <filename.mp3>\n");
            printf("--------------------------------------------\n");
            return 0;
        }

        //opening file
        FILE *fptr = fopen(argv[2], "r");
        if(fptr == NULL)
        {
            //Display error if file cannot be opened
            printf("---------------------------------------------\n");
            printf("ERROR IN OPENING FILE!!!\n");
            printf("Please check if the file exists and try again\n");
            printf("---------------------------------------------\n");
            return 0;
        }
        fclose(fptr);
        view_tags(argv[2]);     //Function call to view tags
    }

    //Edit option
    else if(strcmp(argv[1], "-e") == 0)
    {
        //check for misisng arguments
        if(argc < 5)
        {
            printf("--------------SELECTED EDIT DETAILS-------------\n");
            printf("Please pass tag arguments which you want to edit\n");
            printf("e.g: ./a.out -e -t/-a/-A/-y/-m/-c <value> <filename>\n");
            return 0;
        }

        char *frame = NULL;        //To store frame ID

        //check user options to frame IDs
        if(strcmp(argv[2], "-t") == 0)
        {
            frame = "TIT2";       //Title
        }
        else if(strcmp(argv[2], "-a") == 0)
        {
            frame = "TPE1";      //Artist
        }
        else if(strcmp(argv[2], "-A") == 0)
        {
            frame = "TALB";      //Album
        }
        else if(strcmp(argv[2], "-y") == 0)
        {
            frame = "TYER";      //Year
        }
        else if(strcmp(argv[2], "-m") == 0)
        {
            frame = "TCON";      //Genre
        }
        else if(strcmp(argv[2], "-c") == 0)
        {
            frame = "COMM";      //Comment
        }
        else
        {
            printf("Invalid field\n");
            return 0;
        }

        edit_tag(argv[4], frame, argv[3]);    //Function call to edit tag
    }
    else
    {
        print_help();            //Function call to display help menu  
    }

    return 0;
}