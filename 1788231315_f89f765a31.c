#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

// Singleton Design Pattern
#define Singleton(Class, ...) \
typedef struct Class Class; \
Class* Class##Instance = NULL; \
Class* Get##Class(void) { \
    if (Class##Instance == NULL) { \
        Class##Instance = malloc(sizeof(Class)); \
        if (Class##Instance != NULL) { \
            Class##Instance->init(__VA_ARGS__); \
        } \
    } \
    return Class##Instance; \
} \
void Class##Free(void) { \
    if (Class##Instance != NULL) { \
        free(Class##Instance); \
        Class##Instance = NULL; \
    } \
} \
struct Class { \
    void (*init)(__VA_ARGS__); \
    void (*print)(void); \
}

typedef struct NumberGenerator {
    int* numbers;
    int count;
} NumberGenerator;

Singleton(NumberGenerator, int count)

void NumberGenerator_init(NumberGenerator* self, int count) {
    self->count = count;
    self->numbers = malloc(self->count * sizeof(int));
    srand(time(NULL));
    for (int i = 0; i < self->count; i++) {
        self->numbers[i] = rand() % 100;
    }
}

void NumberGenerator_print(NumberGenerator* self) {
    for (int i = 0; i < self->count; i++) {
        printf("%d ", self->numbers[i]);
    }
    printf("\n");
}

int main(void) {
    NumberGenerator* ng = GetNumberGenerator(SIZE);
    ng->print(ng);
    NumberGeneratorFree();
    return 0;
}