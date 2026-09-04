#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
static struct Singleton* instance = NULL;

struct Singleton* getInstance() {
    if (instance == NULL) {
        instance = (struct Singleton*)malloc(sizeof(struct Singleton));
        srand(time(NULL));
    }
    return instance;
}

// Factory Pattern
enum ShapeType { CIRCLE, RECTANGLE };

struct Shape {
    virtual void draw() = 0;
};

struct Circle : public Shape {
    void draw() {
        printf("Drawing Circle\n");
    }
};

struct Rectangle : public Shape {
    void draw() {
        printf("Drawing Rectangle\n");
    }
};

struct ShapeFactory {
    static Shape* createShape(enum ShapeType type) {
        switch (type) {
            case CIRCLE:
                return new Circle();
            case RECTANGLE:
                return new Rectangle();
            default:
                return NULL;
        }
    }
};

// Strategy Pattern
struct Strategy {
    virtual void execute() = 0;
};

struct SortStrategy {
    void execute() {
        printf("Sorting Array\n");
    }
};

struct PrintStrategy {
    void execute() {
        printf("Printing Array\n");
    }
};

struct Context {
    Strategy* strategy;
    Context(Strategy* s) : strategy(s) {}
    void setStrategy(Strategy* s) {
        strategy = s;
    }
    void executeStrategy() {
        strategy->execute();
    }
};

int main() {
    // Singleton Pattern Usage
    getInstance();

    // Factory Pattern Usage
    Shape* shapes[2];
    shapes[0] = ShapeFactory::createShape(CIRCLE);
    shapes[1] = ShapeFactory::createShape(RECTANGLE);
    for (int i = 0; i < 2; i++) {
        shapes[i]->draw();
        delete shapes[i];
    }

    // Strategy Pattern Usage
    Context context(new SortStrategy());
    context.executeStrategy();
    context.setStrategy(new PrintStrategy());
    context.executeStrategy();

    return 0;
}