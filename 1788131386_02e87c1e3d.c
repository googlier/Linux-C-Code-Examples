```c
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM 100

// Singleton Design Pattern
struct RandomGenerator {
    int number;
};

struct RandomGenerator* RandomGenerator_getInstance() {
    static struct RandomGenerator instance;
    static int initialized = 0;

    if (!initialized) {
        srand(time(NULL));
        instance.number = rand() % MAX_NUM;
        initialized = 1;
    }

    return &instance;
}

int main() {
    struct RandomGenerator* generator = RandomGenerator_getInstance();
    printf("Random number: %d\n", generator->number);
    return 0;
}
```