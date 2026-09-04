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

void push(Node** head, int data) {
    Node* newNode = createNode(data);
    newNode->next = *head;
    *head = newNode;
}

int getNth(Node* head, int n) {
    Node* current = head;
    int count = 0;
    while (current != NULL) {
        if (count == n)
            return (current->data);
        count++;
        current = current->next;
    }
    return -1;
}

int main() {
    srand(time(0));
    Node* head = NULL;
    for (int i = 0; i < 10; i++) {
        push(&head, rand() % 100);
    }
    int n = rand() % 10;
    printf("Element at index %d is %d\n", n, getNth(head, n));
    return 0;
}