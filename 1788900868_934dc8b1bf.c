#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 10

typedef struct Node {
    int data;
    struct Node* next;
} Node;

typedef struct {
    Node* head;
    int count;
} LinkedList;

LinkedList* createLinkedList() {
    LinkedList* list = (LinkedList*)malloc(sizeof(LinkedList));
    list->head = NULL;
    list->count = 0;
    return list;
}

void insertNode(LinkedList* list, int data) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->data = data;
    newNode->next = list->head;
    list->head = newNode;
    list->count++;
}

int getRandomNode(LinkedList* list) {
    srand(time(NULL));
    int index = rand() % list->count;
    Node* current = list->head;
    for (int i = 0; i < index; i++) {
        current = current->next;
    }
    return current->data;
}

void deleteList(LinkedList* list) {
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
    LinkedList* list = createLinkedList();
    insertNode(list, 10);
    insertNode(list, 20);
    insertNode(list, 30);
    insertNode(list, 40);
    insertNode(list, 50);

    int randomValue = getRandomNode(list);
    printf("Random Value: %d\n", randomValue);

    deleteList(list);
    return 0;
}