#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int initialized = 0;
    if (!initialized) {
        instance.data = rand() % 100;
        initialized = 1;
    }
    return &instance;
}

// Factory Method Design Pattern
typedef struct {
    void (*generate)(int);
} Shape;

void Circle(int size) {
    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            if (abs(i - size / 2) + abs(j - size / 2) <= size / 2) {
                printf("* ");
            } else {
                printf("  ");
            }
        }
        printf("\n");
    }
}

void Square(int size) {
    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            printf("* ");
        }
        printf("\n");
    }
}

Shape* createShape(const char* type) {
    if (strcmp(type, "Circle") == 0) {
        Shape* shape = malloc(sizeof(Shape));
        shape->generate = Circle;
        return shape;
    } else if (strcmp(type, "Square") == 0) {
        Shape* shape = malloc(sizeof(Shape));
        shape->generate = Square;
        return shape;
    } else {
        return NULL;
    }
}

int main() {
    srand(time(NULL));
    Singleton* singleton = getInstance();
    printf("Singleton Data: %d\n", singleton->data);

    char shapeType[10];
    printf("Enter Shape Type (Circle/Square): ");
    scanf("%s", shapeType);

    Shape* shape = createShape(shapeType);
    if (shape) {
        shape->generate(10);
        free(shape);
    } else {
        printf("Invalid Shape Type\n");
    }

    return 0;
}