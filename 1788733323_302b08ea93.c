#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int value;
    struct Node* next;
} Node;

typedef struct {
    Node* head;
    Node* tail;
} LinkedList;

void initList(LinkedList* list) {
    list->head = list->tail = NULL;
}

void append(LinkedList* list, int value) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->value = value;
    newNode->next = NULL;

    if (list->tail) {
        list->tail->next = newNode;
    } else {
        list->head = newNode;
    }
    list->tail = newNode;
}

int getMiddle(LinkedList* list) {
    Node* slow = list->head;
    Node* fast = list->head;

    while (fast && fast->next) {
        slow = slow->next;
        fast = fast->next->next;
    }

    return slow->value;
}

void freeList(LinkedList* list) {
    Node* current = list->head;
    Node* next;

    while (current) {
        next = current->next;
        free(current);
        current = next;
    }

    list->head = list->tail = NULL;
}

int main() {
    srand(time(NULL));
    LinkedList list;
    initList(&list);

    for (int i = 0; i < 10; i++) {
        append(&list, rand() % 100);
    }

    int middleValue = getMiddle(&list);
    printf("Middle value: %d\n", middleValue);

    freeList(&list);
    return 0;
}