#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct Node {
    int data;
    struct Node* next;
} Node;

typedef struct LinkedList {
    Node* head;
} LinkedList;

void append(LinkedList* list, int data) {
    Node* new_node = (Node*)malloc(sizeof(Node));
    new_node->data = data;
    new_node->next = NULL;
    if (list->head == NULL) {
        list->head = new_node;
        return;
    }
    Node* last = list->head;
    while (last->next != NULL) {
        last = last->next;
    }
    last->next = new_node;
}

void print_list(LinkedList* list) {
    Node* current = list->head;
    while (current != NULL) {
        printf("%d ", current->data);
        current = current->next;
    }
    printf("\n");
}

void swap_nodes(LinkedList* list, int x, int y) {
    if (x == y) return;

    Node* prevX = NULL, *currentX = list->head;
    while (currentX && currentX->data != x) {
        prevX = currentX;
        currentX = currentX->next;
    }

    Node* prevY = NULL, *currentY = list->head;
    while (currentY && currentY->data != y) {
        prevY = currentY;
        currentY = currentY->next;
    }

    if (currentX == NULL || currentY == NULL) return;

    if (prevX != NULL) prevX->next = currentY;
    else list->head = currentY;

    if (prevY != NULL) prevY->next = currentX;
    else list->head = currentX;

    Node* temp = currentX->next;
    currentX->next = currentY->next;
    currentY->next = temp;
}

int main() {
    srand(time(NULL));
    LinkedList list;
    list.head = NULL;

    for (int i = 0; i < 10; i++) {
        append(&list, rand() % 100);
    }

    printf("Original list: ");
    print_list(&list);

    int x = rand() % 100, y = rand() % 100;
    swap_nodes(&list, x, y);

    printf("List after swapping %d and %d: ", x, y);
    print_list(&list);

    return 0;
}