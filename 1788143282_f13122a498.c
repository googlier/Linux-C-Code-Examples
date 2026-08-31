```c
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

typedef struct {
    int data;
    struct Node* next;
} Node;

typedef struct {
    Node* head;
} LinkedList;

void push(LinkedList* list, int data) {
    Node* new_node = (Node*)malloc(sizeof(Node));
    new_node->data = data;
    new_node->next = list->head;
    list->head = new_node;
}

int pop(LinkedList* list) {
    if (list->head == NULL) {
        return -1;
    }
    Node* temp = list->head;
    int data = temp->data;
    list->head = temp->next;
    free(temp);
    return data;
}

LinkedList* create_list() {
    LinkedList* list = (LinkedList*)malloc(sizeof(LinkedList));
    list->head = NULL;
    return list;
}

void destroy_list(LinkedList* list) {
    Node* current = list->head;
    while (current != NULL) {
        Node* next = current->next;
        free(current);
        current = next;
    }
    free(list);
}

int main() {
    srand(time(0));
    LinkedList* list = create_list();
    for (int i = 0; i < 10; i++) {
        push(list, rand() % 100);
    }
    printf("Popped value: %d\n", pop(list));
    destroy_list(list);
    return 0;
}
```