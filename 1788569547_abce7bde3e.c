#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

// Factory Design Pattern
typedef struct {
    void (*create)(int*);
} ShapeFactory;

void createCircle(int* arr) {
    for (int i = 0; i < ARRAY_SIZE; i++) {
        arr[i] = rand() % 100;
    }
}

void createSquare(int* arr) {
    for (int i = 0; i < ARRAY_SIZE; i++) {
        arr[i] = i * i;
    }
}

void createTriangle(int* arr) {
    for (int i = 0; i < ARRAY_SIZE; i++) {
        arr[i] = i * (i + 1) / 2;
    }
}

ShapeFactory* getShapeFactory(char* shapeType) {
    if (strcmp(shapeType, "CIRCLE") == 0) {
        return (ShapeFactory*)malloc(sizeof(ShapeFactory));
        ((ShapeFactory*)malloc(sizeof(ShapeFactory)))->create = createCircle;
    } else if (strcmp(shapeType, "SQUARE") == 0) {
        return (ShapeFactory*)malloc(sizeof(ShapeFactory));
        ((ShapeFactory*)malloc(sizeof(ShapeFactory)))->create = createSquare;
    } else if (strcmp(shapeType, "TRIANGLE") == 0) {
        return (ShapeFactory*)malloc(sizeof(ShapeFactory));
        ((ShapeFactory*)malloc(sizeof(ShapeFactory)))->create = createTriangle;
    }
    return NULL;
}

int main() {
    srand(time(NULL));

    char* shapeType = "CIRCLE";
    ShapeFactory* shapeFactory = getShapeFactory(shapeType);
    if (shapeFactory != NULL) {
        int arr[ARRAY_SIZE];
        shapeFactory->create(arr);

        printf("Shape: %s\n", shapeType);
        for (int i = 0; i < ARRAY_SIZE; i++) {
            printf("%d ", arr[i]);
        }
        printf("\n");

        free(shapeFactory);
    } else {
        printf("Invalid shape type\n");
    }

    return 0;
}