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

void insert(LinkedList* list, int value) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->data = value;
    newNode->next = list->head;
    list->head = newNode;
}

void printList(LinkedList* list) {
    Node* temp = list->head;
    while (temp != NULL) {
        printf("%d -> ", temp->data);
        temp = temp->next;
    }
    printf("NULL\n");
}

void shuffleList(LinkedList* list) {
    int length = 0;
    Node* temp = list->head;
    while (temp != NULL) {
        length++;
        temp = temp->next;
    }

    int* indices = (int*)malloc(length * sizeof(int));
    for (int i = 0; i < length; i++) {
        indices[i] = i;
    }

    srand(time(NULL));
    for (int i = length - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        int tempIndex = indices[i];
        indices[i] = indices[j];
        indices[j] = tempIndex;
    }

    Node* prev = NULL;
    temp = list->head;
    for (int i = 0; i < length; i++) {
        Node* next = temp->next;
        temp->next = (i == 0) ? NULL : list->head;
        if (i != 0) {
            prev->next = temp;
        }
        prev = temp;
        temp = next;
    }

    list->head = prev;
}

int main() {
    LinkedList list;
    list.head = NULL;

    for (int i = 0; i < MAX_NUM; i++) {
        insert(&list, rand() % 100);
    }

    printf("Original List:\n");
    printList(&list);

    shuffleList(&list);

    printf("\nShuffled List:\n");
    printList(&list);

    return 0;
}