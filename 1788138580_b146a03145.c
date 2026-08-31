```c
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
#define MAX_INSTANCES 1

typedef struct Singleton {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int instance_count = 0;
    if (instance_count < MAX_INSTANCES) {
        instance_count++;
        instance.data = rand() % 100;
    }
    return &instance;
}

// Factory Pattern
typedef struct Shape {
    virtual void draw() = 0;
} Shape;

typedef struct Circle : public Shape {
    void draw() {
        printf("Drawing Circle\n");
    }
} Circle;

typedef struct Square : public Shape {
    void draw() {
        printf("Drawing Square\n");
    }
} Square;

Shape* createShape(char shape_type) {
    if (shape_type == 'C') {
        return (Shape*) malloc(sizeof(Circle));
    } else if (shape_type == 'S') {
        return (Shape*) malloc(sizeof(Square));
    } else {
        return NULL;
    }
}

int main() {
    srand(time(NULL));

    // Singleton Pattern Usage
    Singleton* singletonInstance = getInstance();
    printf("Singleton Data: %d\n", singletonInstance->data);

    // Factory Pattern Usage
    char shape_type = rand() % 2 == 0 ? 'C' : 'S';
    Shape* shape = createShape(shape_type);
    if (shape) {
        shape->draw();
        free(shape);
    } else {
        printf("Invalid shape type\n");
    }

    return 0;
}
```