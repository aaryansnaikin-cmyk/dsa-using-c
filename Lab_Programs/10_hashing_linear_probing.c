
#include <stdio.h>
#define SIZE 10

int hashTable[SIZE];
int status[SIZE] = {0};

// Insertion
void insert(int key)
{
    int index = key % SIZE;

    for (int i = 0; i < SIZE; i++)
    {
        int pos = (index + i) % SIZE;

        if (status[pos] == 0 || status[pos] == 2)
        {
            hashTable[pos] = key;
            status[pos] = 1;
            printf("Inserted successfully\n");
            return;
        }
    }

    printf("Hash Table is Full\n");
}

// Deletion
void deleteKey(int key)
{
    int index = key % SIZE;

    for (int i = 0; i < SIZE; i++)
    {
        int pos = (index + i) % SIZE;

        if (status[pos] == 0)
            break;

        if (status[pos] == 1 && hashTable[pos] == key)
        {
            status[pos] = 2;
            printf("Deleted successfully\n");
            return;
        }
    }

    printf("Key not found\n");
}

// Searching
void search(int key)
{
    int index = key % SIZE;

    for (int i = 0; i < SIZE; i++)
    {
        int pos = (index + i) % SIZE;

        if (status[pos] == 0)
            break;

        if (status[pos] == 1 && hashTable[pos] == key)
        {
            printf("Key found at index %d\n", pos);
            return;
        }
    }

    printf("Key not found\n");
}

// Display
void display()
{
    printf("\nHash Table:\n");

    for (int i = 0; i < SIZE; i++)
    {
        printf("%d : ", i);

        if (status[i] == 1)
            printf("%d\n", hashTable[i]);
        else if (status[i] == 2)
            printf("Deleted\n");
        else
            printf("Empty\n");
    }
}

// Main Function
int main()
{
    int choice, key;

    while (1)
    {
        printf("\n1. Insert");
        printf("\n2. Delete");
        printf("\n3. Search");
        printf("\n4. Display");
        printf("\n5. Exit");

        printf("\nEnter your choice: ");
        scanf("%d", &choice);

        switch (choice)
        {
            case 1:
                printf("Enter key: ");
                scanf("%d", &key);
                insert(key);
                break;

            case 2:
                printf("Enter key: ");
                scanf("%d", &key);
                deleteKey(key);
                break;

            case 3:
                printf("Enter key: ");
                scanf("%d", &key);
                search(key);
                break;

            case 4:
                display();
                break;

            case 5:
                return 0;

            default:
                printf("Invalid choice\n");
        }
    }

    return 0;
}
