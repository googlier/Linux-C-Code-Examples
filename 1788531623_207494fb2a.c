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
} LinkedList;

void initList(LinkedList* list) {
    list->head = NULL;
}

void insertNode(LinkedList* list, int value) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->data.value = value;
    newNode->next = list->head;
    list->head = newNode;
}

void shuffleList(LinkedList* list) {
    Node* current = list->head;
    Node* previous = NULL;
    int count = 0;
    
    while (current != NULL) {
        count++;
        current = current->next;
    }

    srand(time(NULL));
    for (int i = 0; i < count; i++) {
        int randomIndex = rand() % count;
        current = list->head;
        Node* prev = NULL;
        for (int j = 0; j < randomIndex; j++) {
            prev = current;
            current = current->next;
        }

        if (prev != NULL) {
            prev->next = current->next;
        } else {
            list->head = current->next;
        }

        current->next = list->head;
        list->head = current;
    }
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
    LinkedList list;
    initList(&list);
    insertNode(&list, 3);
    insertNode(&list, 1);
    insertNode(&list, 4);
    insertNode(&list, 1);
    insertNode(&list, 5);
    insertNode(&list, 9);
    insertNode(&list, 2);
    insertNode(&list, 6);
    insertNode(&list, 5);
    insertNode(&list, 3);
    insertNode(&list, 5);

    printf("Original List:\n");
    printList(&list);

    shuffleList(&list);

    printf("Shuffled List:\n");
    printList(&list);

    return 0;
}