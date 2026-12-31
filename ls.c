#include <stdio.h>
#include <dirent.h>

int main() {
    DIR *d = opendir(".");
    if (d == NULL) {
        printf("Error\n");
        return 1;
    }
    struct dirent *e;
    while ((e = readdir(d)) != NULL)
        printf("%s\n", e->d_name);
    closedir(d);
    return 0;
}
