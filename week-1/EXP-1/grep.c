#include <stdio.h>
#include <string.h>
int main(int argc, char *argv[]) {
return 1;
}
FILE *f =fopen(argv[2], "r");
if (f == NULL) {
printf("File not found\n");
return  1;
}
char line[256];
while (fgets(line,sizeof(line),f)) {
if (strstr(line,argv[1]) !=NULL) {
printf("%s",line);
}
}
fclose(f);
return 0;
}

