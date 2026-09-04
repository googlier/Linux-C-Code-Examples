#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM 100

typedef struct Node {
    int data;
    struct Node* next;
} Node;

typedef struct LinkedList {
    Node* head;
} LinkedList;

LinkedList* createLinkedList() {
    LinkedList* list = (LinkedList*)malloc(sizeof(LinkedList));
    list->head = NULL;
    return list;
}

void insertNode(LinkedList* list, int value) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->data = value;
    newNode->next = list->head;
    list->head = newNode;
}

int removeNode(LinkedList* list, int value) {
    Node* current = list->head;
    Node* prev = NULL;

    while (current != NULL) {
        if (current->data == value) {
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

void displayList(LinkedList* list) {
    Node* current = list->head;
    while (current != NULL) {
        printf("%d -> ", current->data);
        current = current->next;
    }
    printf("NULL\n");
}

int main() {
    srand(time(0));
    LinkedList* list = createLinkedList();

    for (int i = 0; i < 10; i++) {
        insertNode(list, rand() % MAX_NUM);
    }

    printf("Original List:\n");
    displayList(list);

    int valueToRemove = rand() % MAX_NUM;
    if (removeNode(list, valueToRemove)) {
        printf("Removed %d from the list.\n", valueToRemove);
    } else {
        printf("%d not found in the list.\n", valueToRemove);
    }

    printf("Updated List:\n");
    displayList(list);

    free(list);
    return 0;
}