#include <stdio.h>
#include <dirent.h>

int main() {
    DIR *d;
    struct dirent *e;
    d = opendir(".");
    if (d == NULL) {
        printf("Directory open cheyalekapoyanu\n");
        return 1;
    }
    while ((e = readdir(d)) != NULL)
        printf("%s\n", e->d_name);
    closedir(d);
    return 0;
}