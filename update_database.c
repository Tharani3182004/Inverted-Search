
#include "inverted_search.h"

int update_database(Mainnode *head[])
{
    FILE *fptr;
    char filename[50];
    char line[500];
    char *token;

    int index, filecount, wordcount;
    int i, len, count = 0;

    Mainnode *new_main, *mtemp;
    Subnode *new_sub, *stemp, *temp;

    printf("Enter the database filename: ");
    scanf("%49s", filename);

    // Check file extension
    len = strlen(filename);

    if (len < 4 || strcmp(filename + len - 4, ".txt") != 0)
    {
        printf("Invalid file extension\n");
        return FAILURE;
    }

    // Check whether database is empty
    for (i = 0; i < 26; i++)
    {
        if (head[i] != NULL)
        {
            printf("Database already exists\n");
            return FAILURE;
        }
    }

    // Open database file
    fptr = fopen(filename, "r");

    if (fptr == NULL)
    {
        printf("File opening failed\n");
        return FAILURE;
    }

    // Read each record
    while (fgets(line, sizeof(line), fptr) != NULL)
    {
        len = strlen(line);

        line[strcspn(line, "\r\n")] = '\0';
        len = strlen(line);

        // Check starting and ending #
        if (len < 3 || line[0] != '#' || line[len - 1] != '#')
        {
            goto invalid;
        }

        line[len - 1] = '\0';

        // Remove trailing semicolon
        if (line[len - 2] == ';')
        {
            line[len - 2] = '\0';
        }
        else
        {
            goto invalid;
        }

        // Read hash index
        token = strtok(line + 1, ";");

        if (token == NULL || *token == '\0')
        {
            goto invalid;
        }

        index = atoi(token);

        if (index < 0 || index >= 26)
        {
            goto invalid;
        }

        // Read word
        token = strtok(NULL, ";");

        if (token == NULL || strlen(token) == 0 || strlen(token) >= 50)
        {
            goto invalid;
        }

        new_main = malloc(sizeof(Mainnode));

        if (new_main == NULL)
        {
            goto invalid;
        }

        strcpy(new_main->word, token);

        // Validate hash index with word
        if (new_main->word[0] >= 'A' && new_main->word[0] <= 'Z')
        {
            if (index != new_main->word[0] - 'A')
            {
                free(new_main);
                goto invalid;
            }
        }
        else if (new_main->word[0] >= 'a' && new_main->word[0] <= 'z')
        {
            if (index != new_main->word[0] - 'a')
            {
                free(new_main);
                goto invalid;
            }
        }
        else
        {
            free(new_main);
            goto invalid;
        }

        // Check duplicate word
        mtemp = head[index];

        while (mtemp != NULL)
        {
            if (strcmp(mtemp->word, new_main->word) == 0)
            {
                free(new_main);
                goto invalid;
            }

            mtemp = mtemp->link;
        }

        // Read file count
        token = strtok(NULL, ";");

        if (token == NULL || *token == '\0')
        {
            free(new_main);
            goto invalid;
        }

        filecount = atoi(token);

        if (filecount <= 0)
        {
            free(new_main);
            goto invalid;
        }

        new_main->filecount = filecount;
        new_main->sublink = NULL;
        new_main->link = NULL;

        stemp = NULL;

        // Create Subnodes
        for (i = 0; i < filecount; i++)
        {
            token = strtok(NULL, ";");

            if (token == NULL || strlen(token) == 0 || strlen(token) >= 50)
            {
                goto invalid_main;
            }

            new_sub = malloc(sizeof(Subnode));

            if (new_sub == NULL)
            {
                goto invalid_main;
            }

            strcpy(new_sub->filename, token);

            // Check duplicate filename
            temp = new_main->sublink;

            while (temp != NULL)
            {
                if (strcmp(temp->filename, new_sub->filename) == 0)
                {
                    free(new_sub);
                    goto invalid_main;
                }

                temp = temp->link;
            }

            // Read word count
            token = strtok(NULL, ";");

            if (token == NULL || *token == '\0')
            {
                free(new_sub);
                goto invalid_main;
            }

            wordcount = atoi(token);

            if (wordcount <= 0)
            {
                free(new_sub);
                goto invalid_main;
            }

            new_sub->word_count = wordcount;
            new_sub->link = NULL;

            // Link Subnodes
            if (new_main->sublink == NULL)
            {
                new_main->sublink = new_sub;
                stemp = new_sub;
            }
            else
            {
                stemp->link = new_sub;
                stemp = new_sub;
            }
        }

        // Check extra fields
        if (strtok(NULL, ";") != NULL)
        {
            goto invalid_main;
        }

        // Insert Mainnode
        if (head[index] == NULL)
        {
            head[index] = new_main;
        }
        else
        {
            mtemp = head[index];

            while (mtemp->link != NULL)
            {
                mtemp = mtemp->link;
            }

            mtemp->link = new_main;
        }

        count++;
    }

    fclose(fptr);

    // Check empty file
    if (count == 0)
    {
        printf("Empty database file\n");
        return FAILURE;
    }

    return SUCCESS;

invalid_main:

    stemp = new_main->sublink;

    while (stemp != NULL)
    {
        temp = stemp;
        stemp = stemp->link;
        free(temp);
    }

    free(new_main);

invalid:

    printf("Invalid database file\n");
    fclose(fptr);

    return FAILURE;
}
