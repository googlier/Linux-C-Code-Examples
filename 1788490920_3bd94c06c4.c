#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM 100

typedef struct {
    int value;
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

void insert(LinkedList* list, int value) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->value = value;
    newNode->next = list->head;
    list->head = newNode;
    list->size++;
}

void shuffle(LinkedList* list) {
    Node* temp = list->head;
    int arr[MAX_NUM];
    int i = 0;
    while (temp != NULL) {
        arr[i++] = temp->value;
        temp = temp->next;
    }

    srand(time(0));
    for (i = list->size - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        int tempValue = arr[i];
        arr[i] = arr[j];
        arr[j] = tempValue;
    }

    temp = list->head;
    i = 0;
    while (temp != NULL) {
        temp->value = arr[i++];
        temp = temp->next;
    }
}

int main() {
    LinkedList list;
    init(&list);
    for (int i = 0; i < 10; i++) {
        insert(&list, i);
    }
    printf("Original list: ");
    Node* temp = list.head;
    while (temp != NULL) {
        printf("%d ", temp->value);
        temp = temp->next;
    }
    printf("\n");

    shuffle(&list);
    printf("Shuffled list: ");
    temp = list.head;
    while (temp != NULL) {
        printf("%d ", temp->value);
        temp = temp->next;
    }
    printf("\n");

    return 0;
}