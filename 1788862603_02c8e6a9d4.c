#include <stdio.h>
#include <stdlib.h>

// Singleton Pattern
#define MAX_INSTANCE 1

static int instance_count = 0;
static void* singleton_instance = NULL;

void* getInstance() {
    if (instance_count < MAX_INSTANCE) {
        if (singleton_instance == NULL) {
            singleton_instance = malloc(sizeof(void*));
            instance_count++;
        }
    }
    return singleton_instance;
}

// Factory Pattern
typedef struct {
    void (*function)();
} FactoryFunction;

void factoryFunction1() {
    printf("Function 1 called\n");
}

void factoryFunction2() {
    printf("Function 2 called\n");
}

FactoryFunction factoryFunctions[] = {factoryFunction1, factoryFunction2};

FactoryFunction* getFactoryFunction(int index) {
    if (index >= 0 && index < sizeof(factoryFunctions) / sizeof(factoryFunctions[0])) {
        return &factoryFunctions[index];
    }
    return NULL;
}

// Bridge Pattern
typedef struct {
    void (*draw)();
} DrawingAPI;

void drawSquareA(DrawingAPI* api) {
    printf("Drawing square using API A\n");
}

void drawSquareB(DrawingAPI* api) {
    printf("Drawing square using API B\n");
}

DrawingAPI drawingAPIs[] = {drawSquareA, drawSquareB};

void drawShape(int apiIndex, int shape) {
    if (apiIndex >= 0 && apiIndex < sizeof(drawingAPIs) / sizeof(drawingAPIs[0])) {
        drawingAPIs[apiIndex](NULL);
    }
}

int main() {
    // Singleton
    void* instance = getInstance();
    printf("Singleton instance: %p\n", instance);

    // Factory
    int randomIndex = rand() % sizeof(factoryFunctions) / sizeof(factoryFunctions[0]);
    FactoryFunction* func = getFactoryFunction(randomIndex);
    if (func != NULL) {
        func->function();
    }

    // Bridge
    int apiIndex = rand() % sizeof(drawingAPIs) / sizeof(drawingAPIs[0]);
    drawShape(apiIndex, 1);

    return 0;
}