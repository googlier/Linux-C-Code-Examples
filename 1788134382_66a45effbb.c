```c
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

typedef struct {
    int id;
    char name[20];
} Person;

typedef struct {
    Person person;
    void (*greet)(Person*);
} Greeter;

void greetPerson(Person* person) {
    printf("Hello, my name is %s and my ID is %d\n", person->name, person->id);
}

Greeter* createGreeter(int id, char* name) {
    Greeter* greeter = (Greeter*)malloc(sizeof(Greeter));
    greeter->person.id = id;
    strcpy(greeter->person.name, name);
    greeter->greet = greetPerson;
    return greeter;
}

void destroyGreeter(Greeter* greeter) {
    free(greeter);
}

int main() {
    srand(time(NULL));
    int id = rand() % 100;
    char name[20];
    snprintf(name, 20, "Person%d", id);
    Greeter* greeter = createGreeter(id, name);
    greeter->greet(&greeter->person);
    destroyGreeter(greeter);
    return 0;
}
```