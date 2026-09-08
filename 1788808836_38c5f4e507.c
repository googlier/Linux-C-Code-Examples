#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STR_LEN 100

typedef struct {
    char *str;
} StringContainer;

StringContainer* create_string_container(const char *init_str) {
    StringContainer *container = (StringContainer*)malloc(sizeof(StringContainer));
    container->str = strdup(init_str);
    return container;
}

void destroy_string_container(StringContainer *container) {
    free(container->str);
    free(container);
}

void add_suffix(StringContainer *container, const char *suffix) {
    char *new_str = (char*)malloc(strlen(container->str) + strlen(suffix) + 1);
    strcpy(new_str, container->str);
    strcat(new_str, suffix);
    free(container->str);
    container->str = new_str;
}

int main() {
    StringContainer *container = create_string_container("Hello");
    add_suffix(container, " World");
    printf("%s\n", container->str);
    destroy_string_container(container);
    return 0;
}