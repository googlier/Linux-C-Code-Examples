#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct Node {
    int data;
    struct Node* next;
} Node;

typedef struct LinkedList {
    Node* head;
} LinkedList;

void init(LinkedList* list) {
    list->head = NULL;
}

void insert(LinkedList* list, int data) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->data = data;
    newNode->next = list->head;
    list->head = newNode;
}

int findMiddle(LinkedList* list) {
    Node* slow = list->head;
    Node* fast = list->head;
    while (fast != NULL && fast->next != NULL) {
        slow = slow->next;
        fast = fast->next->next;
    }
    return slow->data;
}

int main() {
    srand(time(NULL));
    LinkedList list;
    init(&list);

    for (int i = 0; i < 10; i++) {
        insert(&list, rand() % 100);
    }

    int middle = findMiddle(&list);
    printf("Middle element: %d\n", middle);

    return 0;
}