#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define SINGLETON_INSTANCE(type, instance_name) \
    static type *instance_name = NULL; \
    type *get_##instance_name() { \
        if (instance_name == NULL) { \
            instance_name = (type *)malloc(sizeof(type)); \
            if (instance_name == NULL) { \
                exit(1); \
            } \
            instance_name->init(); \
        } \
        return instance_name; \
    } \
    void destroy_##instance_name() { \
        if (instance_name != NULL) { \
            free(instance_name); \
            instance_name = NULL; \
        } \
    }

struct RandomGenerator {
    int min;
    int max;
    RandomGenerator(int min, int max) : min(min), max(max) {}
    int generate() {
        return min + rand() % (max - min + 1);
    }
    void init() {}
};

SINGLETON_INSTANCE(RandomGenerator, randomGeneratorInstance)

int main() {
    srand(time(NULL));
    RandomGenerator *generator = get_randomGeneratorInstance();
    printf("Random number between 1 and 100: %d\n", generator->generate());
    destroy_randomGeneratorInstance();
    return 0;
}