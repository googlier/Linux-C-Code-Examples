#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

// Factory Pattern
typedef struct {
    void (*generate)(int*);
} Shape;

void generateCircle(int* array) {
    for (int i = 0; i < ARRAY_SIZE; i++) {
        array[i] = rand() % 100;
    }
}

void generateSquare(int* array) {
    for (int i = 0; i < ARRAY_SIZE; i++) {
        array[i] = rand() % 100 + 100;
    }
}

Shape shapes[] = {
    {generateCircle},
    {generateSquare}
};

// Singleton Pattern
Shape* getShape(char* shapeType) {
    static Shape* instance = NULL;
    if (instance == NULL) {
        if (strcmp(shapeType, "Circle") == 0) {
            instance = &shapes[0];
        } else if (strcmp(shapeType, "Square") == 0) {
            instance = &shapes[1];
        }
    }
    return instance;
}

int main() {
    srand(time(NULL));
    int* array = (int*)malloc(ARRAY_SIZE * sizeof(int));
    Shape* shape = getShape("Circle");
    shape->generate(array);

    for (int i = 0; i < ARRAY_SIZE; i++) {
        printf("%d ", array[i]);
    }

    free(array);
    return 0;
}