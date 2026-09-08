#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Factory Pattern
typedef struct Animal {
    void (*speak)();
} Animal;

typedef struct Dog {
    Animal animal;
} Dog;

typedef struct Cat {
    Animal animal;
} Cat;

void Dog_speak() {
    printf("Woof!\n");
}

void Cat_speak() {
    printf("Meow!\n");
}

Animal* create_animal(const char* type) {
    if (strcmp(type, "dog") == 0) {
        Dog* dog = malloc(sizeof(Dog));
        dog->animal.speak = Dog_speak;
        return &dog->animal;
    } else if (strcmp(type, "cat") == 0) {
        Cat* cat = malloc(sizeof(Cat));
        cat->animal.speak = Cat_speak;
        return &cat->animal;
    }
    return NULL;
}

int main() {
    srand(time(NULL));
    const char* types[] = {"dog", "cat"};
    int type_index = rand() % 2;

    Animal* animal = create_animal(types[type_index]);
    if (animal != NULL) {
        animal->speak();
        free(animal);
    }

    return 0;
}