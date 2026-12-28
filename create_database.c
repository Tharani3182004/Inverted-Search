#include "inverted_search.h"

int create_database(Mainnode *head[], char *file_array[])
{
    FILE *fptr;
    char word[50];
    int index, i = 0;

    Mainnode *mtemp, *prev;
    Subnode *stemp, *sprev;

    while (file_array[i] != NULL)
    {
        fptr = fopen(file_array[i], "r");

        if (fptr == NULL)
        {
            printf("File opening failed: %s\n", file_array[i]);
            return FAILURE;
        }

        while (fscanf(fptr, "%49s", word) != EOF)
        {
            // Find hash index
            if (word[0] >= 'A' && word[0] <= 'Z')
            {
                index = word[0] - 'A';
            }
            else if (word[0] >= 'a' && word[0] <= 'z')
            {
                index = word[0] - 'a';
            }
            else
            {
                continue;
            }

            // Case 1: Hash index is empty
            if (head[index] == NULL)
            {
                Mainnode *new_main = malloc(sizeof(Mainnode));
                Subnode *new_sub = malloc(sizeof(Subnode));

                if (new_main == NULL || new_sub == NULL)
                {
                    free(new_main);
                    free(new_sub);
                    fclose(fptr);
                    return FAILURE;
                }

                strcpy(new_main->word, word);
                new_main->filecount = 1;
                new_main->sublink = new_sub;
                new_main->link = NULL;

                new_sub->word_count = 1;
                snprintf(new_sub->filename, 50, "%s", file_array[i]);
                new_sub->link = NULL;

                head[index] = new_main;
            }
            else
            {
                // Case 2: Hash index contains an address
                mtemp = head[index];
                prev = NULL;

                // Search for the word in Mainnode list
                while (mtemp != NULL)
                {
                    if (strcmp(mtemp->word, word) == 0)
                    {
                        break;
                    }

                    prev = mtemp;
                    mtemp = mtemp->link;
                }

                // Case 2A: Word is not present
                if (mtemp == NULL)
                {
                    Mainnode *new_main = malloc(sizeof(Mainnode));
                    Subnode *new_sub = malloc(sizeof(Subnode));

                    if (new_main == NULL || new_sub == NULL)
                    {
                        free(new_main);
                        free(new_sub);
                        fclose(fptr);
                        return FAILURE;
                    }

                    strcpy(new_main->word, word);
                    new_main->filecount = 1;
                    new_main->sublink = new_sub;
                    new_main->link = NULL;

                    new_sub->word_count = 1;
                    snprintf(new_sub->filename, 50, "%s", file_array[i]);
                    new_sub->link = NULL;

                    // Insert Mainnode at the end
                    prev->link = new_main;
                }
                else
                {
                    // Case 2B: Word is already present
                    stemp = mtemp->sublink;
                    sprev = NULL;

                    // Search for the filename
                    while (stemp != NULL)
                    {
                        if (strcmp(stemp->filename, file_array[i]) == 0)
                        {
                            break;
                        }

                        sprev = stemp;
                        stemp = stemp->link;
                    }

                    // Same word and same filename
                    if (stemp != NULL)
                    {
                        stemp->word_count++;
                    }
                    else
                    {
                        // Same word but different filename
                        Subnode *new_sub = malloc(sizeof(Subnode));

                        if (new_sub == NULL)
                        {
                            fclose(fptr);
                            return FAILURE;
                        }

                        new_sub->word_count = 1;
                        snprintf(new_sub->filename, 50, "%s", file_array[i]);
                        new_sub->link = NULL;

                        // Insert Subnode at the end
                        sprev->link = new_sub;

                        mtemp->filecount++;
                    }
                }
            }
        }

        fclose(fptr);
        i++;
    }

    return SUCCESS;
}
