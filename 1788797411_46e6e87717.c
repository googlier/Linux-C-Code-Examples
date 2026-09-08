#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
#define MAX_OBJECTS 10

typedef struct {
    int id;
} Object;

Object* object_pool[MAX_OBJECTS];
int object_count = 0;

Object* create_object(int id) {
    if (object_count >= MAX_OBJECTS) {
        printf("Object pool is full!\n");
        return NULL;
    }
    Object* obj = (Object*)malloc(sizeof(Object));
    obj->id = id;
    object_pool[object_count++] = obj;
    return obj;
}

Object* get_object(int id) {
    for (int i = 0; i < object_count; i++) {
        if (object_pool[i]->id == id) {
            return object_pool[i];
        }
    }
    return create_object(id);
}

void destroy_object_pool() {
    for (int i = 0; i < object_count; i++) {
        free(object_pool[i]);
    }
    object_count = 0;
}

// Random Problem: Generate a random number and check if it's prime

int is_prime(int num) {
    if (num <= 1) return 0;
    for (int i = 2; i * i <= num; i++) {
        if (num % i == 0) return 0;
    }
    return 1;
}

int generate_random_prime() {
    srand(time(NULL));
    int num;
    do {
        num = rand() % 100 + 1; // Generate a random number between 1 and 100
    } while (!is_prime(num));
    return num;
}

int main() {
    int prime = generate_random_prime();
    printf("Random prime number: %d\n", prime);

    // Clean up
    destroy_object_pool();

    return 0;
}