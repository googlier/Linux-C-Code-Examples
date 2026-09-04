#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Factory Pattern
typedef struct Animal {
    void (*speak)(void);
} Animal;

typedef struct Dog {
    Animal base;
} Dog;

typedef struct Cat {
    Animal base;
} Cat;

void Dog_speak(void) {
    printf("Woof!\n");
}

void Cat_speak(void) {
    printf("Meow!\n");
}

Animal* create_dog(void) {
    Dog* dog = (Dog*)malloc(sizeof(Dog));
    dog->base.speak = Dog_speak;
    return (Animal*)dog;
}

Animal* create_cat(void) {
    Cat* cat = (Cat*)malloc(sizeof(Cat));
    cat->base.speak = Cat_speak;
    return (Animal*)cat;
}

// Random Number Generator
int random_animal(void) {
    return rand() % 2;
}

int main(void) {
    srand(time(NULL));
    Animal* animal = random_animal() ? create_dog() : create_cat();
    animal->speak();
    free(animal);
    return 0;
}