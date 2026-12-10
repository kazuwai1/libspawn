#include <stdio.h>
#include <string.h>

int main (int argc, char *argv[], char *envp[]) {
    if (argc > 1) {
        printf("strlen(argv[1]) = %zu\n", strlen(argv[1]));
    }
    return 0;
}
