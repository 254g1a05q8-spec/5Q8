#include <stdio.h>
int main(int argc, char *argv[]) {
FILE *s = fopen(argv[1], "r");
FILE *d = fopen(argv[2], "w");
int c;
while ((c = fgetc(s)) != EOF) {
fputc(c, d);
}
fclose(s);
fclose(d);
printf("Copied\n");
return 0;
}