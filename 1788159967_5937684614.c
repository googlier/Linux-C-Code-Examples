#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 1000

typedef struct {
    int value;
} Item;

typedef struct Node {
    Item item;
    struct Node* next;
} Node;

typedef struct {
    Node* head;
} LinkedList;

void insert(LinkedList* list, int value) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->item.value = value;
    newNode->next = list->head;
    list->head = newNode;
}

void swap(Item* a, Item* b) {
    Item temp = *a;
    *a = *b;
    *b = temp;
}

void bubbleSort(Item arr[], int n) {
    for (int i = 0; i < n-1; i++) {
        for (int j = 0; j < n-i-1; j++) {
            if (arr[j].value > arr[j+1].value) {
                swap(&arr[j], &arr[j+1]);
            }
        }
    }
}

void printList(LinkedList* list) {
    Node* current = list->head;
    while (current != NULL) {
        printf("%d ", current->item.value);
        current = current->next;
    }
    printf("\n");
}

int main() {
    srand(time(0));
    LinkedList list;
    list.head = NULL;

    for (int i = 0; i < ARRAY_SIZE; i++) {
        insert(&list, rand() % 10000);
    }

    Item* arr = (Item*)malloc(ARRAY_SIZE * sizeof(Item));
    Node* current = list.head;
    for (int i = 0; i < ARRAY_SIZE; i++) {
        arr[i] = current->item;
        current = current->next;
    }

    bubbleSort(arr, ARRAY_SIZE);

    printf("Sorted list: ");
    printList(&list);

    free(arr);
    return 0;
}