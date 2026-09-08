#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STRING_LENGTH 100

typedef struct {
    char* string;
} StringHolder;

StringHolder* create_string_holder(const char* initial_string) {
    StringHolder* holder = (StringHolder*)malloc(sizeof(StringHolder));
    holder->string = strdup(initial_string);
    return holder;
}

void free_string_holder(StringHolder* holder) {
    free(holder->string);
    free(holder);
}

void append_string(StringHolder* holder, const char* additional) {
    int len = strlen(holder->string);
    holder->string = (char*)realloc(holder->string, len + strlen(additional) + 1);
    strcat(holder->string, additional);
}

int main() {
    StringHolder* holder = create_string_holder("Hello");
    append_string(holder, ", World!");
    printf("%s\n", holder->string);
    free_string_holder(holder);
    return 0;
}