#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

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
    if (*head == NULL || (*head)->next == NULL) {
        return;
    }

    Node* temp = *head;
    Node* prev = NULL;
    Node* next = NULL;
    int count = 0;

    while (temp != NULL) {
        temp = temp->next;
        count++;
    }

    srand(time(NULL));
    int i, j;
    Node* arr[count];
    temp = *head;

    for (i = 0; i < count; i++) {
        arr[i] = temp;
        temp = temp->next;
    }

    for (i = count - 1; i > 0; i--) {
        j = rand() % (i + 1);
        next = arr[j];
        arr[j] = arr[i];
        arr[i] = next;
    }

    *head = arr[0];
    for (i = 0; i < count - 1; i++) {
        arr[i]->next = arr[i + 1];
    }
    arr[count - 1]->next = NULL;
}

void printList(Node* head) {
    Node* temp = head;
    while (temp != NULL) {
        printf("%d -> ", temp->data);
        temp = temp->next;
    }
    printf("NULL\n");
}

int main() {
    Node* head = NULL;

    for (int i = 0; i < MAX; i++) {
        insertNode(&head, i);
    }

    printf("Original List:\n");
    printList(head);

    shuffleList(&head);

    printf("Shuffled List:\n");
    printList(head);

    return 0;
}