#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
struct Singleton {
    int data;
    static struct Singleton* instance;
};

struct Singleton* Singleton::instance = NULL;

struct Singleton* getInstance(int data) {
    if (instance == NULL) {
        instance = (struct Singleton*)malloc(sizeof(struct Singleton));
        instance->data = data;
    }
    return instance;
}

int main() {
    srand(time(0));
    int data = rand() % 100;
    struct Singleton* s1 = getInstance(data);
    struct Singleton* s2 = getInstance(data);

    if (s1 == s2) {
        printf("Singleton works correctly. Data: %d\n", s1->data);
    } else {
        printf("Singleton failed.\n");
    }

    free(s1);
    return 0;
}