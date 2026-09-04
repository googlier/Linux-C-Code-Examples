#include <stdio.h>
#include <stdlib.h>
#include <time.h>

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

void initializeList(LinkedList* list) {
    list->head = NULL;
}

void addElement(LinkedList* list, int data) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->data.data = data;
    newNode->next = list->head;
    list->head = newNode;
}

void printList(LinkedList* list) {
    Node* current = list->head;
    while (current != NULL) {
        printf("%d ", current->data.data);
        current = current->next;
    }
    printf("\n");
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
    srand(time(NULL));
    LinkedList list;
    initializeList(&list);

    for (int i = 0; i < 10; i++) {
        addElement(&list, rand() % 100);
    }

    printf("Initial List: ");
    printList(&list);

    freeList(&list);

    return 0;
}