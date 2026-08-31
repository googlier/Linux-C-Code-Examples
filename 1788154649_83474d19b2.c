#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

typedef struct {
    int data[ARRAY_SIZE];
    int count;
} Container;

typedef struct {
    Container *container;
    int (*add)(Container *, int);
    int (*remove)(Container *, int);
} Strategy;

int add_to_container(Container *container, int value) {
    if (container->count < ARRAY_SIZE) {
        container->data[container->count++] = value;
        return 1;
    }
    return 0;
}

int remove_from_container(Container *container, int value) {
    for (int i = 0; i < container->count; i++) {
        if (container->data[i] == value) {
            for (int j = i; j < container->count - 1; j++) {
                container->data[j] = container->data[j + 1];
            }
            container->count--;
            return 1;
        }
    }
    return 0;
}

Strategy create_strategy(int strategy_type) {
    Strategy strategy;
    Container *container = (Container *)malloc(sizeof(Container));
    container->count = 0;

    switch (strategy_type) {
        case 1:
            strategy.add = add_to_container;
            strategy.remove = remove_from_container;
            break;
        // Add more strategies here
        default:
            free(container);
            exit(1);
    }

    strategy.container = container;
    return strategy;
}

int main() {
    srand(time(NULL));

    Strategy strategy = create_strategy(1);

    for (int i = 0; i < 15; i++) {
        int value = rand() % 100;
        if (strategy.add(strategy.container, value)) {
            printf("Added %d to container\n", value);
        } else {
            printf("Container full, could not add %d\n", value);
        }
    }

    for (int i = 0; i < 5; i++) {
        int value = rand() % 100;
        if (strategy.remove(strategy.container, value)) {
            printf("Removed %d from container\n", value);
        } else {
            printf("Could not remove %d from container\n", value);
        }
    }

    free(strategy.container);

    return 0;
}