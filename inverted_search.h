#ifndef INVERTED_SEARCH_H
#define INVERTED_SEARCH_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define SUCCESS 0
#define FAILURE -1

// Subnode structure
typedef struct subnode
{
    int word_count;
    char filename[50];
    struct subnode *link;

} Subnode;

// Mainnode structure
typedef struct mainnode
{
    char word[50];
    int filecount;
    Subnode *sublink;
    struct mainnode *link;

} Mainnode;

// Function prototypes
int create_database(Mainnode *head[], char *file_array[]);

int display_database(Mainnode *head[]);

int search_database(Mainnode *head[]);

int save_database(Mainnode *head[]);

int update_database(Mainnode *head[]);

#endif