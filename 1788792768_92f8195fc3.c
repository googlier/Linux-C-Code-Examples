#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    int value;
    void (*printValue)(void*);
} Decorator;

void printValue(void* data) {
    Decorator* decorator = (Decorator*)data;
    printf("Value: %d\n", decorator->value);
}

void setDecoratorValue(void* data, int value) {
    Decorator* decorator = (Decorator*)data;
    decorator->value = value;
}

void decoratorPatternExample() {
    Decorator decorator;
    decorator.value = 10;
    decorator.printValue = printValue;
    
    printf("Initial Value: ");
    decorator.printValue(&decorator);
    
    setDecoratorValue(&decorator, 20);
    printf("Updated Value: ");
    decorator.printValue(&decorator);
}

int main() {
    decoratorPatternExample();
    return 0;
}