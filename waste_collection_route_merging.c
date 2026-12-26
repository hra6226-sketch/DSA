#include <stdio.h>
#include <stdlib.h>

struct Node {
    int distance;
    struct Node *next;
};

struct Node *createNode(int value)
{
    struct Node *newNode = (struct Node *)malloc(sizeof(struct Node));
    if (newNode == NULL) {
        printf("Memory allocation failed.\n");
        exit(1);
    }
    newNode->distance = value;
    newNode->next = NULL;
    return newNode;
}

void insertSortedInput(struct Node **head, int value)
{
    struct Node *newNode = createNode(value);

    if (*head == NULL) {
        *head = newNode;
        return;
    }

    struct Node *temp = *head;
    while (temp->next != NULL)
        temp = temp->next;

    temp->next = newNode;
}

struct Node *mergeSortedLists(struct Node *a, struct Node *b)
{
    struct Node dummy;
    struct Node *tail = &dummy;
    dummy.next = NULL;

    while (a != NULL && b != NULL) {
        if (a->distance <= b->distance) {
            tail->next = a;
            a = a->next;
        } else {
            tail->next = b;
            b = b->next;
        }
        tail = tail->next;
    }

    tail->next = (a != NULL) ? a : b;
    return dummy.next;
}

struct Node *reverseList(struct Node *head)
{
    struct Node *previous = NULL;
    struct Node *current = head;
    struct Node *nextNode;

    while (current != NULL) {
        nextNode = current->next;
        current->next = previous;
        previous = current;
        current = nextNode;
    }
    return previous;
}

void displayList(struct Node *head)
{
    while (head != NULL) {
        printf("%d", head->distance);
        if (head->next != NULL)
            printf(" -> ");
        head = head->next;
    }
    printf(" -> NULL\n");
}

void freeList(struct Node *head)
{
    while (head != NULL) {
        struct Node *temp = head;
        head = head->next;
        free(temp);
    }
}

int main(void)
{
    struct Node *wardA = NULL, *wardB = NULL, *merged, *reversed;
    int n, m, value;

    printf("WASTE COLLECTION ROUTE MERGING\n");

    printf("Enter number of stops in Ward A: ");
    if (scanf("%d", &n) != 1 || n < 0)
        return 1;
    printf("Enter %d distances in ascending order: ", n);
    for (int i = 0; i < n; i++) {
        if (scanf("%d", &value) != 1) {
            freeList(wardA);
            return 1;
        }
        insertSortedInput(&wardA, value);
    }

    printf("Enter number of stops in Ward B: ");
    if (scanf("%d", &m) != 1 || m < 0) {
        freeList(wardA);
        return 1;
    }
    printf("Enter %d distances in ascending order: ", m);
    for (int i = 0; i < m; i++) {
        if (scanf("%d", &value) != 1) {
            freeList(wardA);
            freeList(wardB);
            return 1;
        }
        insertSortedInput(&wardB, value);
    }

    printf("\nWard A route: ");
    displayList(wardA);
    printf("Ward B route: ");
    displayList(wardB);

    merged = mergeSortedLists(wardA, wardB);
    printf("\nMerged sorted route: ");
    displayList(merged);

    reversed = reverseList(merged);
    printf("Reversed route (return trip): ");
    displayList(reversed);

    freeList(reversed);
    return 0;
}
