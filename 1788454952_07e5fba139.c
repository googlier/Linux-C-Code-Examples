#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define SIZE 100

typedef struct {
    int value;
    struct Node* next;
} Node;

typedef struct {
    Node* head;
    int count;
} LinkedList;

void initList(LinkedList* list) {
    list->head = NULL;
    list->count = 0;
}

void insertNode(LinkedList* list, int value) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->value = value;
    newNode->next = list->head;
    list->head = newNode;
    list->count++;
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
    LinkedList list;
    initList(&list);

    srand(time(NULL));
    for (int i = 0; i < SIZE; i++) {
        insertNode(&list, rand() % 100);
    }

    printList(&list);

    return 0;
}