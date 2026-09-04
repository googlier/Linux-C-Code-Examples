#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM 100

typedef struct {
    int value;
} Item;

typedef struct Node {
    Item data;
    struct Node* next;
} Node;

typedef struct {
    Node* head;
} LinkedList;

void initList(LinkedList* list) {
    list->head = NULL;
}

void addNode(LinkedList* list, int value) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->data.value = value;
    newNode->next = list->head;
    list->head = newNode;
}

int removeNode(LinkedList* list, int value) {
    Node* current = list->head;
    Node* prev = NULL;
    while (current != NULL) {
        if (current->data.value == value) {
            if (prev == NULL) {
                list->head = current->next;
            } else {
                prev->next = current->next;
            }
            free(current);
            return 1;
        }
        prev = current;
        current = current->next;
    }
    return 0;
}

int searchNode(LinkedList* list, int value) {
    Node* current = list->head;
    while (current != NULL) {
        if (current->data.value == value) {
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
    LinkedList list;
    initList(&list);

    srand(time(0));
    for (int i = 0; i < 10; i++) {
        addNode(&list, rand() % MAX_NUM);
    }

    printf("Original list: ");
    printList(&list);

    int numToRemove = rand() % MAX_NUM;
    if (removeNode(&list, numToRemove)) {
        printf("Removed %d\n", numToRemove);
    } else {
        printf("%d not found\n", numToRemove);
    }

    printf("List after removal: ");
    printList(&list);

    int numToSearch = rand() % MAX_NUM;
    if (searchNode(&list, numToSearch)) {
        printf("%d found\n", numToSearch);
    } else {
        printf("%d not found\n", numToSearch);
    }

    return 0;
}