#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

typedef struct {
    int value;
} Item;

typedef struct Node {
    Item data;
    struct Node* next;
} Node;

typedef struct {
    Node* head;
} List;

List* createList() {
    List* list = (List*)malloc(sizeof(List));
    list->head = NULL;
    return list;
}

void insert(List* list, Item item) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->data = item;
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

void fillArrayWithRandomNumbers(Item arr[], int n) {
    for (int i = 0; i < n; i++) {
        arr[i].value = rand() % 100;
    }
}

void displayArray(Item arr[], int n) {
    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i].value);
    }
    printf("\n");
}

int main() {
    Item arr[ARRAY_SIZE];
    fillArrayWithRandomNumbers(arr, ARRAY_SIZE);
    shuffleArray(arr, ARRAY_SIZE);
    printf("Original array: ");
    displayArray(arr, ARRAY_SIZE);

    List* list = createList();
    for (int i = 0; i < ARRAY_SIZE; i++) {
        insert(list, arr[i]);
    }

    printf("Shuffled array from list: ");
    Node* current = list->head;
    while (current != NULL) {
        printf("%d ", current->data.value);
        current = current->next;
    }
    printf("\n");

    free(list);

    return 0;
}