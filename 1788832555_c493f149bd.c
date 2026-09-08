#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Factory Pattern
typedef struct {
    void (*create) (void);
} Shape;

void createCircle(void) {
    printf("Circle created\n");
}

void createSquare(void) {
    printf("Square created\n");
}

Shape shapes[] = {{createCircle}, {createSquare}};

// Singleton Pattern
static Shape *instance = NULL;
Shape* getInstance() {
    if(instance == NULL) {
        instance = &shapes[rand() % 2];
    }
    return instance;
}

int main() {
    srand(time(NULL));
    Shape* myShape = getInstance();
    myShape->create();
    return 0;
}