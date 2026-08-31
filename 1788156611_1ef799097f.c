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

void insertAtBeginning(LinkedList* list, Item item) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->data = item;
    newNode->next = list->head;
    list->head = newNode;
}

void deleteList(LinkedList* list) {
    Node* current = list->head;
    Node* next;
    while (current != NULL) {
        next = current->next;
        free(current);
        current = next;
    }
    list->head = NULL;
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
    initList(&list);
    
    for (int i = 0; i < 10; i++) {
        Item item = {rand() % 100};
        insertAtBeginning(&list, item);
    }

    printList(&list);
    
    deleteList(&list);
    
    return 0;
}