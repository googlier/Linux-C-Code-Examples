#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int value;
} Item;

typedef struct Node {
    Item data;
    struct Node* next;
} Node;

typedef struct {
    Node* head;
    Node* tail;
    int size;
} LinkedList;

void init(LinkedList* list) {
    list->head = list->tail = NULL;
    list->size = 0;
}

void add(LinkedList* list, int value) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->data.value = value;
    newNode->next = NULL;

    if (list->head == NULL) {
        list->head = list->tail = newNode;
    } else {
        list->tail->next = newNode;
        list->tail = newNode;
    }
    list->size++;
}

void shuffle(LinkedList* list) {
    srand(time(NULL));
    for (int i = list->size - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        Node* temp = list->head;
        while (j--) temp = temp->next;
        int tempValue = list->tail->data.value;
        list->tail->data.value = temp->data.value;
        temp->data.value = tempValue;
        temp = list->head;
        while (j--) temp = temp->next;
        Node* nextTemp = temp->next;
        temp->next = list->tail->next;
        list->tail->next = nextTemp;
    }
}

void printList(LinkedList* list) {
    Node* temp = list->head;
    while (temp != NULL) {
        printf("%d ", temp->data.value);
        temp = temp->next;
    }
    printf("\n");
}

int main() {
    LinkedList list;
    init(&list);

    for (int i = 1; i <= 10; i++) {
        add(&list, i);
    }

    printf("Original list: ");
    printList(&list);

    shuffle(&list);

    printf("Shuffled list: ");
    printList(&list);

    return 0;
}