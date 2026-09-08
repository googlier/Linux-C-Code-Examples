#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void* FactoryMethod(char* shapeType) {
    if (strcmp(shapeType, "circle") == 0) {
        return malloc(sizeof(int));
    } else if (strcmp(shapeType, "square") == 0) {
        return malloc(sizeof(int)*2);
    }
    return NULL;
}

void* SingletonGetInstance() {
    static void* instance = NULL;
    if (instance == NULL) {
        instance = FactoryMethod("circle");
    }
    return instance;
}

int main() {
    srand(time(0));
    int choice = rand() % 2;
    char* shapeType = choice ? "circle" : "square";
    void* shape = FactoryMethod(shapeType);
    if (shapeType == "circle") {
        printf("Circle created\n");
    } else if (shapeType == "square") {
        printf("Square created\n");
    }
    void* singleton = SingletonGetInstance();
    printf("Singleton instance created\n");
    free(shape);
    free(singleton);
    return 0;
}