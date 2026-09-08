#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct node {
    int data;
    struct node* next;
} Node;

typedef struct {
    Node* head;
} LinkedList;

void initList(LinkedList* list) {
    list->head = NULL;
}

void insertNode(LinkedList* list, int data) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->data = data;
    newNode->next = list->head;
    list->head = newNode;
}

int searchNode(LinkedList* list, int data) {
    Node* current = list->head;
    while (current != NULL) {
        if (current->data == data) {
            return 1;
        }
        current = current->next;
    }
    return 0;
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

    int elements[] = {34, 7, 23, 32, 5, 62};
    int num_elements = sizeof(elements) / sizeof(elements[0]);

    for (int i = 0; i < num_elements; i++) {
        insertNode(&list, elements[i]);
    }

    int search_val = rand() % 100;
    if (searchNode(&list, search_val)) {
        printf("Element %d found in the list\n", search_val);
    } else {
        printf("Element %d not found in the list\n", search_val);
    }

    freeList(&list);

    return 0;
}