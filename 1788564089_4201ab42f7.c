#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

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

void printList(Node* head) {
    while (head != NULL) {
        printf("%d ", head->data);
        head = head->next;
    }
    printf("\n");
}

int main() {
    srand(time(0));
    int arr[ARRAY_SIZE];
    for (int i = 0; i < ARRAY_SIZE; i++) {
        arr[i] = rand() % 100;
    }

    Node* head = NULL;
    for (int i = 0; i < ARRAY_SIZE; i++) {
        append(&head, arr[i]);
    }

    printf("Original List: ");
    printList(head);

    // Bubble Sort using the head of the linked list
    for (int i = 0; i < ARRAY_SIZE - 1; i++) {
        Node* prev = head;
        Node* current = head->next;
        for (int j = 0; j < ARRAY_SIZE - i - 1; j++) {
            if (prev->data > current->data) {
                int temp = prev->data;
                prev->data = current->data;
                current->data = temp;
            }
            prev = current;
            current = current->next;
        }
    }

    printf("Sorted List: ");
    printList(head);

    Node* temp = head;
    while (temp != NULL) {
        Node* next = temp->next;
        free(temp);
        temp = next;
    }

    return 0;
}