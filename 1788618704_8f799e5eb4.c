#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int data;
} Item;

typedef struct Node {
    Item item;
    struct Node* next;
} Node;

typedef struct {
    Node* head;
    int size;
} LinkedList;

void init(LinkedList* list) {
    list->head = NULL;
    list->size = 0;
}

void append(LinkedList* list, Item item) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->item = item;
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
    list->size++;
}

void display(LinkedList* list) {
    Node* temp = list->head;
    while (temp != NULL) {
        printf("%d ", temp->item.data);
        temp = temp->next;
    }
    printf("\n");
}

int main() {
    srand(time(0));
    LinkedList list;
    init(&list);

    for (int i = 0; i < 10; i++) {
        Item item;
        item.data = rand() % 100;
        append(&list, item);
    }

    display(&list);

    return 0;
}