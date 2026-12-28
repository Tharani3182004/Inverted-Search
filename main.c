
#include "inverted_search.h"

int main(int argc, char *argv[])
{
    Mainnode *head[26] = {NULL};

    int choice;
    int update_flag = 0;
    int create_flag = 0;

    char *file_array[argc];

    for (int i = 1; i < argc; i++)
    {
        file_array[i - 1] = argv[i];
    }

    file_array[argc - 1] = NULL;\

    printf("NOTE: If backup database exists, ");
    printf("select Update Database first.\n");
    printf("Then select Create Database.\n");
    printf("If no backup exists, directly select Create Database.\n\n");

    while (1)
    {
        printf("\n------ INVERTED SEARCH ------\n");
        printf("1. Create Database\n");
        printf("2. Display Database\n");
        printf("3. Search Database\n");
        printf("4. Update Database\n");
        printf("5. Save Database\n");
        printf("6. Exit\n");

        printf("\nEnter your choice: ");
        scanf("%d", &choice);

        switch (choice)
        {
            case 1:
            {
                if (create_flag == 0)
                {
                    if (create_database(head, file_array) == SUCCESS)
                    {
                        printf("Database created successfully\n");
                        create_flag = 1;
                    }
                    else
                    {
                        printf("Database creation failed\n");
                    }
                }
                else
                {
                    printf("Create Database is not allowed\n");
                }
                break;
            }

            case 2:
            {
                if (display_database(head) == SUCCESS)
                {
                    printf("Database displayed successfully\n");
                }
                else
                {
                    printf("Display failed\n");
                }
                break;
            }

            case 3:
            {
                if (search_database(head) == SUCCESS)
                {
                    printf("Word found successfully\n");
                }
                else
                {
                    printf("Word not found\n");
                }
                break;
            }

            case 4:
            {
                if (update_flag == 0 && create_flag == 0)
                {
                    if (update_database(head) == SUCCESS)
                    {
                        printf("Database restored successfully\n");
                        update_flag = 1;
                    }
                    else
                    {
                        printf("Database restore failed\n");
                    }
                }
                else
                {
                    printf("Update Database is not allowed\n");
                }
                break;
            }

            case 5:
            {
                if (save_database(head) == SUCCESS)
                {
                    printf("Database saved successfully\n");
                }
                else
                {
                    printf("Database saving failed\n");
                }
                break;
            }

            case 6:
            {
                return SUCCESS;
            }

            default:
            {
                printf("Invalid choice\n");
                break;
            }
        }
    }

    return SUCCESS;
}
