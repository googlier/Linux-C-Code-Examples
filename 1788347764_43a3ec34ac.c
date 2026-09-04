#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

// Factory Design Pattern
typedef struct {
    int (*create)();
} Factory;

Factory* createFactory(int type) {
    Factory* factory = (Factory*)malloc(sizeof(Factory));
    if (type == 0) {
        factory->create = (int(*)())malloc(sizeof(int));
        *factory->create = 42;
    } else if (type == 1) {
        factory->create = (int(*)())malloc(sizeof(int));
        *factory->create = 17;
    } else {
        factory->create = (int(*)())malloc(sizeof(int));
        *factory->create = 23;
    }
    return factory;
}

int main() {
    srand(time(NULL));
    int type = rand() % 3;
    Factory* factory = createFactory(type);
    int result = factory->create;
    printf("Result: %d\n", result);
    free(factory->create);
    free(factory);
    return 0;
}