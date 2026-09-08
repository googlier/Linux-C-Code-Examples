#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int value;
    struct Node* next;
} Node;

typedef struct {
    Node* head;
} LinkedList;

void insert(LinkedList* list, int value) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->value = value;
    newNode->next = list->head;
    list->head = newNode;
}

int removeEven(LinkedList* list) {
    int count = 0;
    Node* current = list->head;
    Node* prev = NULL;
    while (current != NULL) {
        if (current->value % 2 == 0) {
            if (prev == NULL) {
                list->head = current->next;
            } else {
                prev->next = current->next;
            }
            free(current);
            count++;
        } else {
            prev = current;
        }
        current = current->next;
    }
    return count;
}

void printList(LinkedList* list) {
    Node* current = list->head;
    while (current != NULL) {
        printf("%d ", current->value);
        current = current->next;
    }
    printf("\n");
}

int main() {
    srand(time(NULL));
    LinkedList list;
    list.head = NULL;

    for (int i = 0; i < 10; i++) {
        insert(&list, rand() % 100);
    }

    printf("Original List: ");
    printList(&list);

    int removedCount = removeEven(&list);

    printf("List after removing even numbers: ");
    printList(&list);

    printf("Number of removed even numbers: %d\n", removedCount);

    return 0;
}