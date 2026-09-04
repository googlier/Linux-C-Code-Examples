#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM 100

// Factory design pattern
typedef struct {
    int (*create)();
} Factory;

int create_even() {
    return rand() % 2 * 2;
}

int create_odd() {
    return rand() % 2 * 2 + 1;
}

int create_random() {
    return rand() % 2 ? create_even() : create_odd();
}

Factory* get_factory(char* type) {
    if (strcmp(type, "even") == 0) {
        Factory* factory = (Factory*)malloc(sizeof(Factory));
        factory->create = create_even;
        return factory;
    } else if (strcmp(type, "odd") == 0) {
        Factory* factory = (Factory*)malloc(sizeof(Factory));
        factory->create = create_odd;
        return factory;
    } else if (strcmp(type, "random") == 0) {
        Factory* factory = (Factory*)malloc(sizeof(Factory));
        factory->create = create_random;
        return factory;
    }
    return NULL;
}

int main() {
    srand(time(NULL));
    Factory* factory = get_factory("random");
    int num = factory->create();
    printf("Random number: %d\n", num);
    free(factory);
    return 0;
}