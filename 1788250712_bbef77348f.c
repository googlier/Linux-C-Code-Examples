#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define SingletonClass(class_name) \
    static class_name* instance = NULL; \
    class_name* get_instance() { \
        if (instance == NULL) { \
            instance = (class_name*)malloc(sizeof(class_name)); \
        } \
        return instance; \
    } \
    void free_instance() { \
        if (instance != NULL) { \
            free(instance); \
            instance = NULL; \
        } \
    }

typedef struct {
    int value;
} RandomNumberGenerator;

SingletonClass(RandomNumberGenerator);

int generate_random_number(int min, int max) {
    return min + rand() % (max - min + 1);
}

int main() {
    srand(time(0));
    RandomNumberGenerator* rng = get_instance();
    rng->value = generate_random_number(1, 100);
    printf("Random Number: %d\n", rng->value);
    free_instance();
    return 0;
}