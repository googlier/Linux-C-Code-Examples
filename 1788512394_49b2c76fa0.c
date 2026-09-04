#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_NAME_LENGTH 100

typedef struct Node {
    char name[MAX_NAME_LENGTH];
    struct Node* next;
} Node;

typedef struct {
    Node* head;
} List;

void initList(List* list) {
    list->head = NULL;
}

void addNode(List* list, char* name) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    strcpy(newNode->name, name);
    newNode->next = list->head;
    list->head = newNode;
}

void printList(List* list) {
    Node* current = list->head;
    while (current != NULL) {
        printf("%s\n", current->name);
        current = current->next;
    }
}

void freeList(List* list) {
    Node* current = list->head;
    Node* next;
    while (current != NULL) {
        next = current->next;
        free(current);
        current = next;
    }
    list->head = NULL;
}

int main() {
    srand(time(NULL));
    List list;
    initList(&list);

    for (int i = 0; i < 10; i++) {
        char name[MAX_NAME_LENGTH];
        snprintf(name, MAX_NAME_LENGTH, "Name%d", rand() % 100);
        addNode(&list, name);
    }

    printf("Original List:\n");
    printList(&list);

    freeList(&list);

    return 0;
}