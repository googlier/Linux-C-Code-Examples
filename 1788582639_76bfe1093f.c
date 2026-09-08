#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Factory design pattern
typedef struct Animal {
    void (*speak)();
} Animal;

typedef struct Dog {
    Animal base;
    void (*fetch)();
} Dog;

typedef struct Cat {
    Animal base;
    void (*scratch)();
} Cat;

Animal* create_animal(const char* type) {
    if (strcmp(type, "dog") == 0) {
        Dog* dog = (Dog*)malloc(sizeof(Dog));
        dog->base.speak = (void (*)(void))(&printf("Woof!\n"));
        dog->fetch = (void (*)(void))(&printf("Fetching!\n"));
        return (Animal*)dog;
    } else if (strcmp(type, "cat") == 0) {
        Cat* cat = (Cat*)malloc(sizeof(Cat));
        cat->base.speak = (void (*)(void))(&printf("Meow!\n"));
        cat->scratch = (void (*)(void))(&printf("Scratching!\n"));
        return (Animal*)cat;
    }
    return NULL;
}

int main() {
    srand(time(0));
    int choice = rand() % 2;
    Animal* animal = choice ? create_animal("dog") : create_animal("cat");

    if (animal) {
        animal->base.speak();
        if (choice) {
            ((Dog*)animal)->fetch();
        } else {
            ((Cat*)animal)->scratch();
        }
        free(animal);
    }

    return 0;
}