#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_OBJECTS 10

typedef struct {
    int data;
    int used;
} Object;

Object objects[MAX_OBJECTS];

Object* getObject() {
    for (int i = 0; i < MAX_OBJECTS; i++) {
        if (!objects[i].used) {
            objects[i].used = 1;
            return &objects[i];
        }
    }
    return NULL;
}

void freeObject(Object* obj) {
    obj->used = 0;
}

// Strategy Design Pattern
typedef struct {
    void (*generate)(void);
} Generator;

void generateRandomNumber() {
    printf("Random Number: %d\n", rand() % 100);
}

void generateFibonacci() {
    int a = 0, b = 1, c = 0;
    for (int i = 0; i < 10; i++) {
        printf("%d ", a);
        c = a + b;
        a = b;
        b = c;
    }
    printf("\n");
}

Generator generators[2] = {
    {generateRandomNumber},
    {generateFibonacci}
};

// Factory Design Pattern
typedef struct {
    Generator* (*createGenerator)(int);
} GeneratorFactory;

Generator* createRandomNumberGenerator(int type) {
    return &generators[0];
}

Generator* createFibonacciGenerator(int type) {
    return &generators[1];
}

GeneratorFactory factory = {
    {createRandomNumberGenerator},
    {createFibonacciGenerator}
};

int main() {
    srand(time(NULL));

    for (int i = 0; i < 3; i++) {
        Object* obj = getObject();
        if (obj != NULL) {
            Generator* generator = factory.createGenerator(rand() % 2);
            generator->generate();
            freeObject(obj);
        }
    }

    return 0;
}