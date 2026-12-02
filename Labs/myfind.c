#include <stdio.h>
#include <string.h>
#include <dirent.h>
#include <sys/stat.h>

#define START_DIR "/workspaces/codespaces-blank"
#define PATH_SIZE 1024

void mode_to_str(int mode, char *mode_str){
    strcpy(mode_str, "---------");      
    if (mode & S_IWUSR) mode_str[1] = 'w';
    if (mode & S_IXUSR) mode_str[2] = 'x';
    if (mode & S_IRGRP) mode_str[3] = 'r';
    if (mode & S_IWGRP) mode_str[4] = 'w';
    if (mode & S_IXGRP) mode_str[5] = 'x';
    if (mode & S_IROTH) mode_str[6] = 'r';
    if (mode & S_IWOTH) mode_str[7] = 'w';
    if (mode & S_IXOTH) mode_str[8] = 'x';
}

void search(char *dir_path, char *target){
    DIR *dir_pointer = opendir(dir_path);
    if (dir_pointer == NULL){
        perror(dir_path);               // e.g. permission denied; skip this branch, keep searching the rest
        return;
    }

    struct dirent *entry;
    while ((entry = readdir(dir_pointer)) != NULL){
        char *name = entry->d_name;

        // "." and ".." point back at this dir and its parent, so recursing into them never ends
        if (strcmp(name, ".") == 0 || strcmp(name, "..") == 0) continue;

        if (strlen(dir_path) + strlen(name) + 2 > PATH_SIZE) continue;   // +2 for the '/' and '\0'

        char path[PATH_SIZE];
        strcpy(path, dir_path);
        strcat(path, "/");
        strcat(path, name);

        struct stat info;
        // lstat, not stat: stat follows symlinks, and a link pointing at a parent dir loops forever
        if (lstat(path, &info) == -1){
            perror(path);
            continue;
        }

        if (strstr(name, target) != NULL){
            char mode_str[10];
            mode_to_str(info.st_mode, mode_str);
            printf("%s  %s\n", path, mode_str);
        }

        if (S_ISDIR(info.st_mode)){
            search(path, target);
        }
    }

    closedir(dir_pointer);              // every level of recursion holds a dir open, so close before returning
}

int main(int argc, char *argv[]){
    if (argc != 2){
        fprintf(stderr, "usage: %s filename\n", argv[0]);
        return 1;
    }

    search(START_DIR, argv[1]);
    return 0;
}
