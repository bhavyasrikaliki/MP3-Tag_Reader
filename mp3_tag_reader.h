#ifndef MP3_TAG_READER_H
#define MP3_TAG_READER_H

//Function to print the help menu
void print_help();

//Function to view all tags
void view_tags(const char *filename);

//Function to edit the tags
void edit_tag(const char *filename, const char *frame, const char *newValue);

#endif
