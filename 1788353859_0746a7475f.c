#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton design pattern
typedef struct {
    int value;
    int (*get_value)(void);
} Singleton;

Singleton* get_singleton_instance(void) {
    static Singleton instance;
    static int initialized = 0;

    if (!initialized) {
        instance.value = rand() % 100;
        instance.get_value = &instance.value;
        initialized = 1;
    }

    return &instance;
}

// Strategy design pattern
typedef struct {
    void (*operation)(void);
} Strategy;

void operation_a(void) {
    printf("Operation A\n");
}

void operation_b(void) {
    printf("Operation B\n");
}

Strategy* get_strategy(char* type) {
    if (strcmp(type, "A") == 0) {
        return (Strategy*)&operation_a;
    } else if (strcmp(type, "B") == 0) {
        return (Strategy*)&operation_b;
    }
    return NULL;
}

int main(void) {
    srand(time(NULL));

    Singleton* singleton = get_singleton_instance();
    printf("Singleton value: %d\n", singleton->get_value());

    Strategy* strategy = get_strategy("A");
    if (strategy) {
        strategy->operation();
    }

    return 0;
}