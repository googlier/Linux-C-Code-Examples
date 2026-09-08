#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM 100

typedef struct {
    int value;
    struct Node* next;
} Node;

typedef struct {
    Node* head;
} LinkedList;

void initList(LinkedList* list) {
    list->head = NULL;
}

void insertNode(LinkedList* list, int value) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->value = value;
    newNode->next = list->head;
    list->head = newNode;
}

int removeNode(LinkedList* list, int value) {
    Node* current = list->head;
    Node* previous = NULL;
    while (current != NULL) {
        if (current->value == value) {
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

void printList(LinkedList* list) {
    Node* current = list->head;
    while (current != NULL) {
        printf("%d -> ", current->value);
        current = current->next;
    }
    printf("NULL\n");
}

int main() {
    srand(time(0));
    LinkedList list;
    initList(&list);
    for (int i = 0; i < 10; i++) {
        insertNode(&list, rand() % MAX_NUM);
    }
    printList(&list);
    int valueToRemove = rand() % MAX_NUM;
    if (removeNode(&list, valueToRemove)) {
        printf("Removed %d\n", valueToRemove);
    } else {
        printf("%d not found\n", valueToRemove);
    }
    printList(&list);
    return 0;
}