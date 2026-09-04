#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

typedef struct {
    int value;
} Item;

typedef struct Node {
    Item item;
    struct Node *next;
} Node;

typedef struct {
    Node *head;
} LinkedList;

void insert(LinkedList *list, int value) {
    Node *newNode = (Node *)malloc(sizeof(Node));
    newNode->item.value = value;
    newNode->next = list->head;
    list->head = newNode;
}

int search(LinkedList *list, int key) {
    Node *current = list->head;
    while (current != NULL) {
        if (current->item.value == key) {
            return 1;
        }
        current = current->next;
    }
    return 0;
}

void display(LinkedList *list) {
    Node *current = list->head;
    while (current != NULL) {
        printf("%d ", current->item.value);
        current = current->next;
    }
    printf("\n");
}

int main() {
    srand(time(0));
    LinkedList list = {NULL};
    for (int i = 0; i < ARRAY_SIZE; i++) {
        insert(&list, rand() % 1000);
    }
    printf("Randomly generated list:\n");
    display(&list);
    int searchValue = rand() % 1000;
    if (search(&list, searchValue)) {
        printf("Value %d found in the list.\n", searchValue);
    } else {
        printf("Value %d not found in the list.\n", searchValue);
    }
    return 0;
}