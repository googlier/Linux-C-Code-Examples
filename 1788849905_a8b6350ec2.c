#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX 100

// Singleton instance
int* singletonInstance = NULL;

// Singleton method to get instance
int* getInstance() {
    if (singletonInstance == NULL) {
        singletonInstance = (int*)malloc(sizeof(int));
        *singletonInstance = rand() % MAX;
    }
    return singletonInstance;
}

// Factory Design Pattern
typedef struct {
    void (*printValue)();
} Shape;

void printCircleValue() {
    int* instance = getInstance();
    printf("Circle value: %d\n", *instance);
}

void printSquareValue() {
    int* instance = getInstance();
    printf("Square value: %d\n", *instance);
}

Shape* createShape(char* shapeType) {
    if (strcmp(shapeType, "circle") == 0) {
        Shape* circle = (Shape*)malloc(sizeof(Shape));
        circle->printValue = printCircleValue;
        return circle;
    } else if (strcmp(shapeType, "square") == 0) {
        Shape* square = (Shape*)malloc(sizeof(Shape));
        square->printValue = printSquareValue;
        return square;
    }
    return NULL;
}

int main() {
    srand(time(0));

    char shapeType[10];
    printf("Enter shape type (circle/square): ");
    scanf("%s", shapeType);

    Shape* shape = createShape(shapeType);
    if (shape != NULL) {
        shape->printValue();
        free(shape);
    } else {
        printf("Invalid shape type\n");
    }

    return 0;
}