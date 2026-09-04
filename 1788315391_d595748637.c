#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX 100

typedef struct {
    int value;
} Element;

typedef struct Node {
    Element data;
    struct Node* next;
} Node;

typedef struct {
    Node* head;
    int size;
} LinkedList;

void initList(LinkedList* list) {
    list->head = NULL;
    list->size = 0;
}

void insert(LinkedList* list, Element element) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->data = element;
    newNode->next = list->head;
    list->head = newNode;
    list->size++;
}

int find(LinkedList* list, int value) {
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
    Node* previous = NULL;
    while (current != NULL) {
        if (current->data.value == value) {
            if (previous == NULL) {
                list->head = current->next;
            } else {
                previous->next = current->next;
            }
            free(current);
            list->size--;
            return;
        }
        previous = current;
        current = current->next;
    }
}

void printList(LinkedList* list) {
    Node* current = list->head;
    while (current != NULL) {
        printf("%d -> ", current->data.value);
        current = current->next;
    }
    printf("NULL\n");
}

int main() {
    srand(time(0));
    LinkedList list;
    initList(&list);

    for (int i = 0; i < MAX; i++) {
        Element element = {rand() % 100};
        insert(&list, element);
    }

    printf("Original List:\n");
    printList(&list);

    int searchValue = rand() % 100;
    if (find(&list, searchValue)) {
        printf("Found %d in the list\n", searchValue);
    } else {
        printf("Could not find %d in the list\n", searchValue);
    }

    int deleteValue = rand() % 100;
    delete(&list, deleteValue);
    printf("List after deleting %d:\n", deleteValue);
    printList(&list);

    return 0;
}