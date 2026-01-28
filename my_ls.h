#ifndef MY_LS_H
#define MY_LS_H

int contains_a(int argc, char** argv);
int contains_t(int argc, char** argv);
int contains_at(int argc, char** argv);
void abc_sort(char** array, int size);
void time_abc_sort(char** array, int size, char* dir);
int my_strcmp(char* str_1, char* str_2);
int my_strlen(char* str);
char* path_concat(char* dir, char* file);
int size_of_dir(char* dir); 

#endif