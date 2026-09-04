#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int data;
    struct Node* next;
} Node;

typedef struct {
    Node* head;
} LinkedList;

void append(LinkedList* list, int data) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->data = data;
    newNode->next = NULL;

    if (list->head == NULL) {
        list->head = newNode;
    } else {
        Node* temp = list->head;
        while (temp->next != NULL) {
            temp = temp->next;
        }
        temp->next = newNode;
    }
}

void printList(LinkedList* list) {
    Node* temp = list->head;
    while (temp != NULL) {
        printf("%d ", temp->data);
        temp = temp->next;
    }
    printf("\n");
}

void swapNodes(LinkedList* list, int x, int y) {
    if (x == y) return;

    Node *prevX = NULL, *currX = list->head;
    while (currX && currX->data != x) {
        prevX = currX;
        currX = currX->next;
    }

    Node *prevY = NULL, *currY = list->head;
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

int main() {
    srand(time(0));
    LinkedList list;
    list.head = NULL;

    for (int i = 0; i < 10; i++) {
        append(&list, rand() % 100);
    }

    printf("Original List: ");
    printList(&list);

    int x = rand() % 100, y = rand() % 100;
    swapNodes(&list, x, y);

    printf("List after swapping %d and %d: ", x, y);
    printList(&list);

    return 0;
}