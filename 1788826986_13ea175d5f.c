#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int value;
} Item;

typedef struct Node {
    Item data;
    struct Node* next;
} Node;

typedef struct {
    Node* head;
} List;

void initializeList(List* list) {
    list->head = NULL;
}

void insertItem(List* list, int value) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->data.value = value;
    newNode->next = list->head;
    list->head = newNode;
}

int deleteItem(List* list, int value) {
    Node* current = list->head;
    Node* previous = NULL;
    while (current != NULL) {
        if (current->data.value == value) {
            if (previous == NULL) {
                list->head = current->next;
            } else {
                previous->next = current->next;
            }
            free(current);
            return 1;
        }
        previous = current;
        current = current->next;
    }
    return 0;
}

void printList(List* list) {
    Node* current = list->head;
    while (current != NULL) {
        printf("%d -> ", current->data.value);
        current = current->next;
    }
    printf("NULL\n");
}

int main() {
    srand(time(NULL));
    List list;
    initializeList(&list);

    for (int i = 0; i < 10; i++) {
        insertItem(&list, rand() % 100);
    }

    printList(&list);

    int valueToDelete = rand() % 100;
    if (deleteItem(&list, valueToDelete)) {
        printf("Deleted %d\n", valueToDelete);
    } else {
        printf("%d not found\n", valueToDelete);
    }

    printList(&list);

    return 0;
}