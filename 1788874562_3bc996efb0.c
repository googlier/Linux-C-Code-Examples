#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

// Singleton Design Pattern
typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = rand() % MAX;
    }
    return instance;
}

// Decorator Design Pattern
typedef struct {
    int (*operation)();
} Component;

typedef struct {
    Component* component;
} ConcreteDecorator;

int operation() {
    printf("Operation performed\n");
    return 0;
}

ConcreteDecorator* createDecorator(Component* component) {
    ConcreteDecorator* decorator = (ConcreteDecorator*)malloc(sizeof(ConcreteDecorator));
    decorator->component = component;
    return decorator;
}

int decoratedOperation(ConcreteDecorator* decorator) {
    printf("Decorator added\n");
    return decorator->component->operation();
}

int main() {
    srand(time(0));

    // Using Singleton
    Singleton* singleton = getInstance();
    printf("Singleton Value: %d\n", singleton->value);

    // Using Decorator
    Component* component = (Component*)operation;
    ConcreteDecorator* decorator = createDecorator(component);
    decoratedOperation(decorator);

    free(decorator);

    return 0;
}