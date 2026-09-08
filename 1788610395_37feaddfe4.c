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

int searchNode(Node* head, int data) {
    Node* temp = head;
    int index = 0;
    while (temp != NULL) {
        if (temp->data == data) {
            return index;
        }
        temp = temp->next;
        index++;
    }
    return -1;
}

void freeList(Node* head) {
    Node* temp;
    while (head != NULL) {
        temp = head;
        head = head->next;
        free(temp);
    }
}

int main() {
    srand(time(0));
    int n = rand() % 10 + 1;
    Node* head = NULL;

    for (int i = 0; i < n; i++) {
        int data = rand() % 100;
        insertNode(&head, data);
    }

    int search = rand() % 100;
    int result = searchNode(head, search);

    if (result != -1) {
        printf("Element %d found at index %d\n", search, result);
    } else {
        printf("Element %d not found\n", search);
    }

    freeList(head);
    return 0;
}