#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
#define SINGLETON

#ifdef SINGLETON
typedef struct {
    int data;
} Singleton;

Singleton* getInstance(int value) {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = value;
    }
    return instance;
}
#endif

// Factory Pattern
typedef struct {
    void (*print)(int);
} Shape;

void printCircle(int radius) {
    printf("Circle with radius %d\n", radius);
}

void printSquare(int side) {
    printf("Square with side %d\n", side);
}

Shape* createShape(char type, int param) {
    if (type == 'c') {
        return (Shape*)&printCircle;
    } else if (type == 's') {
        return (Shape*)&printSquare;
    }
    return NULL;
}

int main() {
    srand(time(NULL));

#ifdef SINGLETON
    Singleton* instance = getInstance(42);
    printf("Singleton data: %d\n", instance->data);
#endif

    Shape* shape = createShape(rand() % 2 == 0 ? 'c' : 's', rand());
    (*shape)(rand());

    return 0;
}