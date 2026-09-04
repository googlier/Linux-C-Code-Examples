#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 100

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

void initList(LinkedList* list) {
    list->head = NULL;
}

void insert(LinkedList* list, int value) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->data.value = value;
    newNode->next = list->head;
    list->head = newNode;
}

void shuffleArray(Item arr[], int n) {
    srand(time(NULL));
    for (int i = n - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        Item temp = arr[i];
        arr[i] = arr[j];
        arr[j] = temp;
    }
}

int main() {
    LinkedList list;
    initList(&list);

    Item items[SIZE];
    for (int i = 0; i < SIZE; i++) {
        items[i].value = i + 1;
    }

    shuffleArray(items, SIZE);

    for (int i = 0; i < SIZE; i++) {
        insert(&list, items[i].value);
    }

    Node* current = list.head;
    while (current != NULL) {
        printf("%d ", current->data.value);
        current = current->next;
    }

    return 0;
}