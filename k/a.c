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
                    break;
                }
                break;
            }
            n1 += (int)name1[i];
            if(flag_com == 1)   break;
        }
                if(j_copy < length(name2) && n1 == n2){
            return -1;
        }
    }
    if(n1 > n2)   return 1;
    else if(n1 < n2)  return -1;
    else return 0;
}

void list_next(char* filename, list* head){
    list* current = (list*)malloc(sizeof(list));
    head->filename = filename;
    struct stat info;
    stat(filename, &info);
    head->filestat = info;
    head->next = NULL;
                            
    if(head->next == NULL){
        head->next = current;
        return;
    }
    list* temp = head;
    while(temp->next != NULL){
        temp = temp->next;
    }
    temp->next = current;
}

// void sort_list(list *listN){
//     list *temp = listN, *temp2;
//     while(temp->next != NULL) {
//         temp2 = temp->next; 
//         while(temp2->next != NULL) {
//             if(strcmp_lists(temp->filename, temp2->filename) > 0) {
//                 char *fname = temp->filename;
//                 temp->filename = temp2->filename;
//                 temp2->filename = fname;
//             }
//             temp2 = temp2->next;
//         }
//         temp = temp->next;
//     }
// }

// void print_list(list* listN){
//     sort_list(listN);
//     while(listN->next != NULL){
//         printf("%s\n", listN->filename);
//         listN = listN->next;
//     }
// }


// list* a_option(list* listN){
//     sort_list(listN);
//     return listN;
// }

void swap_lists(list* list1, list* list2){
    struct stat fileinfo;
    char* name = list1->filename;
    list1->filename = list2->filename;
    list2->filename = name;
    fileinfo = list1->filestat;
    list1->filestat = list2->filestat;
    list2->filestat = fileinfo;
}

list* not_option(list* listN, int n_opt){
    list* head = listN;
    list* current = (list*)malloc(sizeof(list));
    list* res = current;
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
    if(n_opt == 0)  sort_list(res);
    return res;
}

list* t_option(list* listN) {
    // listN = not_option(listN, 1);
    list* result = listN;
    list* current = (list*)malloc(sizeof(list));
    while(listN->next->filename != NULL){
        // if(listN->next->filename == NULL) break;
        // current = listN->next;
        // list* change = (list*)malloc(sizeof(list));
        // while(current->next != NULL){
            swap_lists(listN, listN->next);
        //     current = current->next;
        // }
        // current->next = change;
        printf("Hello %s: %ld\n", listN->filename, listN->filestat.st_mtim.tv_sec);
        listN = listN->next;
    }
    return result;
}

void files_of_dir(char* dir_name, int count_f, int index, int a_opt, int count_files){
    DIR* folder;
    struct dirent* entry;
    struct stat fileinfo;
    list* head = (list*)malloc(sizeof(list));
    list* current = head;
    int counter = 0;
    if(count_files > 0 && index == 0) printf("\n");
    if(count_f > 1 || count_files > 0)     printf("%s:\n", dir_name);
    folder = opendir(dir_name);
    stat(dir_name, &fileinfo);
    while((entry = readdir(folder))){
        if(a_opt != 1 && entry->d_name[0] == '.')     continue;
        list_next(entry->d_name, head);
        counter++;
        head = head->next;
    }
    folder = opendir("..");
    closedir(folder);
    if(S_ISDIR(fileinfo.st_mode) && counter == 0){
        if(index+1 != count_f) printf("\n");
        return;
    }
    sort_list(current);
    print_list(current);
    if(count_f > 1 && index+1 != count_f)     printf("\n");
}

char** compare_array(char** arr_str, int index){
    for(int i = 0; i < index; i++){
        for(int j = i+1; j < index; j++){
            if(strcmp_lists(arr_str[i], arr_str[j]) > 0){
                char* change = arr_str[i];
                arr_str[i] = arr_str[j];
                arr_str[j] = change;
            }
        }   
    }
    return arr_str;
}

int cmp_dirs(char* fd_name){
    int fd = open(fd_name, O_RDONLY);
    if(fd == 0 || fd == -1) return 1;
    close(fd);
    return 0;
}

void print_files(char** files, int length_arr){
    files = compare_array(files, length_arr);
    for(int i = 0; i < length_arr; i++){
        printf("%s\n", files[i]);
    }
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

void open_dir(list* listN, char** directories, int index, int a_opt){
    int flag = 0, flag2 = 0, ind = 0, flag_file = 0, ind_files = 0, count_f = index, flag_error = 0;
    char** dirs = (char**)malloc(index* sizeof(char*)), ** files = (char**)malloc(index* sizeof(char));
    list* listN_copy = listN;
    for(int i = 0; i < index; i++){
        while(listN->next != NULL){
            if(have_slash(directories[i]) == 0 && strcmp_lists(listN->filename, this_is_file_sl(directories[i])) == 0){
                    flag_error = 1, flag_file = 1;
                    break;
            }
            if(strcmp_lists(listN->filename, directories[i]) == 0 || (listN->filename[0] == '.' && cmp_dirs(directories[i]) == 0)){ 
                if(this_is_file(directories[i]) == 0){
                    files[ind_files++] = directories[i];
                    count_f--, flag_file = 1;
                }
                else    flag = 1, flag2 = 1;
                break;
            }
            listN = listN->next;
        }
        listN = listN_copy;
        if(flag_error == 1){
            printf("ls: cannot access '%s': Not a directory\n", directories[i]);
            count_f--, flag_error = 0;
        } if(flag2 == 0 && flag_file == 0){
            printf("ls: cannot access '%s': No such file or directory\n", directories[i]);
            count_f--;
        } if(flag2 == 1){
            dirs[ind++] = directories[i];
            flag2 = 0;
        }
        flag_file = 0;
    }
    if(ind_files > 0)   print_files(files, ind_files);
    if(flag == 1 && count_f == 1){
        files_of_dir(dirs[0], count_f, 0, a_opt, ind_files);
        return;
    }
    if(flag == 1 && count_f > 1){
        compare_array(dirs, ind);
        for(int i = 0; i < ind; i++){
            files_of_dir(dirs[i], count_f, i, a_opt, ind_files);
        }
    }
}

void option_funcftion(int argc, char** argv, list* listN){
    int fdir = 0, index = 0, flag_a = 0;
    char* dir; char** dirs_f = (char**)malloc(argc* sizeof(char*));
    list* current = listN;
    // if(argc == 1 && argv[1][0] != '-'){
    //     current = not_option(current, 0);
    //     print_list(current);
    //     return;
    // }
    for(int i = 1; i < argc; i++){
        // if(strcmp_lists(argv[i], "-a") == 0){
        //     current = a_option(current);
        //     flag_a = 1;
         if(strcmp_lists(argv[i], "-t") == 0){
            current = t_option(current);}
        // } else if(argv[i][0] == '-' && argv[i][1]){
        //     printf("ls: invalid option -- '%c'\nTry 'ls --help' for more information.", argv[i][1]);
        //     return;}
        // } else {
        //     fdir = 1;
        //     dir = (char*)malloc(length(argv[i])* sizeof(char));
        //     dirs_f[index] = (char*)malloc(length(argv[i])* sizeof(char));
        //     dir = argv[i];
        //     dirs_f[index++] = dir;
        // }
    }
    // if(fdir == 1 && index == 1)   open_dir(current, dirs_f, index, flag_a);
    // else if(fdir == 1 && index > 1)    open_dir(current, dirs_f, index, flag_a);
      print_list(current);
}

void main_function(int argc, char** argv) {
    DIR* folder;
    struct dirent* entry;
    list* head = (list*)malloc(sizeof(list));
    list* current = head;
    folder = opendir(".");

    while((entry = readdir(folder))){
        list_next(entry->d_name, head);
        head = head->next;
    }

    head->next = NULL;

    option_funcftion(argc, argv, current);
    closedir(folder);    
}

int main(int argc, char** argv) {
    main_function(argc, argv);

    return 0;
}




// void open_dir(list* listN, char** directories, int index, int count_f, int a_opt){
//     int flag = 0, flag2 = 0, ind = 0, flag_file = 0, ind_files = 0;
//     list* current = (list*)malloc(sizeof(list));
//     char** dirs = (char**)malloc(index* sizeof(char*)), ** files = (char**)malloc(index* sizeof(char*));
//     list* listN_copy = listN, * head_files = (list*)malloc(sizeof(list));
//     for(int i = 0; i < index; i++){
//         while(listN->next != NULL){
//             list* change = (list*)malloc(sizeof(list));
//             if(strcmp_lists(listN->filename, directories[i]) == 0 || listN->filename[0] == '.' && cmp_dirs(directories[i]) == 0){ 
//                 if(this_is_file(directories[i]) == 0){
//                     files[ind_files++] = directories[i];
//                     count_f--, flag_file = 1;
//                 }
//                 else    flag = 1, flag2 = 1;
//                 break;
//             }
//             listN = listN->next;
//         }
//         listN = listN_copy;
//         if(flag2 == 0 && flag_file == 0){
//             printf("ls: cannot access '%s': No such file or directory\n", directories[i]);
//             count_f--;
//         } if(flag2 == 1){
//             dirs[ind++] = directories[i];
//             flag2 = 0;
//         }
//         flag_file = 0;
//     }
//     if(ind_files > 0)   
//     if(flag == 1 && count_f == 1){
//         files_of_dir(dirs[0], count_f, 1, a_opt, ind_files);
//         return;
//     }
//     if(flag == 1 && count_f > 1){
//         compare_array(dirs, ind);
//         for(int i = 0; i < ind; i++){
//             files_of_dir(dirs[i], count_f, i, a_opt, ind_files);
//         }
//     }
// }


// list* t_option(list* listN){
//     // list* current;
//     // list* current_copy = current;
//     list* head = (list*)malloc(sizeof(list));
//     list* result = listN;
//     while(listN->next != NULL){
//         // list* change = (list*)malloc(sizeof(list));
//         list* current = listN->next;
//         // current->next = change;
//         printf("Hello %s: %ld = %s: %ld\n", listN->filename, listN->filestat.st_mtim.tv_sec, listN->next->filename, listN->next->filestat.st_mtim.tv_sec);
//         while(current != NULL){
//             if(listN->filestat.st_mtim.tv_sec <= current->filestat.st_mtim.tv_sec){
//                 if(listN->filestat.st_mtim.tv_sec < current->filestat.st_mtim.tv_sec || listN->filestat.st_mtim.tv_nsec < current->filestat.st_mtim.tv_nsec)    swap_lists(listN, current);
//             }
//             current = current->next;
//         }
//         // current->next = change;
//         // current = current->next;
//         // current = current_copy;
//         printf("Hello %s: %ld = %s: %ld\n", listN->filename, listN->filestat.st_mtim.tv_sec, listN->next->filename, listN->next->filestat.st_mtim.tv_sec);
//         listN = listN->next;
//     }
//     return result;
// }

// list* t_option(list* listN){
//     list* result = listN;
//     list* head = listN;
//     list* current = (list*)malloc(sizeof(list));
//     while(listN->next != NULL){
//         // current = listN->next;
//         // list* change = (list*)malloc(sizeof(list));
//         // while(current->next != NULL){
//             if(listN->filestat.st_mtim.tv_sec <= listN->next->filestat.st_mtim.tv_sec){
//                 if(listN->filestat.st_mtim.tv_nsec < listN->next->filestat.st_mtim.tv_nsec || listN->filestat.st_mtim.tv_nsec == listN->next->filestat.st_mtim.tv_nsec && strcmp_lists(listN->filename, listN->next->filename) > 0) swap_lists(listN, listN->next);
//             }
//         //     current = current->next;
//         // }
//         // current->next = change;
//         // printf("Hello %s: %ld\n", listN->filename, listN->filestat.st_mtim.tv_sec);
//         listN = listN->next;
//     }
//     printf("\n");
//     return result;
// }



// Hello Makefile: 1677482255 = README.md: 1677482250
// Hello Makefile: 1677482255 = README.md: 1677482250
// Hello file.c: 1677479098 = k: 1677226147
// Hello file.c: 1677479098 = k: 1677226147
// Hello m: 1677479098 = my_ls: 1677058052
// Hello m: 1677479098 = my_ls: 1677058052
// Hello my_ls.c: 1677145997 = o: 1677478012
// Hello my_ls.c: 1677145997 = my_ls.c: 1677145997
// Hello test.c: 1677147857 = (null): 0
// Hello test.c: 1677147857 = (null): 0