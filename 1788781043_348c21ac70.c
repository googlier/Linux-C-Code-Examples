#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM 100

typedef struct {
    int value;
} Data;

typedef struct Node {
    Data data;
    struct Node* next;
} Node;

typedef struct {
    Node* head;
} LinkedList;

void insert(LinkedList* list, int value) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->data.value = value;
    newNode->next = list->head;
    list->head = newNode;
}

int delete(LinkedList* list, int value) {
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

void printList(LinkedList* list) {
    Node* current = list->head;
    while (current != NULL) {
        printf("%d -> ", current->data.value);
        current = current->next;
    }
    printf("NULL\n");
}

int main() {
    srand(time(0));

    LinkedList list;
    list.head = NULL;

    for (int i = 0; i < 10; i++) {
        insert(&list, rand() % MAX_NUM);
    }

    printf("Initial list: ");
    printList(&list);

    int valueToDelete = rand() % MAX_NUM;
    if (delete(&list, valueToDelete)) {
        printf("Deleted %d from list\n", valueToDelete);
    } else {
        printf("Could not find %d in list\n", valueToDelete);
    }

    printf("List after deletion: ");
    printList(&list);

    return 0;
}