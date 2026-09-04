#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

typedef struct {
    int data[ARRAY_SIZE];
} Container;

Container* create_container() {
    Container* container = (Container*)malloc(sizeof(Container));
    srand(time(0));
    for (int i = 0; i < ARRAY_SIZE; i++) {
        container->data[i] = rand() % 100;
    }
    return container;
}

int get_sum(Container* container) {
    int sum = 0;
    for (int i = 0; i < ARRAY_SIZE; i++) {
        sum += container->data[i];
    }
    return sum;
}

void free_container(Container* container) {
    free(container);
}

int main() {
    Container* my_container = create_container();
    int total_sum = get_sum(my_container);
    free_container(my_container);
    printf("Total Sum: %d\n", total_sum);
    return 0;
}