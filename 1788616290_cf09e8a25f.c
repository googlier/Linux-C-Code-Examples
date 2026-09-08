#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    instance.data = rand() % 100;
    return &instance;
}

// Factory Design Pattern
typedef struct {
    void (*generate)(void);
} Shape;

typedef struct {
    int side;
} Square;

void generateSquare(void) {
    Square *s = (Square *)malloc(sizeof(Square));
    s->side = rand() % 10;
    printf("Square side: %d\n", s->side);
    free(s);
}

Shape shapes[] = {
    {generateSquare},
};

void factory(int type) {
    if (type < 0 || type >= sizeof(shapes) / sizeof(shapes[0])) {
        printf("Invalid shape type\n");
        return;
    }
    shapes[type].generate();
}

int main() {
    srand(time(0));
    Singleton *singleton = getInstance();
    printf("Singleton data: %d\n", singleton->data);
    factory(rand() % 2);
    return 0;
}