
#include <stdio.h>

#define MAX 100

int heap[MAX];
int size = 0;

// Insert an element into the heap
void insert(int value)
{
    int i = ++size;

    while (i > 1 && value > heap[i / 2])
    {
        heap[i] = heap[i / 2];
        i = i / 2;
    }

    heap[i] = value;
}

// Delete the highest priority element
void delete()
{
    int i, child;
    int item, temp;

    if (size == 0)
    {
        printf("Priority Queue is Empty\n");
        return;
    }

    item = heap[1];
    temp = heap[size--];

    i = 1;

    while (i * 2 <= size)
    {
        child = i * 2;

        if (child < size && heap[child + 1] > heap[child])
            child++;

        if (temp >= heap[child])
            break;

        heap[i] = heap[child];
        i = child;
    }

    heap[i] = temp;

    printf("Deleted element: %d\n", item);
}

// Display the heap
void display()
{
    int i;

    if (size == 0)
    {
        printf("Priority Queue is Empty\n");
        return;
    }

    printf("Priority Queue: ");

    for (i = 1; i <= size; i++)
        printf("%d ", heap[i]);

    printf("\n");
}

// Main function
int main()
{
    int choice, value;

    while (1)
    {
        printf("\n1. Insert");
        printf("\n2. Delete");
        printf("\n3. Display");
        printf("\n4. Exit");

        printf("\nEnter your choice: ");
        scanf("%d", &choice);

        switch (choice)
        {
            case 1:
                printf("Enter value: ");
                scanf("%d", &value);
                insert(value);
                break;

            case 2:
                delete();
                break;

            case 3:
                display();
                break;

            case 4:
                return 0;

            default:
                printf("Invalid Choice\n");
        }
    }

    return 0;
}
