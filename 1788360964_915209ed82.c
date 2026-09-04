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
} LinkedList;

void init(LinkedList* list) {
    list->head = NULL;
}

void insert(LinkedList* list, int value) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->data.value = value;
    newNode->next = list->head;
    list->head = newNode;
}

void swap(Node* a, Node* b) {
    Item temp = a->data;
    a->data = b->data;
    b->data = temp;
}

void bubbleSort(LinkedList* list) {
    int swapped;
    Node* ptr1;
    Node* lptr = NULL;
    do {
        swapped = 0;
        ptr1 = list->head;
        while (ptr1->next != lptr) {
            if (ptr1->data.value > ptr1->next->data.value) {
                swap(ptr1, ptr1->next);
                swapped = 1;
            }
            ptr1 = ptr1->next;
        }
        lptr = ptr1;
    } while (swapped);
}

void printList(LinkedList* list) {
    Node* temp = list->head;
    while (temp) {
        printf("%d ", temp->data.value);
        temp = temp->next;
    }
    printf("\n");
}

int main() {
    srand(time(0));
    LinkedList list;
    init(&list);

    for (int i = 0; i < 10; i++) {
        insert(&list, rand() % 100);
    }

    printf("Original list: ");
    printList(&list);

    bubbleSort(&list);

    printf("Sorted list: ");
    printList(&list);

    return 0;
}