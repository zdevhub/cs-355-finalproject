#include <sys/stat.h>   // stat() and struct stat, plus the S_IS* and permission masks
#include <stdio.h>      // printf and perror
#include <sys/types.h>  // types used inside struct stat (uid_t, gid_t, off_t...)
#include <dirent.h>     // DIR, opendir and readdir
#include <string.h>     // strcpy
#include <pwd.h>        // getpwuid turns a user id into a user name
#include <grp.h>        // getgrgid turns a group id into a group name
#include <time.h>       // ctime turns st_mtime into readable text

int main(){                                       // lists whatever directory the program is run from
    char *fname;                                  // name of the current directory entry
    struct stat bufp;                             // stat() copies the file's info in here
    DIR *dir_pointer;                             // the open directory
    struct dirent *readdir_pointer;               // one entry handed back by readdir

    dir_pointer = opendir(".");                   // "." is the directory we're running in, same as plain ls -l
    if (dir_pointer == NULL){                     // NULL means the directory couldn't be opened
        perror("error in opendir()");             // print the reason
        return 1;                                 // stop, there's nothing to list
    }

    while ((readdir_pointer = readdir(dir_pointer)) != NULL){   // readdir gives NULL after the last entry
        fname = readdir_pointer->d_name;          // only the name, which works because we're inside "."

        if (fname[0] == '.') continue;            // skip ".", ".." and hidden files like .DS_Store

        if (stat(fname, &bufp) == -1){            // fill bufp with this file's info, -1 on failure
            perror("error in stat()");            // print why stat failed
            return 1;                             // give up
        }

        // MODE
        int current_mode = bufp.st_mode;          // file type and permissions all packed in one number
        char mode_str[11] = {0};                  // 10 characters plus the '\0' at the end
        strcpy(mode_str, "----------");           // start with all dashes and fill in what's set

        if (S_ISDIR(current_mode))  mode_str[0] = 'd';   // directory
        if (S_ISCHR(current_mode))  mode_str[0] = 'c';   // character device
        if (S_ISBLK(current_mode))  mode_str[0] = 'b';   // block device
        if (S_ISLNK(current_mode))  mode_str[0] = 'l';   // symbolic link (stat follows links, so this rarely shows)
        if (S_ISFIFO(current_mode)) mode_str[0] = 'p';   // named pipe
        if (S_ISSOCK(current_mode)) mode_str[0] = 's';   // socket

        if (current_mode & S_IRUSR) mode_str[1] = 'r';   // owner read
        if (current_mode & S_IWUSR) mode_str[2] = 'w';   // owner write
        if (current_mode & S_IXUSR) mode_str[3] = 'x';   // owner execute

        if (current_mode & S_IRGRP) mode_str[4] = 'r';   // group read
        if (current_mode & S_IWGRP) mode_str[5] = 'w';   // group write
        if (current_mode & S_IXGRP) mode_str[6] = 'x';   // group execute

        if (current_mode & S_IROTH) mode_str[7] = 'r';   // others read
        if (current_mode & S_IWOTH) mode_str[8] = 'w';   // others write
        if (current_mode & S_IXOTH) mode_str[9] = 'x';   // others execute

        // these three overwrite the x spots above, so they have to stay after the rwx checks
        // Setuid handling
        if (current_mode & S_ISUID) {             // program runs as the file's owner
            if (current_mode & S_IXUSR) {         // owner can also execute it
                mode_str[3] = 's';                // lowercase s: setuid + execute
            } else {                              // setuid but no owner execute
                mode_str[3] = 'S';                // capital S: setuid only
            }
        }
        // Setgid handling
        if (current_mode & S_ISGID) {             // runs as the file's group (on a dir: new files get the dir's group)
            if (current_mode & S_IXGRP) {         // group can also execute it
                mode_str[6] = 's';                // setgid + execute
            } else {                              // setgid but no group execute
                mode_str[6] = 'S';                // setgid only
            }
        }
        // Sticky bit handling
        if (current_mode & S_ISVTX) {             // on a dir, only a file's owner can delete or rename it
            if (current_mode & S_IXOTH) {         // others can also execute
                mode_str[9] = 't';                // sticky + execute
            } else {                              // sticky but no others execute
                mode_str[9] = 'T';                // sticky only
            }
        }

        // LINKS
        int links = bufp.st_nlink;                // number of hard links to the file

        // OWNER
        char buf_user[20] = {0};                  // owner's name goes here
        struct passwd *pw = getpwuid(bufp.st_uid);        // look up the owner by user id
        if (pw == NULL){                          // no account matches that id
            printf("Error in getting user name ");        // the class version said "group" here, but this is the owner
        } else {                                  // found it
            strcpy(buf_user, pw->pw_name);        // copy the name into our buffer
        }

        // GROUP
        char buf_grp[20] = {0};                   // group's name goes here
        struct group *gr = getgrgid(bufp.st_gid); // st_gid, not st_uid: the class notes pass the user id by mistake
        if (gr == NULL){                          // no group matches that id
            printf("Error in getting group name ");       // say so, the name stays blank
        } else {                                  // found it
            strcpy(buf_grp, gr->gr_name);         // copy the name into our buffer
        }

        // SIZE
        int size = bufp.st_size;                  // size in bytes

        // LAST MODIFIED
        char *last_mod = ctime(&bufp.st_mtime) + 4;       // ctime starts with "Wed ", +4 skips past it

        // printf(" MODE LINKS OWNER GROUP FILE_SIZE LAST_MODIFIED_TIME NAME \n");
        printf("%s %d %s %s %5d %.12s %s\n",      // %.12s keeps "Oct  7 18:32" and drops seconds and year
               mode_str, links, buf_user, buf_grp, size, last_mod, fname);   // one line per file, ls -l order
    }

    return 0;                                     // everything listed
}
