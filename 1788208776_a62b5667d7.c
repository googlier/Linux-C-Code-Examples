#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STR_LEN 100

typedef struct {
    char *str;
} StringContainer;

StringContainer *create_string_container(const char *str) {
    StringContainer *container = (StringContainer *)malloc(sizeof(StringContainer));
    if (container == NULL) {
        return NULL;
    }
    container->str = (char *)malloc((strlen(str) + 1) * sizeof(char));
    if (container->str == NULL) {
        free(container);
        return NULL;
    }
    strcpy(container->str, str);
    return container;
}

void destroy_string_container(StringContainer *container) {
    if (container != NULL) {
        free(container->str);
        free(container);
    }
}

void print_string_container(StringContainer *container) {
    if (container != NULL) {
        printf("%s\n", container->str);
    }
}

int main() {
    StringContainer *container = create_string_container("Hello, World!");
    if (container != NULL) {
        print_string_container(container);
        destroy_string_container(container);
    }
    return 0;
}