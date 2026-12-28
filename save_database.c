
#include "inverted_search.h"

int save_database(Mainnode *head[])
{
    FILE *fptr;
    char filename[50];
    int len, index;

    Mainnode *mtemp;
    Subnode *stemp;

    printf("Enter the filename: ");
    scanf("%49s", filename);

    len = strlen(filename);

    // Check .txt extension
    if (len < 4 || strcmp(filename + len - 4, ".txt") != 0)
    {
        printf("Invalid file extension\n");
        return FAILURE;
    }

    fptr = fopen(filename, "w");

    if (fptr == NULL)
    {
        printf("File opening failed\n");
        return FAILURE;
    }

    for (index = 0; index < 26; index++)
    {
        mtemp = head[index];

        while (mtemp != NULL)
        {
            fprintf(fptr, "#%d;%s;%d;",
                    index, mtemp->word, mtemp->filecount);

            stemp = mtemp->sublink;

            while (stemp != NULL)
            {
                fprintf(fptr, "%s;%d;",
                        stemp->filename, stemp->word_count);

                stemp = stemp->link;
            }

            fprintf(fptr, "#\n");

            mtemp = mtemp->link;
        }
    }

    fclose(fptr);

    return SUCCESS;
}
