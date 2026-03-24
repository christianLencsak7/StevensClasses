/*
Name: Christian Lencsak
Pledge: I pledge my honor that I have abided by the Stevens Honor System 
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dirent.h>
#include <sys/stat.h>

int is_valid_pstring(const char *pstring){
    if(strlen(pstring) != 9){
        return 0;
    }
    for(int i = 0; i < 9; i++){
        if(i == 0 || i == 3 || i == 6){
            if(pstring[i] == 'r' || pstring[i] == '-'){
                continue;
            }
            else{
                return 0;
            }
        }
        if(i == 1 || i == 4 || i == 7){
            if(pstring[i] == 'w' || pstring[i] == '-'){
                continue;
            }
            else{
                return 0;
            }
        }
        if(i == 2 || i == 5 || i == 8){
            if(pstring[i] == 'x' || pstring[i] == '-'){
                continue;
            }
            else{
                return 0;
            }
        }
    }
    return 1;
}

void search_directory(const char *dir_path_one, const char *pstring){
    size_t dp1_len = strlen(dir_path_one);
    char *dir_path = malloc(dp1_len + 1);
    if (dir_path == NULL) {
        perror("malloc");
        exit(EXIT_FAILURE);
    }
    
    for (size_t i = 0; i <= dp1_len; i++) {
        dir_path[i] = dir_path_one[i];
    }
    
    size_t dp_len = strlen(dir_path);
    if (dp_len > 0 && dir_path[dp_len - 1] == '/') {
        dir_path[dp_len - 1] = '\0';
        dp_len--;
    }

    DIR* dp;
    struct dirent* dirp;
    dp = opendir(dir_path);
    if (dp == NULL) {
        perror("Cannot open directory");
        free(dir_path);
        exit(EXIT_FAILURE);
    }

    while ((dirp = readdir(dp)) != NULL) {
        if (strcmp(dirp->d_name, ".") == 0 || strcmp(dirp->d_name, "..") == 0) {
            continue;
        }

        size_t name_len = strlen(dirp->d_name);
        char *full_path = malloc(dp_len + name_len + 2);
        if (full_path == NULL) {
            perror("malloc");
            closedir(dp);
            free(dir_path);
            exit(EXIT_FAILURE);
        }
        
        size_t pos = 0;
        for (size_t i = 0; i < dp_len; i++) {
            full_path[pos++] = dir_path[i];
        }
        full_path[pos++] = '/';
        for (size_t i = 0; i < name_len; i++) {
            full_path[pos++] = dirp->d_name[i];
        }
        full_path[pos] = '\0';

        struct stat fileinfo;
        if (stat(full_path, &fileinfo) < 0) {
            perror("stat");
            free(full_path);
            continue;
        }
        
        if (S_ISDIR(fileinfo.st_mode)) {
            search_directory(full_path, pstring);   
        } 
        else if (S_ISREG(fileinfo.st_mode)) {
            mode_t masks[9] = {
                S_IRUSR, S_IWUSR, S_IXUSR,   
                S_IRGRP, S_IWGRP, S_IXGRP,   
                S_IROTH, S_IWOTH, S_IXOTH    
            };
            char chars[9] = {'r','w','x','r','w','x','r','w','x'};

            int match = 1;
            for (int i = 0; i < 9; i++) {
                int bit_set = (fileinfo.st_mode & masks[i]) != 0;
                int expected = (pstring[i] == chars[i]);
                if (bit_set != expected) {
                    match = 0;
                    break;
                }
            }
            if (match) {
                printf("%s\n", full_path);
            }
        }
        free(full_path);
    }
    closedir(dp);
    free(dir_path); 
}

int main(int argc, char *argv[]) {
    char *pstring = argv[2];
    if (is_valid_pstring(pstring) == 0) {
        fprintf(stderr, "Error: Permissions string '%s' is invalid.\n", pstring); 
        exit(EXIT_FAILURE);
    }
    search_directory(argv[1], pstring);
    return EXIT_SUCCESS;
}