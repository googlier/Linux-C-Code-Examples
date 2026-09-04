#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void* factory(const char* type) {
    if (strcmp(type, "circle") == 0) {
        return malloc(sizeof(int));
    } else if (strcmp(type, "square") == 0) {
        return malloc(sizeof(int));
    }
    return NULL;
}

int main() {
    srand(time(NULL));
    const char* shapes[] = {"circle", "square"};
    int index = rand() % 2;
    void* shape = factory(shapes[index]);
    free(shape);
    return 0;
}