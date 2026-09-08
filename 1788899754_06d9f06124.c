#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void* allocate_memory(size_t size) {
    void* ptr = malloc(size);
    if (!ptr) {
        fprintf(stderr, "Memory allocation failed\n");
        exit(1);
    }
    return ptr;
}

typedef struct Node {
    int data;
    struct Node* next;
} Node;

typedef struct LinkedList {
    Node* head;
} LinkedList;

LinkedList* create_linked_list() {
    LinkedList* list = (LinkedList*)allocate_memory(sizeof(LinkedList));
    list->head = NULL;
    return list;
}

void insert_at_head(LinkedList* list, int data) {
    Node* new_node = (Node*)allocate_memory(sizeof(Node));
    new_node->data = data;
    new_node->next = list->head;
    list->head = new_node;
}

void print_list(LinkedList* list) {
    Node* current = list->head;
    while (current != NULL) {
        printf("%d ", current->data);
        current = current->next;
    }
    printf("\n");
}

void free_list(LinkedList* list) {
    Node* current = list->head;
    while (current != NULL) {
        Node* next = current->next;
        free(current);
        current = next;
    }
    free(list);
}

int main() {
    srand(time(NULL));
    LinkedList* list = create_linked_list();
    for (int i = 0; i < 10; i++) {
        insert_at_head(list, rand() % 100);
    }
    print_list(list);
    free_list(list);
    return 0;
}