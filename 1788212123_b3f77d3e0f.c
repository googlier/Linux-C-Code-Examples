#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

typedef struct {
    int value;
} Element;

typedef struct Node {
    Element data;
    struct Node* next;
} Node;

typedef struct {
    Node* head;
    int size;
} List;

void initList(List* list) {
    list->head = NULL;
    list->size = 0;
}

Node* createNode(Element data) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->data = data;
    newNode->next = NULL;
    return newNode;
}

void append(List* list, Element data) {
    Node* newNode = createNode(data);
    if (list->head == NULL) {
        list->head = newNode;
    } else {
        Node* current = list->head;
        while (current->next != NULL) {
            current = current->next;
        }
        current->next = newNode;
    }
    list->size++;
}

int main() {
    srand(time(NULL));

    List list;
    initList(&list);

    for (int i = 0; i < SIZE; i++) {
        Element element = {rand() % 100};
        append(&list, element);
    }

    Node* current = list.head;
    while (current != NULL) {
        printf("%d -> ", current->data.value);
        current = current->next;
    }
    printf("NULL\n");

    return 0;
}