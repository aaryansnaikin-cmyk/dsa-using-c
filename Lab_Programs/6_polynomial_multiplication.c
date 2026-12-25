
#include <stdio.h>
#include <stdlib.h>

struct Node
{
    int coeff;
    int exp;
    struct Node *next;
};

// Create a new node
struct Node* createNode(int coeff, int exp)
{
    struct Node *newNode;

    newNode = (struct Node*)malloc(sizeof(struct Node));

    newNode->coeff = coeff;
    newNode->exp = exp;
    newNode->next = NULL;

    return newNode;
}

// Insert a term into the polynomial
void insert(struct Node **head, int coeff, int exp)
{
    struct Node *newNode = createNode(coeff, exp);
    struct Node *temp;

    if (coeff == 0)
        return;

    if (*head == NULL)
    {
        *head = newNode;
        return;
    }

    temp = *head;

    while (temp->next != NULL)
        temp = temp->next;

    temp->next = newNode;
}

// Display polynomial
void display(struct Node *head)
{
    while (head != NULL)
    {
        printf("%dx^%d", head->coeff, head->exp);

        head = head->next;

        if (head != NULL)
            printf(" + ");
    }

    printf("\n");
}

// Multiply two polynomials
struct Node* multiply(struct Node *p1, struct Node *p2)
{
    struct Node *result = NULL;
    struct Node *temp;
    struct Node *prev;
    struct Node *newNode;

    while (p1 != NULL)
    {
        temp = p2;

        while (temp != NULL)
        {
            int coeff = p1->coeff * temp->coeff;
            int exp = p1->exp + temp->exp;

            newNode = result;

            while (newNode != NULL && newNode->exp != exp)
                newNode = newNode->next;

            if (newNode != NULL)
            {
                newNode->coeff += coeff;
            }
            else
            {
                newNode = createNode(coeff, exp);

                if (result == NULL || result->exp < exp)
                {
                    newNode->next = result;
                    result = newNode;
                }
                else
                {
                    prev = result;

                    while (prev->next != NULL &&
                           prev->next->exp > exp)
                    {
                        prev = prev->next;
                    }

                    newNode->next = prev->next;
                    prev->next = newNode;
                }
            }

            temp = temp->next;
        }

        p1 = p1->next;
    }

    return result;
}

// Main function
int main()
{
    struct Node *p1 = NULL;
    struct Node *p2 = NULL;
    struct Node *result = NULL;

    int n, coeff, exp, i;

    printf("Enter number of terms in first polynomial: ");
    scanf("%d", &n);

    printf("Enter coefficient and exponent:\n");

    for (i = 0; i < n; i++)
    {
        scanf("%d%d", &coeff, &exp);
        insert(&p1, coeff, exp);
    }

    printf("Enter number of terms in second polynomial: ");
    scanf("%d", &n);

    printf("Enter coefficient and exponent:\n");

    for (i = 0; i < n; i++)
    {
        scanf("%d%d", &coeff, &exp);
        insert(&p2, coeff, exp);
    }

    printf("\nFirst Polynomial: ");
    display(p1);

    printf("Second Polynomial: ");
    display(p2);

    result = multiply(p1, p2);

    printf("Resultant Polynomial: ");
    display(result);

    return 0;
}
