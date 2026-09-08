#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 100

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

Node* insertAtEnd(Node* head, int data) {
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
        printf("%d ", temp->data);
        temp = temp->next;
    }
    printf("\n");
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
    srand(time(NULL));
    int size = rand() % MAX_SIZE + 1;
    Node* head = NULL;

    for (int i = 0; i < size; i++) {
        int data = rand() % 1000;
        head = insertAtEnd(head, data);
    }

    printf("Original List: ");
    printList(head);

    // Reverse the list using recursion
    Node* reversedHead = NULL;
    Node* current = head;
    while (current != NULL) {
        Node* next = current->next;
        current->next = reversedHead;
        reversedHead = current;
        current = next;
    }

    printf("Reversed List: ");
    printList(reversedHead);

    freeList(reversedHead);

    return 0;
}