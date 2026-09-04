#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int data;
} Element;

typedef struct Node {
    Element element;
    struct Node* next;
} Node;

typedef struct {
    Node* head;
} LinkedList;

void initList(LinkedList* list) {
    list->head = NULL;
}

void append(LinkedList* list, int value) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->element.data = value;
    newNode->next = NULL;
    if (list->head == NULL) {
        list->head = newNode;
    } else {
        Node* temp = list->head;
        while (temp->next != NULL) {
            temp = temp->next;
        }
        temp->next = newNode;
    }
}

void traverse(LinkedList* list) {
    Node* temp = list->head;
    while (temp != NULL) {
        printf("%d ", temp->element.data);
        temp = temp->next;
    }
    printf("\n");
}

int main() {
    LinkedList list;
    initList(&list);

    srand(time(0));
    for (int i = 0; i < 10; i++) {
        append(&list, rand() % 100);
    }

    traverse(&list);

    return 0;
}