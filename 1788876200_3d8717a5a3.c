#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

typedef struct {
    int value;
} Element;

typedef struct Node {
    Element data;
    struct Node* next;
} Node;

Node* createNode(Element data) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->data = data;
    newNode->next = NULL;
    return newNode;
}

void insertAtEnd(Node** head, Element data) {
    Node* newNode = createNode(data);
    if (*head == NULL) {
        *head = newNode;
    } else {
        Node* temp = *head;
        while (temp->next != NULL) {
            temp = temp->next;
        }
        temp->next = newNode;
    }
}

void swapNodes(Node** head, int x, int y) {
    if (x == y) return;

    Node* prevX = NULL, *currX = *head;
    while (currX && currX->data.value != x) {
        prevX = currX;
        currX = currX->next;
    }

    Node* prevY = NULL, *currY = *head;
    while (currY && currY->data.value != y) {
        prevY = currY;
        currY = currY->next;
    }

    if (currX == NULL || currY == NULL) return;

    if (prevX != NULL) {
        prevX->next = currY;
    } else {
        *head = currY;
    }

    if (prevY != NULL) {
        prevY->next = currX;
    } else {
        *head = currX;
    }

    Node* temp = currY->next;
    currY->next = currX->next;
    currX->next = temp;
}

int main() {
    srand(time(NULL));
    Node* head = NULL;

    for (int i = 0; i < ARRAY_SIZE; i++) {
        Element data = {rand() % 100};
        insertAtEnd(&head, data);
    }

    printf("Original List:\n");
    Node* temp = head;
    while (temp) {
        printf("%d -> ", temp->data.value);
        temp = temp->next;
    }
    printf("NULL\n");

    int x = rand() % ARRAY_SIZE;
    int y = rand() % ARRAY_SIZE;
    swapNodes(&head, x, y);

    printf("List after swapping nodes at positions %d and %d:\n", x, y);
    temp = head;
    while (temp) {
        printf("%d -> ", temp->data.value);
        temp = temp->next;
    }
    printf("NULL\n");

    return 0;
}