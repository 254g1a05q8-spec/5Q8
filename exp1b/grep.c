#include <stdio.h>
#include <string.h>
int main(int argc,char *argv[])
{
if(argc != 3) {
printf("Usage: %s word filename\n",argv[0]);
return 1;
}
FILE *fp = fopen(argv[2], "r");
if(fp == NULL) {
printf("File not found\n");
return 1;
}
char line[256];
while (fgets(line,sizeof(line),fp)) {
if(strstr(line,argv[1]) != NULL)
printf("%s",line);
}
fclose(fp);
return 0;
}
