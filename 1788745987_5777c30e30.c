#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern

// Singleton structure
typedef struct {
    int data;
} Singleton;

// Global instance of Singleton
Singleton* instance = NULL;

// Singleton instance creation function
Singleton* getInstance(int data) {
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = data;
    }
    return instance;
}

// Function to demonstrate Singleton usage
void useSingleton() {
    Singleton* s1 = getInstance(10);
    Singleton* s2 = getInstance(20);
    printf("s1->data = %d\n", s1->data);
    printf("s2->data = %d\n", s2->data);
}

int main() {
    srand(time(0));
    int randomData = rand() % 100;
    useSingleton();
    return 0;
}