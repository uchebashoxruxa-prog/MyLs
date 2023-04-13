#include <stdio.h>
#include <stdlib.h>
#include <sys/stat.h>
#include <dirent.h>
#include <fcntl.h>

typedef struct s_listnode {
    char* filename;
    struct stat filestat;
    struct s_listnode* next;
} listnode;

int length(char* str){
    int length = 0;
    for(int i = 0; str[i] != '\0'; i++){
        length++;
    }
    return length;
}

int strcmp_listNames(char* name1, char* name2){
    int i = 0;
    for(; name1[i] == name2[i] && name1[i] != '\0' && name2[i] != '\0'; i++);
    if(length(name1) == length(name2) && ((int)name1[i] - (int)name2[i]) == 0)     return 0;
    return (int)name1[i] - (int)name2[i];
}

void init_list(listnode *listN, char* filename){
    listnode *tmp = (listnode*)malloc(sizeof(listnode));
    struct stat fs;
    stat(filename, &fs);
    listN->filename = filename;
    listN->filestat = fs;
    listN->next = tmp;
}

void swap_listNames(char** name1, char** name2){
    char* name = *name1;
    *name1 = *name2;
    *name2 = name;
}

listnode* sort_list(listnode* listN){
    listnode* head = listN, *current;
    while(head->next != NULL){
        current = head->next;
        while(current->next != NULL){
            if(strcmp_listNames(head->filename, current->filename) > 0){
                swap_listNames(&head->filename, &current->filename);
            }
            current = current->next;
        }
        head = head->next;
    }
    return listN;
}

void print_list(listnode *listN, int flagT){
    if(flagT == 0)    listN = sort_list(listN);
    while(listN->next != NULL){
        printf("%s\n", listN->filename);
        listN = listN->next;
    }
    listN = NULL;
    free(listN);
}

listnode* not_option(listnode* listN){
    listnode* head = listN, *current = (listnode*)malloc(sizeof(listnode));
    listnode* res = current;
    while(head->next != NULL){
        if(head->filename[0] == '.'){
            head = head->next;
            continue;
        }
        init_list(current, head->filename);
        current = current->next;
        head = head->next;
    }
    current = NULL;
    return res;
}

void wrong_option(char* optName){
    for(int i = 1; optName[i] != '\0'; i++){
        if(optName[i] != 't' || optName[i] != 'a'){
            printf("ls: invalid option -- '%c'\nTry 'ls --help' for more information.\n", optName[i]);
            break;
        }
    }
}

listnode* a_option(listnode* listN, int flagT) {
    if(flagT == 0){
        listN = sort_list(listN);
    }
    return listN;
}


listnode* t_option(listnode* listN, int flagA){
    if(flagA == 0)  listN = not_option(listN);
    listnode* head = listN, * current;
    struct stat fs1;
    struct stat fs2;
    while(head->next != NULL){
        current = head->next;
        while(current->next != NULL){
            stat(head->filename, &fs1);
            stat(current->filename, &fs2);
            if(fs1.st_mtim.tv_sec < fs2.st_mtim.tv_sec){
                swap_listNames(&head->filename, &current->filename);
            } else if(fs1.st_mtim.tv_sec == fs2.st_mtim.tv_sec && fs1.st_mtim.tv_nsec <= fs2.st_mtim.tv_nsec){
                swap_listNames(&head->filename, &current->filename);
            }
            current = current->next;
        }
        head = head->next;
    }
    return listN;
}

void print_files(listnode* files, int flagT){
    if(flagT == 0)  files = sort_list(files);
    else files = t_option(files, 0);
    print_list(files, flagT);
}

void print_directories(listnode* directories, int flagA, int flagT, int lengthList, int countFiles){
    if(flagT == 1 && lengthList - countFiles > 1){
        directories = t_option(directories, 1);
    } else {
        directories = sort_list(directories);
    }
    if(countFiles > 0)  printf("\n");
    while(directories->next != NULL){
        if(lengthList > 1)  printf("%s:\n", directories->filename);
        DIR* folder = opendir(directories->filename);
        struct dirent *entry;
        listnode* head = (listnode*)malloc(sizeof(listnode)), *current = head;

        while((entry = readdir(folder))){
            init_list(head, entry->d_name);
            head = head->next;    
        }
        head = NULL;
        folder = opendir("..");
        closedir(folder);

        if(flagA == 0)  current = not_option(current);
        if(flagT == 1)  current = t_option(current, flagA);

        print_list(current, flagT);
        if(lengthList > 1 && directories->next->next != NULL)  printf("\n");
        directories = directories->next;
    }
}

int openFile(char* name){
    int fopen = open(name, O_RDONLY);
    if(fopen == 0 || fopen == -1){
        return 1;
    }
    return 0;
}

void openDirectory(listnode* listN, listnode* mainDir, int flagA, int flagT, int lengthList){
    listnode* head = (listnode*)malloc(sizeof(listnode)),* current = head, *currentListN= listN;
    listnode* files = (listnode*)malloc(sizeof(listnode)), * dirs = (listnode*)malloc(sizeof(listnode));
    listnode* currentFiles = files, * currentDirs = dirs;
    int flagErrorNames = 0, countFiles = 0;
    struct stat fs;
    while(mainDir->next != NULL){
        while(listN->next != NULL){
            if(strcmp_listNames(listN->filename, mainDir->filename) == 0 || (mainDir->filename[0] == '/' && (openFile(mainDir->filename)) == 0)){
                init_list(head, mainDir->filename);
                head = head->next;
                flagErrorNames = 1;
                break;
            }
            listN = listN->next;
        }
        if(flagErrorNames == 0){
            printf("ls: cannot access '%s': No such file or directory\n", mainDir->filename);
            lengthList--;
        }
        flagErrorNames = 0;
        listN = currentListN;
        mainDir = mainDir->next;
    }
    head = NULL;

    while(current->next != NULL){
        stat(current->filename, &fs);
        if( S_ISDIR(fs.st_mode) || current->filename[0] == '/'){
            init_list(dirs, current->filename);
            dirs = dirs->next;
        } else if( S_ISDIR(fs.st_mode) == 0){
            init_list(files, current->filename);
            countFiles++;
            files = files->next;
        }
        current = current->next;
    }
    dirs = NULL, files = NULL;
    if(countFiles > 0)  print_files(currentFiles, flagT);
    if(lengthList - countFiles > 0)   print_directories(currentDirs, flagA, flagT, lengthList, countFiles);
}

void my_ls(int argc, char** argv, listnode* listN) {
    int flagA = 0, flagT = 0, fdir = 0, length = 0;
    listnode* tmpNames = (listnode*)malloc(sizeof(listnode)), * current = tmpNames;
    if(argc == 1){
        listN = not_option(listN);
        print_list(listN, flagT);
        return;
    }
    for(int i = 1; i < argc; i++){
        if(strcmp_listNames(argv[i], "-at") == 0 || (strcmp_listNames(argv[i], "-ta") == 0)){
            flagA = 1, flagT = 1;
        } else if(strcmp_listNames(argv[i], "-a") == 0){
            flagA = 1;
        } else if(strcmp_listNames(argv[i], "-t") == 0){
            flagT = 1;
        } else if(argv[i][0] == '-' && argv[i][1]){
            wrong_option(argv[i]);
            return;
        } else {
            init_list(tmpNames, argv[i]);
            tmpNames = tmpNames->next;
            fdir = 1, length++;
        }
    }
    tmpNames = NULL;
    if(flagA == 1 && fdir == 0){
        listN = a_option(listN, flagT);
    } else if(flagT == 1 && fdir == 0){
        listN = t_option(listN, flagA);
    } else if(fdir == 1){
        openDirectory(listN, current, flagA, flagT, length);
    }
    if(fdir == 0){
        print_list(listN, flagT);
    }
}

int main(int argc, char** argv) {

    DIR *folder;
    struct dirent* entry;
    folder = opendir(".");
    listnode* listN = (listnode*)malloc(sizeof(listnode));
    listnode* current = listN;

    while((entry = readdir(folder))){
        init_list(listN, entry->d_name);
        listN = listN->next;
    }
    listN = NULL;

    my_ls(argc, argv, current);
    free(listN);
    free(current);

    closedir(folder);

    return 0;
}