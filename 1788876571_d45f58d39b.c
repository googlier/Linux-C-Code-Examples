#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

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

void insertNode(LinkedList* list, int data) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->data = data;
    newNode->next = list->head;
    list->head = newNode;
}

int getNthFromLast(LinkedList* list, int n) {
    if (list == NULL || list->head == NULL) {
        return -1;
    }
    Node* main_ptr = list->head;
    Node* ref_ptr = list->head;
    int count = 0;
    while (count < n) {
        if (ref_ptr == NULL) {
            return -1;
        }
        ref_ptr = ref_ptr->next;
        count++;
    }
    while (ref_ptr != NULL) {
        main_ptr = main_ptr->next;
        ref_ptr = ref_ptr->next;
    }
    return main_ptr->data;
}

void freeLinkedList(LinkedList* list) {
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
    srand(time(0));
    LinkedList* list = createLinkedList();
    for (int i = 0; i < MAX; i++) {
        insertNode(list, rand() % 100);
    }
    int n = rand() % MAX + 1;
    int result = getNthFromLast(list, n);
    printf("The %dth element from the last is %d\n", n, result);
    freeLinkedList(list);
    return 0;
}