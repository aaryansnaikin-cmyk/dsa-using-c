
#include <stdio.h>
#include <stdlib.h>

struct node
{
    int row, col, value;
    struct node *prev, *next;
};

struct node *head = NULL;

// Insert non-zero elements
void insert(int r, int c, int v)
{
    struct node *newnode, *temp;

    newnode = (struct node*)malloc(sizeof(struct node));

    newnode->row = r;
    newnode->col = c;
    newnode->value = v;

    newnode->prev = NULL;
    newnode->next = NULL;

    if(head == NULL)
    {
        head = newnode;
        return;
    }

    temp = head;

    while(temp->next != NULL)
        temp = temp->next;

    temp->next = newnode;
    newnode->prev = temp;
}

// Display complete matrix
void display(int rows, int cols)
{
    struct node *temp = head;
    int i, j;

    for(i = 0; i < rows; i++)
    {
        for(j = 0; j < cols; j++)
        {
            if(temp != NULL && temp->row == i && temp->col == j)
            {
                printf("%d ", temp->value);
                temp = temp->next;
            }
            else
            {
                printf("0 ");
            }
        }
        printf("\n");
    }
}

int main()
{
    int a[10][10];
    int rows, cols, i, j;

    printf("Enter number of rows and columns: ");
    scanf("%d%d", &rows, &cols);

    printf("Enter matrix elements:\n");

    for(i = 0; i < rows; i++)
    {
        for(j = 0; j < cols; j++)
        {
            scanf("%d", &a[i][j]);

            if(a[i][j] != 0)
                insert(i, j, a[i][j]);
        }
    }

    printf("\nSparse Matrix:\n");
    display(rows, cols);

    return 0;
}
