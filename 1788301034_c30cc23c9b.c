#include <stdio.h>
#include <stdlib.h>
#include <time.h>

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

void initList(List* list) {
    list->head = NULL;
}

void append(List* list, Item item) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->data = item;
    newNode->next = NULL;

    if (list->head == NULL) {
        list->head = newNode;
    } else {
        Node* current = list->head;
        while (current->next != NULL) {
            current = current->next;
        }
        current->next = newNode;
    }
}

Item removeFirst(List* list) {
    if (list->head == NULL) {
        Item emptyItem = {0};
        return emptyItem;
    }

    Node* temp = list->head;
    Item item = temp->data;
    list->head = temp->next;
    free(temp);
    return item;
}

int main() {
    srand(time(NULL));
    List list;
    initList(&list);

    for (int i = 0; i < 10; i++) {
        Item item = {rand() % 100};
        append(&list, item);
    }

    printf("Original List: ");
    Node* current = list.head;
    while (current != NULL) {
        printf("%d ", current->data.value);
        current = current->next;
    }
    printf("\n");

    printf("Removed Item: %d\n", removeFirst(&list).value);

    printf("Updated List: ");
    current = list.head;
    while (current != NULL) {
        printf("%d ", current->data.value);
        current = current->next;
    }
    printf("\n");

    return 0;
}