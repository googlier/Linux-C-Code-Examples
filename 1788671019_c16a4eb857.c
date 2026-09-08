#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Design Pattern: Strategy

#define MAX_NAME_LENGTH 256

typedef struct {
    char name[MAX_NAME_LENGTH];
    int age;
} Person;

typedef struct {
    void (*greet)(Person*);
} GreetingStrategy;

void greetEnglish(Person* person) {
    printf("Hello, my name is %s and I am %d years old.\n", person->name, person->age);
}

void greetSpanish(Person* person) {
    printf("Hola, soy %s y tengo %d años.\n", person->name, person->age);
}

void greetFrench(Person* person) {
    printf("Bonjour, je suis %s et j'ai %d ans.\n", person->name, person->age);
}

GreetingStrategy getGreetingStrategy(char* language) {
    if (strcmp(language, "English") == 0) {
        return (GreetingStrategy){greetEnglish};
    } else if (strcmp(language, "Spanish") == 0) {
        return (GreetingStrategy){greetSpanish};
    } else if (strcmp(language, "French") == 0) {
        return (GreetingStrategy){greetFrench};
    }
    return (GreetingStrategy){NULL};
}

int main() {
    Person person = {"John Doe", 30};
    char* language = "Spanish";
    GreetingStrategy strategy = getGreetingStrategy(language);

    if (strategy.greet != NULL) {
        strategy.greet(&person);
    } else {
        printf("Unsupported language.\n");
    }

    return 0;
}