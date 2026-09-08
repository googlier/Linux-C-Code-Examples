#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM 100

typedef struct {
    int value;
} Element;

typedef struct Node {
    Element data;
    struct Node* next;
} Node;

typedef struct {
    Node* head;
} LinkedList;

LinkedList* createList() {
    LinkedList* list = (LinkedList*)malloc(sizeof(LinkedList));
    list->head = NULL;
    return list;
}

void insertElement(LinkedList* list, int value) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->data.value = value;
    newNode->next = list->head;
    list->head = newNode;
}

int getElement(LinkedList* list, int index) {
    Node* current = list->head;
    for (int i = 0; current != NULL && i < index; i++) {
        current = current->next;
    }
    if (current == NULL) {
        return -1; // Element not found
    }
    return current->data.value;
}

void freeList(LinkedList* list) {
    Node* current = list->head;
    Node* next;
    while (current != NULL) {
        next = current->next;
        free(current);
        current = next;
    }
    free(list);
}

int main() {
    srand(time(0));
    LinkedList* list = createList();
    for (int i = 0; i < MAX_NUM; i++) {
        insertElement(list, rand() % 1000);
    }
    printf("Random element at index 5: %d\n", getElement(list, 5));
    freeList(list);
    return 0;
}