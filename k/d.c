#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>

int length(char* str){
    int length = 0;
    for(int i = 0; str[i]; i++){
        length++;
    }
    return length;
}

int my_well(char* param_1, char* param_2){
    int well_p = 0;
    for(int i = 0; param_1[i]; i++){
        if(param_1[i] == param_2[i])    well_p++;
    }
    return well_p;
}

int my_miss(char* param_1, char* param_2){
    int miss_p = 0;
    for(int i = 0; param_2[i]; i++){
        if(param_1[i] != param_2[i])    miss_p++;
    }
    return miss_p;
}

int wrong_n (char* param_1){
    if(length(param_1) != 4)    return 1;
    for(int i = 0; param_1[i]; i++){
        if(param_1[i] < '0' || param_1[i] >= '9')   return 1;
    }
    return 0;
}

char* read_n() {
    char* str = (char*)malloc(sizeof(char)* 100), ch;
    int index = 0;
    while(read(0, &ch, 1) > 0){
        if(ch != '\n')  str[index++] = ch;
        else return str;
    }
    return NULL;
}

// void my_main_master_func() {
    
// }

void my_mastermind(int argc, char** argv){
    char* input = read_n();
    char* output = "1234";
    char* secret_code = (char*)malloc(sizeof(char)* 100);
    int attempts = 10;
    int well_p = 0, miss_p = 0;
    for(int i = 0; i < argc; i++){
        if(strcmp(argv[i], "-c") == 0)  secret_code = argv[i+1];
        if(strcmp(argv[i], "-t") == 0)  attempts = atoi(argv[i+1]);
    }
    
    if(wrong_n(input) == 1)    printf("Wrong input!");
    else {
        well_p = my_well(input, output);
        miss_p = my_miss(input, output);
        if(well_p == 4){
            printf("Congratz! You did it!");
            return;
        }
        printf("Well placed: %d\n", well_p);
        printf("Miss placed: %d\n", miss_p);
    }
}

int main(int argc, char** argv) {
    
    my_mastermind(argc, argv);
    
    return 0;
}