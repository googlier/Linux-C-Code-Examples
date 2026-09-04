#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Design Pattern: Singleton
// Problem: Implement a simple Singleton pattern to create a single instance of a resource manager that controls access to a shared resource.

// Singleton implementation
typedef struct {
    int resource;
} ResourceManager;

ResourceManager* getResourceManager() {
    static ResourceManager instance = {0};
    return &instance;
}

void setResource(int value) {
    ResourceManager* instance = getResourceManager();
    instance->resource = value;
}

int getResource() {
    ResourceManager* instance = getResourceManager();
    return instance->resource;
}

int main() {
    srand(time(NULL));

    int randomValue = rand() % 100;

    setResource(randomValue);

    printf("Resource Value: %d\n", getResource());

    return 0;
}