#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int value;
} Item;

Item* create_item(int value) {
    Item* item = (Item*)malloc(sizeof(Item));
    item->value = value;
    return item;
}

void destroy_item(Item* item) {
    free(item);
}

typedef struct Node {
    Item* data;
    struct Node* next;
} Node;

typedef struct {
    Node* head;
} List;

List* create_list() {
    List* list = (List*)malloc(sizeof(List));
    list->head = NULL;
    return list;
}

void destroy_list(List* list) {
    Node* current = list->head;
    Node* next;
    while (current != NULL) {
        next = current->next;
        destroy_item(current->data);
        free(current);
        current = next;
    }
    free(list);
}

void append(List* list, Item* item) {
    Node* new_node = (Node*)malloc(sizeof(Node));
    new_node->data = item;
    new_node->next = NULL;
    if (list->head == NULL) {
        list->head = new_node;
    } else {
        Node* current = list->head;
        while (current->next != NULL) {
            current = current->next;
        }
        current->next = new_node;
    }
}

Item* get_first(List* list) {
    if (list->head != NULL) {
        return list->head->data;
    }
    return NULL;
}

int main() {
    srand(time(NULL));
    List* list = create_list();
    for (int i = 0; i < 10; i++) {
        append(list, create_item(rand() % 100));
    }
    Item* first_item = get_first(list);
    if (first_item != NULL) {
        printf("First item value: %d\n", first_item->value);
    }
    destroy_list(list);
    return 0;
}