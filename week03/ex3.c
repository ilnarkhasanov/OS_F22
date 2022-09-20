#include <stdio.h>
#include <string.h>
#include <stdbool.h>

int file_id;

bool file_count_limit_exceeded(){
    if (file_id > 256){
        return true;
    }
    return false;
}

struct File{
    int id;
    char name[64];
    int size;
    char data[1024];

    struct Directory* parent_directory;
};

struct Directory{
    struct File* files[1024];
    struct Directory* directories[8];
    int nf;
    int nd;
    char path[2048];

    char name[256];
    struct Directory* parent_directory;
};

void add_file(struct File* file, struct Directory* dir){
    if (file_count_limit_exceeded()) { 
        fputs("Error: max count of files exceeded!", stdout);
        return;
    }

    dir->files[dir->nf] = file;
    dir->nf++;

    file->parent_directory = dir;
}

void add_to_file(struct File* file, const char* str){
    strcpy(file->data, str);
}

void append_to_file(struct File* file, const char* str){
    strcat(file->data, str);
}

void pwd_file(struct File* file){
    fprintf(stdout, "%s/%s\n", file->parent_directory->path, file->name);
}

void add_directory(struct Directory* child, struct Directory* parent){
    parent->directories[parent->nd] = child;
    parent->nd++;

    sprintf(child->path, "%s/%s", parent->path, child->name);

    child->parent_directory = parent;
}

void pwd(struct Directory* directory){
    for (int dir_index = 0; dir_index < directory->nd; dir_index++){
        pwd(directory->directories[dir_index]);
    }

    for (int file_index = 0; file_index < directory->nf; file_index++){
        pwd_file(directory->files[file_index]);
    }
}

int main(){
    file_id = 0; // This variable will used to assign the unique id for the file

    // Creating the root folder

    struct Directory root;
    strcpy(root.path, "");
    root.nd = 0;
    root.nf = 0;

    // Adding 2 directories to root folder

    struct Directory root_home;
    strcpy(root_home.name, "home");
    root_home.nd = 0;
    root_home.nf = 0;

    struct Directory root_bin;
    strcpy(root_bin.name, "bin");
    root_bin.nd = 0;
    root_bin.nf = 0;

    add_directory(&root_home, &root);
    add_directory(&root_bin, &root);

    // Adding a file bash to the directory bin

    struct File bash;
    bash.id = file_id; file_id++;
    strcpy(bash.name, "bash");
    add_file(&bash, &root_bin);
    bash.size = strlen(bash.data);

    // Adding 2 files: ex3_1.c and ex3_2.c to the directory home

    struct File ex3_1_c;
    ex3_1_c.id = file_id; file_id++;
    strcpy(ex3_1_c.name, "ex3_1.c");
    add_to_file(&ex3_1_c, "int printf(const char * format, ...);");
    ex3_1_c.size = strlen(ex3_1_c.data);

    struct File ex3_2_c;
    ex3_2_c.id = file_id; file_id++;
    strcpy(ex3_2_c.name, "ex3_2.c");
    add_to_file(&ex3_2_c, "//This is a comment in C language");
    ex3_2_c.size = strlen(ex3_2_c.data);

    add_file(&ex3_1_c, &root_home);
    add_file(&ex3_2_c, &root_home);

    // Adding content to the bash file

    add_to_file(&bash, "Bourne Again Shell!!");

    // Appending the content to ex3_1.c file

    append_to_file(&ex3_1_c, "int main(){printf(”Hello World!”)}");

    // pwd

    pwd(&root);

    return 0;
}