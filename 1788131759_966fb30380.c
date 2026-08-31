```c
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int data;
} Node;

typedef struct {
    Node *nodes;
    int size;
} Array;

Array* create_array(int size) {
    Array *array = (Array*) malloc(sizeof(Array));
    array->nodes = (Node*) malloc(size * sizeof(Node));
    array->size = size;
    return array;
}

void add_node(Array *array, Node node) {
    array->nodes[array->size] = node;
    array->size++;
}

Node remove_node(Array *array, int index) {
    Node removed = array->nodes[index];
    for (int i = index; i < array->size - 1; i++) {
        array->nodes[i] = array->nodes[i + 1];
    }
    array->size--;
    return removed;
}

void print_array(Array *array) {
    for (int i = 0; i < array->size; i++) {
        printf("%d ", array->nodes[i].data);
    }
    printf("\n");
}

int main() {
    srand(time(0));
    Array *array = create_array(5);
    for (int i = 0; i < 5; i++) {
        Node node = {rand() % 100};
        add_node(array, node);
    }
    print_array(array);
    remove_node(array, 2);
    print_array(array);
    free(array->nodes);
    free(array);
    return 0;
}
```