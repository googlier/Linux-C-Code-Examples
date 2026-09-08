#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int data;
    struct Singleton* instance;
} Singleton;

Singleton* getInstance(int data) {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = data;
        instance->instance = instance;
    }
    return instance;
}

// Factory Design Pattern
typedef struct Shape {
    void (*draw)(void);
} Shape;

typedef struct Circle {
    void draw(void) {
        printf("Drawing Circle\n");
    }
} Circle;

typedef struct Square {
    void draw(void) {
        printf("Drawing Square\n");
    }
} Square;

Shape* createShape(char* shapeType) {
    if (strcmp(shapeType, "CIRCLE") == 0) {
        return (Shape*)malloc(sizeof(Circle));
    } else if (strcmp(shapeType, "SQUARE") == 0) {
        return (Shape*)malloc(sizeof(Square));
    }
    return NULL;
}

// Strategy Design Pattern
typedef struct Strategy {
    void (*execute)(void);
} Strategy;

typedef struct Context {
    Strategy* strategy;
} Context;

void executeStrategy(Context* context) {
    context->strategy->execute();
}

int main() {
    srand(time(0));
    int data = rand() % 100;
    Singleton* singleton = getInstance(data);
    printf("Singleton Data: %d\n", singleton->data);

    char shapeType[10];
    printf("Enter shape type (CIRCLE/SQUARE): ");
    scanf("%s", shapeType);
    Shape* shape = createShape(shapeType);
    if (shape != NULL) {
        shape->draw();
        free(shape);
    } else {
        printf("Invalid shape type\n");
    }

    Strategy strategy = {
        .execute = executeStrategy
    };
    Context context = {
        .strategy = &strategy
    };
    context.strategy->execute = executeStrategy;
    context.strategy->execute(&context);

    return 0;
}