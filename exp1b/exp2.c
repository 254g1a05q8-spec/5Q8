#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <sys/wait.h>
#include <fcntl.h>
#include <dirent.h>

void print_permissions(mode_t mode) {
    printf((S_ISDIR(mode)) ? "d" : "-");
    printf((mode & S_IRUSR) ? "r" : "-");
    printf((mode & S_IWUSR) ? "w" : "-");
    printf((mode & S_IXUSR) ? "x" : "-");
    printf((mode & S_IRGRP) ? "r" : "-");
    printf((mode & S_IWGRP) ? "w" : "-");
    printf((mode & S_IXGRP) ? "x" : "-");
    printf((mode & S_IROTH) ? "r" : "-");
    printf((mode & S_IWOTH) ? "w" : "-");
    printf((mode & S_IXOTH) ? "x" : "-");
}

void list_directory(const char *path) {
    DIR *dir = opendir(path);
    if (dir == NULL) {
        perror("opendir failed");
        return;
    }
    printf("\nFiles in %s directory:\n", path);
    struct dirent *entry;
    while ((entry = readdir(dir)) != NULL) {
        printf("%s\n", entry->d_name);
    }
    closedir(dir);
}

int main() {
    pid_t pid = fork();
    if (pid < 0) {
        perror("Fork failed");
        exit(1);
    }
    if (pid == 0) {
        printf("Child Process ID: %d\n", getpid());
        printf("Child lists directory contents:\n");
        execlp("/bin/ls", "ls", NULL);
        perror("execlp failed");
        exit(1);
    } else {
        printf("Parent Process ID: %d\n", getpid());
        int status;
        wait(&status);
        if (WIFEXITED(status)) {
            printf("\nChild exited normally with status %d\n", WEXITSTATUS(status));
        }
        struct stat file_info;
        if (stat("example.txt", &file_info) == 0) {
            printf("\nFile exists\n");
            print_permissions(file_info.st_mode);
            printf("\nFile size: %lld bytes\n", (long long)file_info.st_size);
        } else {
            perror("stat failed");
        }
        list_directory("..");
        int fd = open("testfile.txt", O_WRONLY | O_CREAT, 0644);
        if (fd < 0) {
            perror("open failed");
            exit(1);
        }
        char *msg = "Hello, this is a test file!";
        write(fd, msg, strlen(msg));
        close(fd);
        printf("\ntestfile.txt created successfully\n");
        exit(0);
    }
    return 0;
}