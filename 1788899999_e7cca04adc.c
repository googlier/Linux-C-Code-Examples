#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Factory Design Pattern
typedef struct Shape {
    void (*draw)(void);
} Shape;

void drawCircle(void) {
    printf("Drawing a Circle\n");
}

void drawSquare(void) {
    printf("Drawing a Square\n");
}

Shape* createShape(char* shapeType) {
    if (shapeType == NULL) {
        return NULL;
    }
    if (strcmp(shapeType, "circle") == 0) {
        Shape* circle = (Shape*)malloc(sizeof(Shape));
        circle->draw = drawCircle;
        return circle;
    } else if (strcmp(shapeType, "square") == 0) {
        Shape* square = (Shape*)malloc(sizeof(Shape));
        square->draw = drawSquare;
        return square;
    }
    return NULL;
}

// Strategy Design Pattern
typedef struct Strategy {
    void (*execute)(void);
} Strategy;

void strategyA(void) {
    printf("Executing Strategy A\n");
}

void strategyB(void) {
    printf("Executing Strategy B\n");
}

Strategy* createStrategy(char* strategyType) {
    if (strategyType == NULL) {
        return NULL;
    }
    if (strcmp(strategyType, "strategyA") == 0) {
        Strategy* strategy = (Strategy*)malloc(sizeof(Strategy));
        strategy->execute = strategyA;
        return strategy;
    } else if (strcmp(strategyType, "strategyB") == 0) {
        Strategy* strategy = (Strategy*)malloc(sizeof(Strategy));
        strategy->execute = strategyB;
        return strategy;
    }
    return NULL;
}

int main() {
    srand(time(NULL));
    char shapeType[] = {"circle", "square"};
    char strategyType[] = {"strategyA", "strategyB"};

    Shape* shape = createShape(shapeType[rand() % 2]);
    Strategy* strategy = createStrategy(strategyType[rand() % 2]);

    if (shape != NULL) {
        shape->draw();
    }
    if (strategy != NULL) {
        strategy->execute();
    }

    if (shape != NULL) {
        free(shape);
    }
    if (strategy != NULL) {
        free(strategy);
    }

    return 0;
}