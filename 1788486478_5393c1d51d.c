#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Factory Design Pattern
typedef struct {
    void (*create)(void);
} Factory;

void createSquare() {
    printf("Square Created\n");
}

void createCircle() {
    printf("Circle Created\n");
}

Factory factories[2] = {{createSquare}, {createCircle}};

int main() {
    srand(time(NULL));
    int shape = rand() % 2;
    factories[shape].create();
    return 0;
}