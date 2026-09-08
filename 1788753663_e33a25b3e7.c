#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct Node {
    int data;
    struct Node* next;
} Node;

typedef struct {
    Node* head;
} LinkedList;

void initList(LinkedList* list) {
    list->head = NULL;
}

void append(LinkedList* list, int data) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->data = data;
    newNode->next = NULL;
    if (list->head == NULL) {
        list->head = newNode;
    } else {
        Node* current = list->head;
        while (current->next != NULL) {
            current = current->next;
        }
        current->next = newNode;
    }
}

int getNthFromEnd(LinkedList* list, int n) {
    Node* mainPtr = list->head;
    Node* refPtr = list->head;
    int count = 0;
    while (count < n) {
        if (refPtr == NULL) {
            return -1;
        }
        refPtr = refPtr->next;
        count++;
    }
    while (refPtr != NULL) {
        mainPtr = mainPtr->next;
        refPtr = refPtr->next;
    }
    return mainPtr->data;
}

int main() {
    srand(time(0));
    LinkedList list;
    initList(&list);
    for (int i = 0; i < 10; i++) {
        append(&list, rand() % 100);
    }
    int n = rand() % 10;
    int result = getNthFromEnd(&list, n);
    printf("The %dth element from the end is: %d\n", n, result);
    return 0;
}