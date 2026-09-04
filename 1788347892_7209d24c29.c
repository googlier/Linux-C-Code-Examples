#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

typedef struct Node {
    int data;
    struct Node* next;
} Node;

typedef struct {
    Node* head;
} LinkedList;

void initLinkedList(LinkedList* list) {
    list->head = NULL;
}

void insert(LinkedList* list, int data) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->data = data;
    newNode->next = list->head;
    list->head = newNode;
}

void printList(LinkedList* list) {
    Node* current = list->head;
    while (current != NULL) {
        printf("%d ", current->data);
        current = current->next;
    }
    printf("\n");
}

void deleteList(LinkedList* list) {
    Node* current = list->head;
    Node* next;
    while (current != NULL) {
        next = current->next;
        free(current);
        current = next;
    }
    list->head = NULL;
}

void* factory(const char* type, ...) {
    if (strcmp(type, "LinkedList") == 0) {
        LinkedList* list = (LinkedList*)malloc(sizeof(LinkedList));
        initLinkedList(list);
        return list;
    }
    return NULL;
}

void* decorator(void* obj, const char* type, ...) {
    if (strcmp(type, "PrintDecorator") == 0) {
        LinkedList* list = (LinkedList*)obj;
        void (*print)(LinkedList*);
        va_list args;
        va_start(args, type);
        print = va_arg(args, void (*)(LinkedList*));
        va_end(args);
        return print;
    }
    return NULL;
}

int main() {
    srand(time(NULL));

    LinkedList* list = (LinkedList*)factory("LinkedList");
    for (int i = 0; i < SIZE; i++) {
        insert(list, rand() % 100);
    }

    void (*print)(LinkedList*) = (void (*)(LinkedList*))decorator(list, "PrintDecorator", printList);
    print(list);

    deleteList(list);
    return 0;
}