#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dirent.h>
#include <sys/stat.h>

struct File {
    char name[256];
    char type[10];
    long size;
};

int main() {
    char path[256];

    printf("Enter folder path: ");
    scanf("%s", path);

    DIR *dir = opendir(path);
    if (!dir) {
        printf("Could not open folder.\n");
        return 1;
    }

    struct dirent *entry;
    struct File files[10];
    int count = 0;

    while ((entry = readdir(dir)) != NULL && count < 10) {
        char fullpath[512];
        sprintf(fullpath, "%s\\%s", path, entry->d_name);

        struct stat st;
        stat(fullpath, &st);

        if (S_ISREG(st.st_mode)) {
            strcpy(files[count].name, entry->d_name);

            char *ext = strrchr(entry->d_name, '.');
            if (ext != NULL)
                strcpy(files[count].type, ext + 1);
            else
                strcpy(files[count].type, "none");

            files[count].size = st.st_size;

            printf("Found File: %s, Type: %s, Size: %ld bytes\n",
                   files[count].name, files[count].type, files[count].size);

            count++;
        }
    }

    closedir(dir);

    char mainFolder[512];
    sprintf(mainFolder, "%s\\Organized", path);
    mkdir(mainFolder);

    char docFolder[512], imgFolder[512], othersFolder[512];
    sprintf(docFolder, "%s\\Documents", mainFolder);
    sprintf(imgFolder, "%s\\Images", mainFolder);
    sprintf(othersFolder, "%s\\Others", mainFolder);

    mkdir(docFolder);
    mkdir(imgFolder);
    mkdir(othersFolder);

    for (int i = 0; i < count; i++) {
        char oldPath[512], newPath[512];
        sprintf(oldPath, "%s\\%s", path, files[i].name);

        if (strcmp(files[i].type, "txt") == 0 || strcmp(files[i].type, "pdf") == 0)
            sprintf(newPath, "%s\\%s", docFolder, files[i].name);
        else if (strcmp(files[i].type, "jpg") == 0 || strcmp(files[i].type, "png") == 0)
            sprintf(newPath, "%s\\%s", imgFolder, files[i].name);
        else
            sprintf(newPath, "%s\\%s", othersFolder, files[i].name);

        if (rename(oldPath, newPath) == 0)
            printf("Moved %s successfully.\n", files[i].name);
        else
            printf("Failed to move %s.\n", files[i].name);
    }

    printf("All files organized!\n");
    return 0;
}
