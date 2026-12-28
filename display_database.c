#include "inverted_search.h"

int display_database(Mainnode *head[])
{
    int index;
    Mainnode *mtemp;
    Subnode *stemp;

    for (index = 0; index < 26; index++)
    {
        mtemp = head[index];

        while (mtemp != NULL)
        {
            printf("\nWord: %s\n", mtemp->word);
            printf("File count: %d\n", mtemp->filecount);

            stemp = mtemp->sublink;

            while (stemp != NULL)
            {
                printf("In %s the word count: %d\n",
                       stemp->filename, stemp->word_count);

                stemp = stemp->link;
            }

            mtemp = mtemp->link;
        }
    }

    return SUCCESS;
}
