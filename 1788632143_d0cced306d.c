#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct Node {
    int data;
    struct Node* next;
} Node;

Node* createNode(int data) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->data = data;
    newNode->next = NULL;
    return newNode;
}

void append(Node** head, int data) {
    Node* newNode = createNode(data);
    if (*head == NULL) {
        *head = newNode;
        return;
    }
    Node* temp = *head;
    while (temp->next != NULL) {
        temp = temp->next;
    }
    temp->next = newNode;
}

void displayList(Node* head) {
    Node* temp = head;
    while (temp != NULL) {
        printf("%d -> ", temp->data);
        temp = temp->next;
    }
    printf("NULL\n");
}

void swapNodes(Node** head, int x, int y) {
    if (x == y) return;

    Node* prevX = NULL, *currX = *head;
    while (currX && currX->data != x) {
        prevX = currX;
        currX = currX->next;
    }

    Node* prevY = NULL, *currY = *head;
    while (currY && currY->data != y) {
        prevY = currY;
        currY = currY->next;
    }

    if (currX == NULL || currY == NULL) return;

    if (prevX != NULL) prevX->next = currY;
    else *head = currY;

    if (prevY != NULL) prevY->next = currX;
    else *head = currX;

    Node* temp = currX->next;
    currX->next = currY->next;
    currY->next = temp;
}

int main() {
    srand(time(NULL));
    Node* head = NULL;
    for (int i = 0; i < 10; i++) {
        append(&head, rand() % 100);
    }
    printf("Original List: ");
    displayList(head);

    int x = rand() % 100, y = rand() % 100;
    swapNodes(&head, x, y);
    printf("List after swapping %d and %d: ", x, y);
    displayList(head);

    return 0;
}