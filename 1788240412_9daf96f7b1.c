#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
struct Singleton {
    static struct Singleton* instance;
    int value;
    Singleton(int v) : value(v) {}
};

struct Singleton* Singleton::instance = NULL;

struct Singleton* getSingleton(int value) {
    if (instance == NULL) {
        instance = new Singleton(value);
    }
    return instance;
}

int main() {
    srand(time(NULL));

    // Generate a random number
    int randomValue = rand() % 100;

    // Get Singleton instance
    struct Singleton* singleton = getSingleton(randomValue);

    // Print the value of Singleton instance
    printf("Singleton value: %d\n", singleton->value);

    return 0;
}