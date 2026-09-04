#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct Node {
    int data;
    struct Node* next;
} Node;

typedef struct {
    Node* head;
    int count;
} LinkedList;

void init(LinkedList* list) {
    list->head = NULL;
    list->count = 0;
}

void add(LinkedList* list, int data) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->data = data;
    newNode->next = list->head;
    list->head = newNode;
    list->count++;
}

Node* removeNode(LinkedList* list, int data) {
    Node* current = list->head;
    Node* prev = NULL;
    while (current != NULL) {
        if (current->data == data) {
            if (prev == NULL) {
                list->head = current->next;
            } else {
                prev->next = current->next;
            }
            list->count--;
            return current;
        }
        prev = current;
        current = current->next;
    }
    return NULL;
}

void printList(LinkedList* list) {
    Node* current = list->head;
    while (current != NULL) {
        printf("%d -> ", current->data);
        current = current->next;
    }
    printf("NULL\n");
}

int main() {
    srand(time(NULL));
    LinkedList list;
    init(&list);

    for (int i = 0; i < 10; i++) {
        add(&list, rand() % 100);
    }

    printList(&list);

    Node* removedNode = removeNode(&list, 50);
    if (removedNode != NULL) {
        printf("Removed node with data: %d\n", removedNode->data);
        free(removedNode);
    }

    printList(&list);

    return 0;
}