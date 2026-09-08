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

void insertNode(Node** head, int data) {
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

int searchNode(Node* head, int target) {
    int pos = 0;
    Node* temp = head;
    while (temp != NULL) {
        if (temp->data == target) {
            return pos;
        }
        temp = temp->next;
        pos++;
    }
    return -1;
}

int main() {
    srand(time(0));
    Node* head = NULL;

    for (int i = 0; i < 10; i++) {
        insertNode(&head, rand() % 100);
    }

    int target = rand() % 100;
    int position = searchNode(head, target);

    printf("Target: %d, Position: %d\n", target, position);

    Node* temp = head;
    while (temp != NULL) {
        Node* next = temp->next;
        free(temp);
        temp = next;
    }

    return 0;
}