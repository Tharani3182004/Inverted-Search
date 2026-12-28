
#include "inverted_search.h"

int search_database(Mainnode *head[])
{
    char word[50];
    int index;

    Mainnode *mtemp;
    Subnode *stemp;

    fprintf(stdout, "Enter the word to search: ");
    scanf("%49s", word);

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
        fprintf(stdout, "Invalid word\n");
        return FAILURE;
    }

    // Check the particular index
    mtemp = head[index];

    while (mtemp != NULL)
    {
        if (strcmp(mtemp->word, word) == 0)
        {
            fprintf(stdout,"\n");
            fprintf(stdout, "Word %s is present in %d files\n",
                    mtemp->word, mtemp->filecount);

            stemp = mtemp->sublink;

            while (stemp != NULL)
            {
                fprintf(stdout, "In %s %d time(s)\n",
                        stemp->filename, stemp->word_count);

                stemp = stemp->link;
            }

            return SUCCESS;
        }

        mtemp = mtemp->link;
    }

    fprintf(stdout, "Word not found\n");

    return FAILURE;
}
