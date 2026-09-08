#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 10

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

Node* append(Node* head, int data) {
    Node* newNode = createNode(data);
    if (head == NULL) {
        return newNode;
    }
    Node* temp = head;
    while (temp->next != NULL) {
        temp = temp->next;
    }
    temp->next = newNode;
    return head;
}

void printList(Node* head) {
    Node* temp = head;
    while (temp != NULL) {
        printf("%d -> ", temp->data);
        temp = temp->next;
    }
    printf("NULL\n");
}

void swapNodes(Node** head_ref, int x, int y) {
    if (x == y) return;

    Node* prevX = NULL, *currX = *head_ref;
    while (currX && currX->data != x) {
        prevX = currX;
        currX = currX->next;
    }

    Node* prevY = NULL, *currY = *head_ref;
    while (currY && currY->data != y) {
        prevY = currY;
        currY = currY->next;
    }

    if (currX == NULL || currY == NULL) return;

    if (prevX != NULL) prevX->next = currY;
    else *head_ref = currY;

    if (prevY != NULL) prevY->next = currX;
    else *head_ref = currX;

    Node* temp = currX->next;
    currX->next = currY->next;
    currY->next = temp;
}

int main() {
    srand(time(0));
    Node* head = NULL;

    for (int i = 0; i < MAX_SIZE; i++) {
        head = append(head, rand() % 100);
    }

    printf("Original List:\n");
    printList(head);

    int x, y;
    x = rand() % MAX_SIZE;
    y = rand() % MAX_SIZE;
    printf("Swapping nodes with data %d and %d\n", x, y);
    swapNodes(&head, x, y);

    printf("List after swap:\n");
    printList(head);

    return 0;
}