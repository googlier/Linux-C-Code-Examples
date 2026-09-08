#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Factory design pattern
typedef struct Animal {
    void (*speak) (struct Animal*);
} Animal;

void Dog_speak(Animal* self) {
    printf("Woof!\n");
}

void Cat_speak(Animal* self) {
    printf("Meow!\n");
}

Animal* create_animal(const char* type) {
    if (strcmp(type, "Dog") == 0) {
        Animal* dog = malloc(sizeof(Animal));
        dog->speak = Dog_speak;
        return dog;
    } else if (strcmp(type, "Cat") == 0) {
        Animal* cat = malloc(sizeof(Animal));
        cat->speak = Cat_speak;
        return cat;
    }
    return NULL;
}

int main() {
    srand(time(NULL));
    const char* types[] = {"Dog", "Cat"};
    int random_type = rand() % 2;

    Animal* animal = create_animal(types[random_type]);
    if (animal) {
        animal->speak(animal);
        free(animal);
    }
    return 0;
}