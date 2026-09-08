#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

typedef struct Node {
    int data;
    struct Node *next;
} Node;

typedef struct LinkedList {
    Node *head;
} LinkedList;

void initList(LinkedList *list) {
    list->head = NULL;
}

void insertNode(LinkedList *list, int data) {
    Node *newNode = (Node *)malloc(sizeof(Node));
    newNode->data = data;
    newNode->next = list->head;
    list->head = newNode;
}

Node* findNode(LinkedList *list, int data) {
    Node *current = list->head;
    while (current != NULL) {
        if (current->data == data) {
            return current;
        }
        current = current->next;
    }
    return NULL;
}

void removeNode(LinkedList *list, int data) {
    Node *current = list->head;
    Node *previous = NULL;
    while (current != NULL) {
        if (current->data == data) {
            if (previous == NULL) {
                list->head = current->next;
            } else {
                previous->next = current->next;
            }
            free(current);
            return;
        }
        previous = current;
        current = current->next;
    }
}

void printList(LinkedList *list) {
    Node *current = list->head;
    while (current != NULL) {
        printf("%d ", current->data);
        current = current->next;
    }
    printf("\n");
}

int main() {
    LinkedList list;
    initList(&list);

    srand(time(NULL));
    for (int i = 0; i < MAX; i++) {
        insertNode(&list, rand() % 100);
    }

    printf("Original List: ");
    printList(&list);

    int search = rand() % 100;
    Node *foundNode = findNode(&list, search);
    if (foundNode != NULL) {
        printf("Found %d in the list\n", search);
    } else {
        printf("%d not found in the list\n", search);
    }

    removeNode(&list, search);
    printf("List after removing %d: ", search);
    printList(&list);

    return 0;
}