#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int value;
} Box;

Box* create_box(int value) {
    Box* box = (Box*)malloc(sizeof(Box));
    box->value = value;
    return box;
}

void destroy_box(Box* box) {
    free(box);
}

int box_value(Box* box) {
    return box->value;
}

void swap_box(Box* a, Box* b) {
    int temp = a->value;
    a->value = b->value;
    b->value = temp;
}

typedef struct {
    Box* box;
} BoxContainer;

BoxContainer* create_box_container(Box* box) {
    BoxContainer* container = (BoxContainer*)malloc(sizeof(BoxContainer));
    container->box = box;
    return container;
}

void destroy_box_container(BoxContainer* container) {
    destroy_box(container->box);
    free(container);
}

Box* box_container_box(BoxContainer* container) {
    return container->box;
}

void print_box(Box* box) {
    printf("Box value: %d\n", box_value(box));
}

int main() {
    srand(time(NULL));

    Box* box1 = create_box(rand() % 100);
    Box* box2 = create_box(rand() % 100);

    print_box(box1);
    print_box(box2);

    swap_box(box1, box2);

    print_box(box1);
    print_box(box2);

    destroy_box(box1);
    destroy_box(box2);

    return 0;
}