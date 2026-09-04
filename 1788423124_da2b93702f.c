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

typedef struct {
    Box* box;
} BoxContainer;

BoxContainer* create_box_container() {
    BoxContainer* container = (BoxContainer*)malloc(sizeof(BoxContainer));
    container->box = create_box(rand() % 100);
    return container;
}

void destroy_box_container(BoxContainer* container) {
    destroy_box(container->box);
    free(container);
}

int get_box_value(Box* box) {
    return box->value;
}

int main() {
    srand(time(NULL));
    BoxContainer* container = create_box_container();
    printf("Box value: %d\n", get_box_value(container->box));
    destroy_box_container(container);
    return 0;
}