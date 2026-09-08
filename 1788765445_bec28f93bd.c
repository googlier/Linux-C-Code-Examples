#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM 100

typedef struct {
    int data[MAX_NUM];
    int size;
} Container;

Container* create_container(int initial_size) {
    Container* c = (Container*)malloc(sizeof(Container));
    c->size = initial_size;
    for (int i = 0; i < initial_size; i++) {
        c->data[i] = rand() % 100;
    }
    return c;
}

void add_element(Container* c, int element) {
    if (c->size >= MAX_NUM) {
        printf("Container is full\n");
        return;
    }
    c->data[c->size++] = element;
}

int remove_element(Container* c, int index) {
    if (index < 0 || index >= c->size) {
        printf("Invalid index\n");
        return -1;
    }
    int removed = c->data[index];
    for (int i = index; i < c->size - 1; i++) {
        c->data[i] = c->data[i + 1];
    }
    c->size--;
    return removed;
}

void print_container(Container* c) {
    for (int i = 0; i < c->size; i++) {
        printf("%d ", c->data[i]);
    }
    printf("\n");
}

int main() {
    srand(time(0));
    Container* my_container = create_container(5);
    add_element(my_container, 10);
    add_element(my_container, 20);
    print_container(my_container);
    remove_element(my_container, 1);
    print_container(my_container);
    free(my_container);
    return 0;
}