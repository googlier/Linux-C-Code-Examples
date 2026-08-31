#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

typedef struct {
    int data[SIZE];
} Array;

typedef struct Node {
    int value;
    struct Node* next;
} Node;

Node* createNode(int value) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->value = value;
    newNode->next = NULL;
    return newNode;
}

void append(Array* arr, int value) {
    arr->data[arr->data[0]++] = value;
}

Node* addElement(Node* head, int value) {
    Node* newNode = createNode(value);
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
        printf("%d -> ", temp->value);
        temp = temp->next;
    }
    printf("NULL\n");
}

int main() {
    srand(time(0));

    Array arr = {0};
    for (int i = 0; i < SIZE - 1; i++) {
        append(&arr, rand() % 100);
    }

    Node* head = NULL;
    for (int i = 0; i < arr.data[0]; i++) {
        head = addElement(head, arr.data[i + 1]);
    }

    printList(head);

    return 0;
}