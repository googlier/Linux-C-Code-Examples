#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    int value;
} Data;

typedef struct Node {
    Data data;
    struct Node* next;
} Node;

typedef struct {
    Node* head;
} LinkedList;

void init(LinkedList* list) {
    list->head = NULL;
}

void add(LinkedList* list, int value) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->data.value = value;
    newNode->next = list->head;
    list->head = newNode;
}

int get(LinkedList* list, int index) {
    Node* current = list->head;
    int currentIndex = 0;
    while (current != NULL) {
        if (currentIndex == index) {
            return current->data.value;
        }
        current = current->next;
        currentIndex++;
    }
    return -1;
}

void destroy(LinkedList* list) {
    Node* current = list->head;
    Node* next;
    while (current != NULL) {
        next = current->next;
        free(current);
        current = next;
    }
    list->head = NULL;
}

int main() {
    LinkedList list;
    init(&list);
    add(&list, 10);
    add(&list, 20);
    add(&list, 30);

    printf("Value at index 1: %d\n", get(&list, 1));

    destroy(&list);
    return 0;
}