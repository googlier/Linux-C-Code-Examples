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

void insert(LinkedList* list, int data) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->data = data;
    newNode->next = list->head;
    list->head = newNode;
}

void display(LinkedList* list) {
    Node* current = list->head;
    while (current != NULL) {
        printf("%d -> ", current->data);
        current = current->next;
    }
    printf("NULL\n");
}

void swap(Node* a, Node* b) {
    int temp = a->data;
    a->data = b->data;
    b->data = temp;
}

void bubbleSort(LinkedList* list) {
    int swapped;
    Node* ptr1;
    Node* lptr = NULL;
    if (list->head == NULL) {
        return;
    }
    do {
        swapped = 0;
        ptr1 = list->head;
        while (ptr1->next != lptr) {
            if (ptr1->data > ptr1->next->data) {
                swap(ptr1, ptr1->next);
                swapped = 1;
            }
            ptr1 = ptr1->next;
        }
        lptr = ptr1;
    } while (swapped);
}

int main() {
    srand(time(0));
    LinkedList list;
    list.head = NULL;

    for (int i = 0; i < 10; i++) {
        insert(&list, rand() % 100);
    }

    printf("Original List:\n");
    display(&list);

    bubbleSort(&list);

    printf("Sorted List:\n");
    display(&list);

    return 0;
}