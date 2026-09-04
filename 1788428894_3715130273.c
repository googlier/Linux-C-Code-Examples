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
} LinkedList;

LinkedList* createLinkedList() {
    LinkedList* list = (LinkedList*)malloc(sizeof(LinkedList));
    list->head = NULL;
    return list;
}

void append(LinkedList* list, Element element) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->data = element;
    newNode->next = NULL;

    if (list->head == NULL) {
        list->head = newNode;
    } else {
        Node* current = list->head;
        while (current->next != NULL) {
            current = current->next;
        }
        current->next = newNode;
    }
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

void freeLinkedList(LinkedList* list) {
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
    LinkedList* list = createLinkedList();

    for (int i = 0; i < 10; i++) {
        Element element;
        element.value = rand() % 100;
        append(list, element);
    }

    int searchKey = rand() % 100;
    if (search(list, searchKey)) {
        printf("Key %d found in the list\n", searchKey);
    } else {
        printf("Key %d not found in the list\n", searchKey);
    }

    freeLinkedList(list);

    return 0;
}