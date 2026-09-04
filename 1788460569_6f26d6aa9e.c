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

int removeLast(LinkedList* list) {
    if (list->head == NULL) {
        return -1; // List is empty
    }
    Node* temp = list->head;
    int data = temp->data;
    list->head = temp->next;
    free(temp);
    return data;
}

int main() {
    srand(time(0));
    LinkedList list;
    init(&list);

    for (int i = 0; i < 10; i++) {
        insert(&list, rand() % 100);
    }

    printf("Removed elements: ");
    while (list.head != NULL) {
        printf("%d ", removeLast(&list));
    }

    return 0;
}