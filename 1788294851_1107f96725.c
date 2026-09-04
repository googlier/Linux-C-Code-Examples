#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_LENGTH 100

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

void initList(LinkedList* list) {
    list->head = NULL;
}

void addElement(LinkedList* list, int value) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->data.value = value;
    newNode->next = list->head;
    list->head = newNode;
}

int getElement(LinkedList* list, int index) {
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

void freeList(LinkedList* list) {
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
    LinkedList list;
    initList(&list);

    int length = rand() % MAX_LENGTH + 1;
    for (int i = 0; i < length; i++) {
        int value = rand() % 100;
        addElement(&list, value);
    }

    printf("Randomly generated list of length %d:\n", length);
    for (int i = 0; i < length; i++) {
        printf("%d ", getElement(&list, i));
    }
    printf("\n");

    freeList(&list);
    return 0;
}