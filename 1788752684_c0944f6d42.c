#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int value;
} Element;

typedef struct Node {
    Element data;
    struct Node* next;
} Node;

typedef struct {
    Node* head;
} List;

void initList(List* list) {
    list->head = NULL;
}

void insert(List* list, Element value) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->data = value;
    newNode->next = list->head;
    list->head = newNode;
}

int getElement(List* list, int index) {
    Node* current = list->head;
    int count = 0;
    while (current != NULL) {
        if (count == index) {
            return current->data.value;
        }
        current = current->next;
        count++;
    }
    return -1;
}

void deleteList(List* list) {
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
    srand(time(0));
    List myList;
    initList(&myList);

    for (int i = 0; i < 10; i++) {
        Element element;
        element.value = rand() % 100;
        insert(&myList, element);
    }

    printf("Element at index 5: %d\n", getElement(&myList, 5));

    deleteList(&myList);

    return 0;
}