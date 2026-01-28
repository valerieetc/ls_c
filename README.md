# Welcome to My Ls
***

## Task
The task was to create a simplified version of the Unix ls command that lists the contents of a directory.

## Description
The program is a simplified version of the ls command. 
The program handles -a, -t and -at/-ta flags. The -a flag shows hidden files and the -t flag sorts the files by
modification time. Unlike the original ls command, it prints results one entry per line by default.
The order is as follows: 
non-existant files/directories -> files -> names of directories followed by their contents. 
To help with this task, I have implemented a number of functions, including two sorting functions that use bubble sort for alphabetical and time sorting, 
a string comparison function my_strcmp(), a function for path concatenation and functions that parse the input for flags.

## Installation
You can install the program by running make.
As a prerequisite you need to have a GCC compiler and the Make utility.
It is not possible to run this program on Windows, as you can only access st_mtim.tv_sec and st_mtim.tv_nsec on POSIX systems.
To use on Windows, st_mtim.tv_sec and st_mtim.tv_nsec would have to be replaced with st_mtime, losing the nanosecond component.

## Usage
When running the program, you enter the command in the terminal the following way:
```
./my_ls [flags] [files/directories]
```
- You can enter the flags "-a", "-t", "-at" and "-ta". You can enter them directly after "./my_ls" or in any other place.
- You can list multiple files and directories.
- Examples:
./my_ls <br>
./my_ls -a <br>
./my_ls -t directory <br>
./my_ls file1 file2 directory <br>
./my_ls -at directory1 directory2 <br>
