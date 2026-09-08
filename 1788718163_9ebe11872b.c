#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int value;
    struct Node* next;
} Node;

typedef struct {
    Node* head;
    Node* tail;
    int size;
} LinkedList;

void init(LinkedList* list) {
    list->head = NULL;
    list->tail = NULL;
    list->size = 0;
}

void insert(LinkedList* list, int value) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->value = value;
    newNode->next = NULL;

    if (list->tail != NULL) {
        list->tail->next = newNode;
    }
    list->tail = newNode;

    if (list->head == NULL) {
        list->head = newNode;
    }

    list->size++;
}

void printList(LinkedList* list) {
    Node* current = list->head;
    while (current != NULL) {
        printf("%d -> ", current->value);
        current = current->next;
    }
    printf("NULL\n");
}

void delete(LinkedList* list, int value) {
    Node* current = list->head;
    Node* prev = NULL;

    while (current != NULL) {
        if (current->value == value) {
            if (prev == NULL) {
                list->head = current->next;
            } else {
                prev->next = current->next;
            }

            if (current->next == NULL) {
                list->tail = prev;
            }

            free(current);
            list->size--;
            return;
        }

        prev = current;
        current = current->next;
    }
}

int main() {
    LinkedList list;
    init(&list);

    srand(time(NULL));
    for (int i = 0; i < 10; i++) {
        insert(&list, rand() % 100);
    }

    printf("Original List: ");
    printList(&list);

    delete(&list, rand() % 100);

    printf("List after deletion: ");
    printList(&list);

    return 0;
}