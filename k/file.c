#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <unistd.h>
#include <dirent.h>
#include <sys/stat.h>

typedef struct s_list{
    char* filename;
    struct stat filestat;
    struct s_list* next;
} list;

int length(char* string){
    int length = 0;
    for(int i = 0; string[i]; i++)  length++;
    return length;
}

int strcmp_lists(char* name1, char* name2){
    int n1 = 0, n2 = 0, i = 0,  j = 0, flag = 0, flag_com = 0, j_copy = 0;
    if(*name1 == *name2)  flag = 1;
    else    n1 += *name1, n2 += *name2;   
    if(flag == 1){
        for(i = 0; name1[i]; i++){
            for(j = j_copy; name2[j]; j++){
                n2 += (int)name2[j], j_copy++;
                if(name1[i] != name2[j]){
                    flag_com = 1;
                }
                break;
            }
            n1 += (int)name1[i];
            if(flag_com == 1)   break;
        }
            if(j_copy < length(name2) && n1 == n2)  return -1;
    }
    if(n1 > n2)   return 1;
    else if(n1 < n2)  return -1;
    else return 0;
}

void list_next(char* filename, list* head){
    struct stat fileinfo;
    stat(filename, &fileinfo);
    head->filename = filename;
    head->filestat = fileinfo;
    list* current = (list*)malloc(sizeof(list));
    head->next = current;
}

void sort_list(list *listN){
    list *head = listN, *temp;
    while(head->next != NULL) {
        temp = head->next; 
        while(temp->next != NULL) {
            if(strcmp_lists(head->filename, temp->filename) > 0) {
                char *fname = head->filename;
                head->filename = temp->filename;
                temp->filename = fname;
            }
            temp = temp->next;
        }
        head = head->next;
    }
}

void print_list(list* listN, int sorted){
    if(sorted == 0) sort_list(listN);
    while(listN->next != NULL){
        printf("%s\n", listN->filename);
        listN = listN->next;
    }
}

list* a_option(list* listN, int t_opt){
    if(t_opt == 0)    sort_list(listN);
    return listN;
}

void swap_lists(list* list1, list* list2){
    struct stat fileinfo;
    char* name = list1->filename;
    list1->filename = list2->filename;
    list2->filename = name;
    fileinfo = list1->filestat;
    list1->filestat = list2->filestat;
    list2->filestat = fileinfo;
}

list* not_option(list* listN, int sorted){
    list* head = listN,  * current = (list*)malloc(sizeof(list)),  * res = current;
    while(head->next != NULL){
        if(head->filename[0] == '.'){
            head = head->next;
            continue;
        }
        list* change = (list*)malloc(sizeof(list));
        current->filename = head->filename;
        current->filestat = head->filestat;
        current->next = change;
        current = current->next;
        head = head->next;
    }
    current = NULL;
    if(sorted == 0) sort_list(res);
    return res;
}

list* t_option(list* listN, int a_opt) {
    if(a_opt == 0)  listN = not_option(listN, 1);
    list* current = listN, * result = listN;
    while(listN->next != NULL){
        current = listN->next;
        while(current->next != NULL){
                if(listN->filestat.st_mtim.tv_sec < current->filestat.st_mtim.tv_sec)   swap_lists(listN, current);
                else if(listN->filestat.st_mtim.tv_sec == current->filestat.st_mtim.tv_sec && listN->filestat.st_mtim.tv_nsec < current->filestat.st_mtim.tv_nsec)  swap_lists(listN, current);
                else if(listN->filestat.st_mtim.tv_sec == current->filestat.st_mtim.tv_sec && listN->filestat.st_mtim.tv_nsec == current->filestat.st_mtim.tv_nsec && strcmp_lists(listN->filename, current->filename) > 0)  swap_lists(listN, current);
            current = current->next;
        }
        printf("%s = %ld\n", listN->filename, listN->filestat.st_mtim.tv_sec);
        listN = listN->next;
    }
    return result;
}


int cmp_dirs(char* fd_name){
    int fd = open(fd_name, O_RDONLY);
    if(fd == 0 || fd == -1) return 1;
    close(fd);
    return 0;
}

void print_files(list* files, int t_opt, int a_opt){
    if(t_opt == 1)  files = t_option(files, a_opt);
    print_list(files, t_opt);
}

int this_is_file(char* fname){
    struct stat fileinfo;
    int fd = open(fname, O_RDONLY);
    stat(fname, &fileinfo);
    if(S_ISDIR(fileinfo.st_mode))   return 1;
    close(fd);
    return 0;
}

char* this_is_file_sl(char* filename){
    char* str = (char*)malloc(length(filename)* sizeof(char));
    for(int i = 0; filename[i]; i++){
        if(filename[i] != '/')  str[i] = filename[i];
        else    break;
    }
    return str;
}

int have_slash(char* filename){
    char* str = this_is_file_sl(filename);
    if(this_is_file(str) == 1) return 1;
    for(int i = 0; filename[i]; i++){
        if(filename[i] == '/')  return 0;
    }
    return 1;
}

void files_of_dir(char* dir_name, int count_f, int index, int a_opt, int t_opt, int count_files){
    DIR* dirinfo;
    struct dirent* direct;
    struct stat fileinfo;
    list* head = (list*)malloc(sizeof(list)), * current = head;
    int counter = 0;
    if(count_files > 0 && index == 0)   printf("\n");
    if(count_f > 1 || count_files > 0)     printf("%s:\n", dir_name);
    dirinfo = opendir(dir_name);
    stat(dir_name, &fileinfo);
    while((direct = readdir(dirinfo))){
        if(a_opt != 1 && direct->d_name[0] == '.')     continue;
        list_next(direct->d_name, head);
        counter++;
        head = head->next;
    }
    dirinfo = opendir("..");
    closedir(dirinfo);
    if(S_ISDIR(fileinfo.st_mode) && counter == 0){
        if(index+1 != count_f) printf("\n");
        return;
    }
    if(t_opt == 0)  sort_list(current);
    else current = t_option(current, a_opt);
    print_list(current, t_opt);
    if(count_f > 1 && index+1 != count_f)     printf("\n");
}

void open_dir(list* listN, list* directories, int count_f, int a_opt, int t_opt){
    int flag = 0, flag2 = 0, ind = 0, flag_file = 0, ind_files = 0, flag_error = 0;
    list* listN_copy = listN, *listFiles = (list*)malloc(sizeof(list)), *currentFiles = listFiles, *dirs = (list*)malloc(sizeof(list)), *current_dirs = dirs;
    while(directories->next != NULL){
        while(listN->next != NULL){
            if(have_slash(directories->filename) == 0 && strcmp_lists(listN->filename, this_is_file_sl(directories->filename)) == 0){
                flag_error = 1, flag_file = 1;
                break;
            } if(strcmp_lists(listN->filename, directories->filename) == 0 || (listN->filename[0] == '.' && cmp_dirs(directories->filename) == 0) || (strcmp_lists(directories->filename, ".") == 0) || (directories->filename[0] == '/' && cmp_dirs(directories->filename) == 0)){
                if(this_is_file(directories->filename) == 0)   list_next(directories->filename, listFiles), listFiles = listFiles->next, ind_files++, count_f--, flag_file = 1;
                else    flag = 1, flag2 = 1;
                break;
            }
            listN = listN->next;
        }
        listN = listN_copy;
        if(flag_error == 1){
            printf("ls: cannot access '%s': Not a directory\n", directories->filename);
            count_f--, flag_error = 0;
        } if(flag2 == 0 && flag_file == 0){
            printf("ls: cannot access '%s': No such file or directory\n", directories->filename);
            count_f--;
        } if(flag2 == 1)    list_next(directories->filename, dirs), dirs = dirs->next, flag2 = 0;
        flag_file = 0;
        directories = directories->next;
    }
    dirs = NULL;
    if(ind_files > 0)   print_files(currentFiles, t_opt, a_opt);
    if(flag == 1 && count_f == 1)   files_of_dir(current_dirs->filename, count_f, 0, a_opt, t_opt, ind_files);
    if(flag == 1 && count_f > 1){
        if(t_opt == 0)  sort_list(current_dirs);
        else    current_dirs = t_option(current_dirs, 1);
        while(current_dirs->next != NULL){
            files_of_dir(current_dirs->filename, count_f, ind, a_opt, t_opt, ind_files);
            ind++;
            current_dirs = current_dirs->next;
        }
    }
}

void option_funcftion(int argc, char** argv, list* listN){
    int fdir = 0, index = 0, a_opt = 0, t_opt = 0;
    list* current = listN, *dirs_f = (list*)malloc(sizeof(list)), *current_dirs_f = dirs_f;
    if(argc == 1){
        current = not_option(current, 0);
        print_list(current, 0);
        return;
    }
    for(int i = 1; i < argc; i++){
        if(strcmp_lists(argv[i], "-at") == 0 || strcmp_lists(argv[i], "-ta") == 0)  a_opt = 1, t_opt = 1;
        else if(strcmp_lists(argv[i], "-t") == 0) t_opt = 1;
        else if(strcmp_lists(argv[i], "-a") == 0)  a_opt = 1;
        else if(argv[i][0] == '-' && argv[i][1]){
            printf("ls: invalid option -- '%c'\nTry 'ls --help' for more information.", argv[i][1]);
            return;
        }
        else    list_next(argv[i], dirs_f), dirs_f = dirs_f->next, index++, fdir = 1;
    }
    if(t_opt == 1 && fdir == 0)    current = t_option(current, a_opt);
    if(a_opt == 1 && fdir == 0)     current = a_option(current, t_opt);
    if(fdir == 1 && index == 1)   open_dir(current, current_dirs_f, index, a_opt, t_opt);
    if(fdir == 1 && index > 1)    open_dir(current, current_dirs_f, index, a_opt, t_opt);
    if(fdir != 1)   print_list(current, t_opt);
}

void main_function(int argc, char** argv) {
    DIR* dirinfo;
    struct dirent* direct;
    list* head = (list*)malloc(sizeof(list)), * current = head;
    dirinfo = opendir(".");
    while((direct = readdir(dirinfo))){
        list_next(direct->d_name, head);
        head = head->next;
    }
    head = NULL;
    option_funcftion(argc, argv, current);
    closedir(dirinfo);    
}

int main(int argc, char** argv) {
    main_function(argc, argv);

    return 0;
}