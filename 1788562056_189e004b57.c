#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

typedef struct {
    int data;
    struct Node* next;
} Node;

typedef struct {
    Node* head;
} LinkedList;

void initList(LinkedList* list) {
    list->head = NULL;
}

void insertNode(LinkedList* list, int value) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->data = value;
    newNode->next = list->head;
    list->head = newNode;
}

void swapNodes(LinkedList* list, int x, int y) {
    if (x == y) return;

    Node* prevX = NULL, *currX = list->head;
    while (currX && currX->data != x) {
        prevX = currX;
        currX = currX->next;
    }

    Node* prevY = NULL, *currY = list->head;
    while (currY && currY->data != y) {
        prevY = currY;
        currY = currY->next;
    }

    if (currX == NULL || currY == NULL) return;

    if (prevX != NULL) prevX->next = currY;
    else list->head = currY;

    if (prevY != NULL) prevY->next = currX;
    else list->head = currX;

    Node* temp = currX->next;
    currX->next = currY->next;
    currY->next = temp;
}

void printList(LinkedList* list) {
    Node* temp = list->head;
    while (temp) {
        printf("%d ", temp->data);
        temp = temp->next;
    }
    printf("\n");
}

int main() {
    srand(time(0));

    LinkedList list;
    initList(&list);

    for (int i = 0; i < ARRAY_SIZE; i++) {
        insertNode(&list, rand() % 100);
    }

    printf("Original list: ");
    printList(&list);

    int x = rand() % ARRAY_SIZE;
    int y = rand() % ARRAY_SIZE;
    swapNodes(&list, x, y);

    printf("List after swapping %d and %d: ", x, y);
    printList(&list);

    return 0;
}