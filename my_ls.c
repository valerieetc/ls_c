#include <dirent.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/stat.h>
#include <time.h>
#include "my_ls.h"

int main(int argc, char** argv) {

    DIR *folder;
    char* params = "none";
    char** folder_input = malloc((argc) * sizeof(char*));
    char** fold_exist = malloc((argc) * sizeof(char*));
    char** fold_file = malloc((argc) * sizeof(char*));
    char** fold_dir = malloc((argc) * sizeof(char*));
    int num_all = 0;
    int num_exist = 0;
    int num_file = 0;
    int num_dir = 0;

    //collect all cmd line input except flags and argv[0]
    for (int i = 1; i < argc; i++) {
        if (my_strcmp(argv[i], "-a") != 0 && my_strcmp(argv[i], "-t") != 0 && my_strcmp(argv[i], "-at") != 0 && my_strcmp(argv[i], "-ta") != 0) {
            folder_input[num_all] = argv[i];
            num_all++;
        } 
    }   

    if (num_all == 0) {
        folder_input[num_all] = ".";
        num_all = 1;
    }
    
    if ((contains_a(argc, argv) == 1 && contains_t(argc, argv) == 1) || contains_at(argc, argv) == 1) {
        params = "-at";
    } else if (contains_a(argc, argv) == 1) {
        params = "-a";
    } else if (contains_t(argc, argv) == 1) {
        params = "-t";
    }
    
    //find non-existent files/directories, print them with error msg, store existing ones in array
    for (int i = 0; i < num_all; i++) {
        struct stat buffer;
        int status;
        status = stat(folder_input[i], &buffer);

        if (status == 0) {
            fold_exist[num_exist] = folder_input[i];
            num_exist++;    
        } else {
            printf("my_ls: cannot access '%s': No such file or directory\n", folder_input[i]);
        }
    }

    //separate existing file/directory array into two arrays for files and directories
    for (int i = 0; i < num_exist; i++) {    
        folder = opendir(fold_exist[i]);

        if (folder == NULL) {
            fold_file[num_file] = fold_exist[i];
            num_file++;
        } else {
            fold_dir[num_dir] = fold_exist[i];
            num_dir++;
            closedir(folder);
        }
    }

    //sort file and directory operands only alphabetically if "-t" parameter wasn't provided
    if (my_strcmp(params, "-a") == 0 || my_strcmp(params, "none") == 0) {
        abc_sort(fold_file, num_file);
        abc_sort(fold_dir, num_dir);
    }

    //sort file and directory operands by modification time, then alphabet, if "-t" was provided
    if (my_strcmp(params, "-t") == 0 || my_strcmp(params, "-at") == 0 || my_strcmp(params, "-ta") == 0) {
        time_abc_sort(fold_file, num_file, "none");
        time_abc_sort(fold_dir, num_dir, "none");
    }

    //print list of files
    for (int i = 0; i < num_file; i++) {
        printf("%s\n", fold_file[i]);
    }

    if (num_file > 0 && num_dir > 0) {
        printf("\n");
    }

    //print directories and their contents
    for (int i = 0; i < num_dir; i++) {
        folder = opendir(fold_dir[i]);

        //prints separate line with directory name if we're accessing more than just one directory
        if (num_dir > 1 || num_file > 0) {
            printf("%s:\n", fold_dir[i]);
        }



        char** contents = malloc(size_of_dir(fold_dir[i]) * sizeof(char*));
        int num_contents = 0;

        struct dirent *entry;
        entry = readdir(folder);
        char c;

        while (entry != NULL)
        {
            contents[num_contents] = entry->d_name;
            num_contents++;
            entry = readdir(folder);
        }

        if (my_strcmp(params, "-a") == 0 || my_strcmp(params, "none") == 0) {
            abc_sort(contents, num_contents);
        }

        if (my_strcmp(params, "-t") == 0 || my_strcmp(params, "-at") == 0 || my_strcmp(params, "-ta") == 0) {
            time_abc_sort(contents, num_contents, fold_dir[i]);
        }

        for (int i = 0; i < num_contents; i++) {
            c = contents[i][0];

            //check if "-a" option was used, also print out files that start with "."
            if (my_strcmp(params, "-at") == 0 || my_strcmp(params, "-ta") == 0 || my_strcmp(params, "-a") == 0) {
                printf("%s\n", contents[i]);
            } else {
                if (c != '.') {
                    printf("%s\n", contents[i]);
                }
            }
        }

        if (i != num_dir - 1) {
            printf("\n");
        }
        closedir(folder);
        free(contents);
    }

    free(folder_input);
    free(fold_exist);
    free(fold_dir);
    free(fold_file);
    return(0);
}

int contains_a(int argc, char** argv) {
    for (int i = 0; i < argc; i++) {
        if (my_strcmp(argv[i], "-a") == 0) {
            return 1;
        }
    }
    return 0;
}

int contains_t(int argc, char** argv) {
    for (int i = 0; i < argc; i++) {
        if (my_strcmp(argv[i], "-t") == 0) {
            return 1;
        }
    }
    return 0;
}

int contains_at(int argc, char** argv) {
    for (int i = 0; i < argc; i++) {
        if (my_strcmp(argv[i], "-at") == 0 || my_strcmp(argv[i], "-ta") == 0) {
            return 1;
        }
    }
    return 0;
}

void abc_sort(char** array, int size) {
    int swap = 1;     

    while (swap != 0) {
        swap = 0;
        for (int i = 0, k = 1; k < size; i++, k++) {            
            if (my_strcmp(array[i], array[k]) == 1) {
                char* tempstr = array[i];
                array[i] = array[k];
                array[k] = tempstr;
                swap++;
                break;
            }
        }
    }
}

//function compares two strings. 0 = identical strings. 1 = strings need to be swapped for alphabet order
//-1 = strings in correct alphabet order
int my_strcmp(char* str_1, char* str_2) {
    int j = 0;
    while(str_1[j] >= '\0' || str_2[j] >= '\0') {
        if (str_1[j] == str_2[j]) {
            if (str_1[j] == '\0' && str_2[j] == '\0') {
                return 0;
            }
            j++;
        } else if (str_1[j] < str_2[j]) {
            return -1;
        } else if (str_1[j] > str_2[j]) {
            return 1;
        }    
    }
    return 0;
}

void time_abc_sort(char** array, int size, char* dir) {
    int swap = 1;      

    while (swap != 0) {
        swap = 0;
        for (int i = 0, k = 1; k < size; i++, k++) {            
            struct stat buf_one;
            struct stat buf_two;
            if (my_strcmp(dir, "none") == 0) {
                stat(array[i], &buf_one);
                stat(array[k], &buf_two);
            } else {
                char* path_one = path_concat(dir, array[i]);
                char* path_two = path_concat(dir, array[k]);
                stat(path_one, &buf_one);
                stat(path_two, &buf_two);
                free(path_one);
                free(path_two);
            }

            if (buf_one.st_mtim.tv_sec < buf_two.st_mtim.tv_sec) {
                char* tempstr = array[i];
                array[i] = array[k];
                array[k] = tempstr;
                swap++;
                break;
            } else if (buf_one.st_mtim.tv_sec == buf_two.st_mtim.tv_sec) {
                if (buf_one.st_mtim.tv_nsec < buf_two.st_mtim.tv_nsec) {
                    char* tempstr = array[i];
                    array[i] = array[k];
                    array[k] = tempstr;
                    swap++;
                    break;
                } else if (buf_one.st_mtim.tv_nsec == buf_two.st_mtim.tv_nsec) {
                    if (my_strcmp(array[i], array[k]) == 1) {
                        char* tempstr = array[i];
                        array[i] = array[k];
                        array[k] = tempstr;
                        swap++;
                        break;
                    } 
                }
            } 
        }
    }
}

int my_strlen(char* str) {
    int len = 0;
    while (str[len] != '\0') {
        len++;
    }
    return len;
}

//concatenates file and directory name to get path
char* path_concat(char* dir, char* file) {

    int len_dir = my_strlen(dir);
    int len_file = my_strlen(file);
    char* path = malloc((len_dir + len_file + 2) * sizeof(char));
    
    int pos = 0;
    for (int i = 0; i < len_dir; i++) {
        path[pos] = dir[i];
        pos++;
    }

    path[pos] = '/';
    pos++;

    for (int i = 0; i < len_file; i++) {
        path[pos] = file[i];
        pos++;
    }

    path[pos] = '\0';
    return path;
}

//counts number of files in directory for malloc
int size_of_dir(char* dir) {
    DIR* fold;
    fold = opendir(dir);
    struct dirent *entry;
    entry = readdir(fold);        
    int counter = 0;

    while (entry != NULL) {
        counter++;
        entry = readdir(fold);
    }
    
    closedir(fold);
    return counter;
}