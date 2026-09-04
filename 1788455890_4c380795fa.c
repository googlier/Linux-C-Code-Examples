#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int value;
} Box;

typedef struct Node {
    Box data;
    struct Node* next;
} Node;

typedef struct {
    Node* head;
} LinkedList;

void initList(LinkedList* list) {
    list->head = NULL;
}

void insertNode(LinkedList* list, Box value) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->data = value;
    newNode->next = list->head;
    list->head = newNode;
}

Box removeNode(LinkedList* list) {
    if (list->head == NULL) {
        Box nullBox = {0};
        return nullBox;
    }
    Box value = list->head->data;
    Node* temp = list->head;
    list->head = list->head->next;
    free(temp);
    return value;
}

void printList(LinkedList* list) {
    Node* current = list->head;
    while (current != NULL) {
        printf("%d ", current->data.value);
        current = current->next;
    }
    printf("\n");
}

int main() {
    srand(time(0));
    LinkedList list;
    initList(&list);

    for (int i = 0; i < 10; i++) {
        Box box = {rand() % 100};
        insertNode(&list, box);
    }

    printf("List before removal:\n");
    printList(&list);

    for (int i = 0; i < 5; i++) {
        Box removedBox = removeNode(&list);
        printf("Removed: %d\n", removedBox.value);
    }

    printf("List after removal:\n");
    printList(&list);

    return 0;
}