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

LinkedList* createList() {
    LinkedList* list = (LinkedList*)malloc(sizeof(LinkedList));
    list->head = NULL;
    return list;
}

void insertNode(LinkedList* list, int data) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->data = data;
    newNode->next = list->head;
    list->head = newNode;
}

int getRandomNode(LinkedList* list) {
    srand(time(NULL));
    Node* current = list->head;
    int count = 0;
    while (current != NULL) {
        count++;
        current = current->next;
    }
    if (count == 0) return -1;
    int randomIndex = rand() % count;
    current = list->head;
    for (int i = 0; i < randomIndex; i++) {
        current = current->next;
    }
    return current->data;
}

int main() {
    LinkedList* list = createList();
    for (int i = 0; i < MAX_NUM; i++) {
        insertNode(list, i + 1);
    }
    printf("Random number from list: %d\n", getRandomNode(list));
    return 0;
}