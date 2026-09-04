#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM 100

typedef struct {
    int value;
} Element;

typedef struct Node {
    Element data;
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

void printList(LinkedList* list) {
    Node* current = list->head;
    while (current != NULL) {
        printf("%d ", current->data.value);
        current = current->next;
    }
    printf("\n");
}

int search(LinkedList* list, int value) {
    Node* current = list->head;
    while (current != NULL) {
        if (current->data.value == value) {
            return 1;
        }
        current = current->next;
    }
    return 0;
}

void delete(LinkedList* list, int value) {
    Node* current = list->head;
    Node* prev = NULL;
    while (current != NULL) {
        if (current->data.value == value) {
            if (prev == NULL) {
                list->head = current->next;
            } else {
                prev->next = current->next;
            }
            free(current);
            return;
        }
        prev = current;
        current = current->next;
    }
}

int main() {
    srand(time(NULL));
    LinkedList list;
    initList(&list);
    for (int i = 0; i < MAX_NUM; i++) {
        insert(&list, rand() % MAX_NUM);
    }
    printList(&list);
    int searchValue = rand() % MAX_NUM;
    printf("Searching for %d: %s\n", searchValue, search(&list, searchValue) ? "Found" : "Not Found");
    delete(&list, searchValue);
    printList(&list);
    return 0;
}