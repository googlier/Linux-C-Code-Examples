#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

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

void initialize(LinkedList* list) {
    list->head = NULL;
}

void insert(LinkedList* list, Element value) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->data = value;
    newNode->next = list->head;
    list->head = newNode;
}

int search(LinkedList* list, int key) {
    Node* current = list->head;
    while (current != NULL) {
        if (current->data.value == key) {
            return 1;
        }
        current = current->next;
    }
    return 0;
}

void printList(LinkedList* list) {
    Node* current = list->head;
    while (current != NULL) {
        printf("%d ", current->data.value);
        current = current->next;
    }
    printf("\n");
}

int main() {
    srand(time(0));
    LinkedList list;
    initialize(&list);

    for (int i = 0; i < SIZE; i++) {
        Element element;
        element.value = rand() % 100;
        insert(&list, element);
    }

    printf("List: ");
    printList(&list);

    int searchKey = rand() % 100;
    if (search(&list, searchKey)) {
        printf("Key %d found in the list\n", searchKey);
    } else {
        printf("Key %d not found in the list\n", searchKey);
    }

    return 0;
}