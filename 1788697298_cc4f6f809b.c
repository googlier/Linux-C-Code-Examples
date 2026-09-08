#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

typedef struct {
    int data;
} Element;

typedef struct Node {
    Element data;
    struct Node* next;
} Node;

typedef struct {
    Node* head;
} LinkedList;

void initList(LinkedList* list) {
    list->head = NULL;
}

void insertElement(LinkedList* list, Element element) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->data = element;
    newNode->next = list->head;
    list->head = newNode;
}

int getElement(LinkedList* list, int index) {
    Node* current = list->head;
    int currentIndex = 0;
    while (current != NULL) {
        if (currentIndex == index) {
            return current->data.data;
        }
        current = current->next;
        currentIndex++;
    }
    return -1;
}

void freeList(LinkedList* list) {
    Node* current = list->head;
    while (current != NULL) {
        Node* next = current->next;
        free(current);
        current = next;
    }
    list->head = NULL;
}

int main() {
    LinkedList list;
    initList(&list);

    srand(time(NULL));
    for (int i = 0; i < ARRAY_SIZE; i++) {
        Element element;
        element.data = rand() % 100;
        insertElement(&list, element);
    }

    printf("Element at index 50: %d\n", getElement(&list, 50));

    freeList(&list);

    return 0;
}