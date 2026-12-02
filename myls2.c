/*
 * myls2.c - Lab 6: multicolumn ls
 * Usage: myls2 [-ars] [directory]
 *   -a  show hidden files (names starting with '.')
 *   -r  reverse the sort order
 *   -s  show each file's size in 1024-byte blocks
 */

#include <stdio.h>
#include <string.h>         // strlen, strcpy, strcat, strcmp
#include <dirent.h>         // opendir, readdir, closedir
#include <sys/stat.h>       // stat
#include <sys/ioctl.h>      // ioctl, TIOCGWINSZ (Molay p. 164)

#define MAXFILES 1024

struct entry {
    char name[256];
    long blocks;
};

struct entry list[MAXFILES];

int get_width(void);

int main(int argc, char *argv[])
{
    int show_all = 0, reverse = 0, show_size = 0;
    char *dirname = ".";
    int i;

    /* read the switches (-ars, -a -r -s, ...) */
    for (i = 1; i < argc && argv[i][0] == '-'; i++) {
        for (int j = 1; argv[i][j] != '\0'; j++) {
            switch (argv[i][j]) {
            case 'a': show_all = 1;  break;
            case 'r': reverse = 1;   break;
            case 's': show_size = 1; break;
            default:
                fprintf(stderr, "usage: %s [-ars] [directory]\n", argv[0]);
                return 1;
            }
        }
    }
    if (i < argc)
        dirname = argv[i];

    /* read the directory */
    DIR *dir_ptr = opendir(dirname);
    if (dir_ptr == NULL) {
        perror(dirname);
        return 1;
    }

    struct dirent *direntp;
    struct stat info;
    char path[1024];
    int count = 0;
    long total = 0;

    while ((direntp = readdir(dir_ptr)) != NULL && count < MAXFILES) {
        if (direntp->d_name[0] == '.' && !show_all)
            continue;                               // skip hidden files
        strcpy(list[count].name, direntp->d_name);
        list[count].blocks = 0;
        if (show_size) {
            strcpy(path, dirname);                  // build "dirname/name"
            strcat(path, "/");
            strcat(path, direntp->d_name);
            if (stat(path, &info) == 0)
                list[count].blocks = info.st_blocks / 2;    // 512 -> 1024-byte blocks
            total += list[count].blocks;
        }
        count++;
    }
    closedir(dir_ptr);

    /* bubble sort A to Z, or Z to A with -r */
    for (int a = 0; a < count - 1; a++) {
        for (int b = 0; b < count - 1 - a; b++) {
            int cmp = strcmp(list[b].name, list[b + 1].name);
            if ((!reverse && cmp > 0) || (reverse && cmp < 0)) {
                struct entry temp = list[b];
                list[b] = list[b + 1];
                list[b + 1] = temp;
            }
        }
    }

    /* the column width is the longest entry plus 2 spaces */
    char size_text[32];
    int longest = 0;
    for (int k = 0; k < count; k++) {
        int len = strlen(list[k].name);
        if (show_size)
            len += sprintf(size_text, "%ld ", list[k].blocks);
        if (len > longest)
            longest = len;
    }
    int col_width = longest + 2;

    /* how many columns fit in the terminal, and how many rows that needs */
    int cols = (get_width() + 2) / col_width;   // +2: no gap after the last column
    if (cols < 1)
        cols = 1;
    int rows = (count + cols - 1) / cols;       // round up

    if (show_size)
        printf("total %ld\n", total);

    /* print row by row; names go down each column first, like ls */
    for (int r = 0; r < rows; r++) {
        for (int c = 0; c < cols; c++) {
            int k = c * rows + r;
            if (k >= count)
                break;
            int len = 0;
            if (show_size)
                len = printf("%ld ", list[k].blocks);
            len += printf("%s", list[k].name);
            if (k + rows < count)                // another name follows on this row
                for (; len < col_width; len++)
                    printf(" ");
        }
        printf("\n");
    }
    return 0;
}

/* terminal width in characters (80 if it can't be read) */
int get_width(void)
{
    struct winsize wbuf;
    if (ioctl(0, TIOCGWINSZ, &wbuf) != -1 && wbuf.ws_col > 0)
        return wbuf.ws_col;
    return 80;
}
