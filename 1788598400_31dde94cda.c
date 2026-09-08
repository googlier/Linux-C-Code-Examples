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
    newNode->next = *head;
    *head = newNode;
}

int searchNode(Node* head, int key) {
    while (head != NULL) {
        if (head->data == key)
            return 1;
        head = head->next;
    }
    return 0;
}

void deleteNode(Node** head, int key) {
    Node* temp = *head;
    Node* prev = NULL;

    if (temp != NULL && temp->data == key) {
        *head = temp->next;
        free(temp);
        return;
    }

    while (temp != NULL && temp->data != key) {
        prev = temp;
        temp = temp->next;
    }

    if (temp == NULL)
        return;

    prev->next = temp->next;

    free(temp);
}

void printList(Node* head) {
    while (head != NULL) {
        printf("%d -> ", head->data);
        head = head->next;
    }
    printf("NULL\n");
}

int main() {
    srand(time(0));
    Node* head = NULL;
    int operations = 10 + rand() % 10;

    for (int i = 0; i < operations; i++) {
        int choice = rand() % 5;
        int value = rand() % 100;

        switch (choice) {
            case 0:
                insertNode(&head, value);
                break;
            case 1:
                if (searchNode(head, value))
                    printf("Value %d found in list\n", value);
                else
                    printf("Value %d not found in list\n", value);
                break;
            case 2:
                deleteNode(&head, value);
                break;
            case 3:
                printList(head);
                break;
            default:
                printf("Invalid operation\n");
        }
    }

    return 0;
}