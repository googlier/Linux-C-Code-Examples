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

void shuffleList(Node** head) {
    if (*head == NULL) {
        return;
    }

    Node* current = *head;
    int count = 0;
    while (current != NULL) {
        count++;
        current = current->next;
    }

    srand(time(NULL));
    current = *head;
    for (int i = 0; i < count; i++) {
        int j = rand() % (count - i) + i;
        Node* temp = current;
        for (int k = 0; k < j; k++) {
            temp = temp->next;
        }
        int tempData = current->data;
        current->data = temp->data;
        temp->data = tempData;
        current = current->next;
    }
}

void printList(Node* head) {
    Node* current = head;
    while (current != NULL) {
        printf("%d ", current->data);
        current = current->next;
    }
    printf("\n");
}

int main() {
    Node* head = NULL;

    for (int i = 1; i <= MAX_SIZE; i++) {
        insertNode(&head, i);
    }

    printf("Original List: ");
    printList(head);

    shuffleList(&head);

    printf("Shuffled List: ");
    printList(head);

    return 0;
}