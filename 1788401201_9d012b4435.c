#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

typedef struct {
    int value;
    struct Node *next;
} Node;

typedef struct {
    Node *head;
} List;

void initList(List *list) {
    list->head = NULL;
}

Node* createNode(int value) {
    Node *newNode = (Node*)malloc(sizeof(Node));
    newNode->value = value;
    newNode->next = NULL;
    return newNode;
}

void append(List *list, int value) {
    Node *newNode = createNode(value);
    if (list->head == NULL) {
        list->head = newNode;
    } else {
        Node *current = list->head;
        while (current->next != NULL) {
            current = current->next;
        }
        current->next = newNode;
    }
}

void removeNode(List *list, int value) {
    Node *current = list->head;
    Node *previous = NULL;
    while (current != NULL) {
        if (current->value == value) {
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

void printList(List *list) {
    Node *current = list->head;
    while (current != NULL) {
        printf("%d -> ", current->value);
        current = current->next;
    }
    printf("NULL\n");
}

int main() {
    srand(time(NULL));
    List list;
    initList(&list);

    for (int i = 0; i < ARRAY_SIZE; i++) {
        append(&list, rand() % 100);
    }

    printf("Original List:\n");
    printList(&list);

    removeNode(&list, 50);

    printf("List after removing node with value 50:\n");
    printList(&list);

    return 0;
}