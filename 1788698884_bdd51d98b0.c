#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void* malloc_or_fail(size_t size) {
    void* ptr = malloc(size);
    if (!ptr) {
        fprintf(stderr, "Memory allocation failed\n");
        exit(EXIT_FAILURE);
    }
    return ptr;
}

typedef struct Node {
    int value;
    struct Node* next;
} Node;

typedef struct {
    Node* head;
} LinkedList;

void init_list(LinkedList* list) {
    list->head = NULL;
}

void add_node(LinkedList* list, int value) {
    Node* new_node = malloc_or_fail(sizeof(Node));
    new_node->value = value;
    new_node->next = list->head;
    list->head = new_node;
}

void print_list(LinkedList* list) {
    Node* current = list->head;
    while (current) {
        printf("%d -> ", current->value);
        current = current->next;
    }
    printf("NULL\n");
}

void free_list(LinkedList* list) {
    Node* current = list->head;
    while (current) {
        Node* next = current->next;
        free(current);
        current = next;
    }
    list->head = NULL;
}

int main() {
    srand(time(NULL));
    LinkedList list;
    init_list(&list);

    for (int i = 0; i < 10; i++) {
        int value = rand() % 100;
        add_node(&list, value);
    }

    print_list(&list);

    free_list(&list);

    return 0;
}