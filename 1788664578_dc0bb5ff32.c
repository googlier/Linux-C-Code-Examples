#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

typedef struct {
    int data;
} Element;

typedef struct Node {
    Element value;
    struct Node* next;
} Node;

typedef struct {
    Node* head;
} LinkedList;

void initList(LinkedList* list) {
    list->head = NULL;
}

Node* createNode(Element value) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->value = value;
    newNode->next = NULL;
    return newNode;
}

void insertNode(LinkedList* list, Element value) {
    Node* newNode = createNode(value);
    newNode->next = list->head;
    list->head = newNode;
}

void shuffleArray(Element array[], int size) {
    srand(time(NULL));
    for (int i = size - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        Element temp = array[i];
        array[i] = array[j];
        array[j] = temp;
    }
}

void printList(LinkedList* list) {
    Node* current = list->head;
    while (current != NULL) {
        printf("%d -> ", current->value.data);
        current = current->next;
    }
    printf("NULL\n");
}

int main() {
    LinkedList list;
    initList(&list);

    Element elements[SIZE] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};
    shuffleArray(elements, SIZE);

    for (int i = 0; i < SIZE; i++) {
        insertNode(&list, elements[i]);
    }

    printList(&list);

    return 0;
}