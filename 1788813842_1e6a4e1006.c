#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

typedef struct {
    int data;
    struct Node* next;
} Node;

typedef struct {
    Node* head;
} List;

void initList(List* list) {
    list->head = NULL;
}

void insertNode(List* list, int value) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->data = value;
    newNode->next = list->head;
    list->head = newNode;
}

int removeNode(List* list, int value) {
    Node* current = list->head;
    Node* previous = NULL;
    while (current != NULL) {
        if (current->data == value) {
            if (previous == NULL) {
                list->head = current->next;
            } else {
                previous->next = current->next;
            }
            free(current);
            return 1;
        }
        previous = current;
        current = current->next;
    }
    return 0;
}

void displayList(List* list) {
    Node* current = list->head;
    while (current != NULL) {
        printf("%d -> ", current->data);
        current = current->next;
    }
    printf("NULL\n");
}

int main() {
    srand(time(NULL));
    List myList;
    initList(&myList);

    for (int i = 0; i < SIZE; i++) {
        insertNode(&myList, rand() % 100);
    }

    printf("Original List: ");
    displayList(&myList);

    int valueToRemove = rand() % 100;
    if (removeNode(&myList, valueToRemove)) {
        printf("Removed %d from the list.\n", valueToRemove);
    } else {
        printf("Value %d not found in the list.\n", valueToRemove);
    }

    printf("Updated List: ");
    displayList(&myList);

    return 0;
}