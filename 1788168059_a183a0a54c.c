#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

typedef struct {
    int data;
} Element;

typedef struct Node {
    Element element;
    struct Node* next;
} Node;

typedef struct {
    Node* head;
} LinkedList;

void initialize(LinkedList* list) {
    list->head = NULL;
}

void insert(LinkedList* list, Element element) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->element = element;
    newNode->next = list->head;
    list->head = newNode;
}

void display(LinkedList* list) {
    Node* current = list->head;
    while (current != NULL) {
        printf("%d -> ", current->element.data);
        current = current->next;
    }
    printf("NULL\n");
}

void reverse(LinkedList* list) {
    Node* prev = NULL;
    Node* current = list->head;
    Node* next = NULL;
    while (current != NULL) {
        next = current->next;
        current->next = prev;
        prev = current;
        current = next;
    }
    list->head = prev;
}

int main() {
    srand(time(0));
    LinkedList list;
    initialize(&list);

    for (int i = 0; i < SIZE; i++) {
        Element element;
        element.data = rand() % 100;
        insert(&list, element);
    }

    printf("Original List: ");
    display(&list);

    reverse(&list);

    printf("Reversed List: ");
    display(&list);

    return 0;
}