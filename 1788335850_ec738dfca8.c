#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int getRandomNumber(int min, int max) {
    return min + rand() % (max - min + 1);
}

void* factoryMethod(const char* type) {
    if (strcmp(type, "circle") == 0) {
        return (void*)malloc(sizeof(int));
    } else if (strcmp(type, "square") == 0) {
        return (void*)malloc(sizeof(int));
    }
    return NULL;
}

void printShape(void* shape) {
    if (shape != NULL) {
        printf("Shape created\n");
    } else {
        printf("Invalid shape type\n");
    }
}

int main() {
    srand(time(NULL));

    const char* shapeType = (rand() % 2 == 0) ? "circle" : "square";
    void* shape = factoryMethod(shapeType);

    printShape(shape);

    free(shape);

    return 0;
}