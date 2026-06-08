#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <dirent.h>
#include <sys/wait.h>

typedef struct {
    char* cmd;
    char* desc;
    void (*func)(int argc, char *argv[]);
} Command;


void cmd_help(int argc, char *argv[]);
void cmd_exit(int argc, char *argv[]);
void cmd_echo(int argc, char *argv[]);
void cmd_pwd(int argc, char *argv[]);
void cmd_cd(int argc, char *argv[]);
void cmd_ls(int argc, char *argv[]);
void cmd_clear(int argc, char *argv[]);


Command commands[] = {
    {"help", "show this help message", cmd_help},
    {"exit", "exit shell", cmd_exit},
    {"echo", "print text", cmd_echo},
    {"pwd", "print current directory", cmd_pwd},
    {"cd", "change current directory", cmd_cd},
    {"ls", "list all files in a directory", cmd_ls},
    {"clear", "clear the terminal", cmd_clear},
};

int command_count = sizeof(commands) / sizeof(Command);


void cmd_help(int argc, char *argv[]) {
    printf("\nEgg Shell.\n\n");
    printf("Basic commands:\n");

    for (int i = 0; i < command_count; i++) {
        printf("%-8s : %s\n", commands[i].cmd, commands[i].desc);
    }
    printf("\nRun external programs:\n");
    printf("- ./program : run a file in the current directory\n");
    printf("- command   : run system programs (e.g. ls, cat, python)\n\n");
}

void cmd_exit(int argc, char *argv[]) {
    if (argc > 1) {
        printf("Invalid arguments: %s\n", argv[1]);
    } else {
        printf("Goodbye!\n");
        exit(0);
    }
}

void cmd_echo(int argc, char *argv[]) {
    for (int i = 1; i < argc; i++) {
        printf("%s ", argv[i]);
    }
    printf("\n");
}

void cmd_pwd(int argc, char *argv[]) {
    char cwd[256];

    if (getcwd(cwd, sizeof(cwd)) != NULL) {
        printf("%s\n", cwd);
    } else {
        perror("pwd");
    }
}

void cmd_cd(int argc, char *argv[]) {
    char *path = argv[1];
    int result = chdir(path);
    if (result == 0) {
        chdir(path);
    } else {
        perror("cd");
    }
}

void cmd_ls(int argc, char *argv[]) {
    struct dirent *entry;
    char *path;
    int print_hidden_file = 0;
    if (argc == 1) {
        path = ".";
    } else if (argc == 2 && strcmp(argv[1], "-a") == 0){
        path = ".";
        print_hidden_file = 1;
    } else if (argc == 3 && strcmp(argv[1], "-a") == 0){
        path = argv[1];
        print_hidden_file = 1;
    } else if (argc == 2){
        path = argv[1];
    } else {
        printf("ls: Invalid arguments\n");
        return;
    }
    DIR *dir = opendir(path);
    if (dir == NULL) {
        perror("ls");
        return;
    }
    int stop = 0;
    int newlinein = 0;
    
    while (1) {
        entry = readdir(dir);
        if (newlinein == 8) {
            printf("\n");
            newlinein = 0;
        }
        if (entry != NULL && print_hidden_file == 1) {
            printf("%-20s", entry->d_name);
            newlinein += 1;
        } else if (entry != NULL && print_hidden_file == 0) {
            if (entry->d_name[0] != '.' && strcmp(entry->d_name, ".") != 0) {
                printf("%-20s", entry->d_name);
                newlinein += 1;
            }
        } else {
            break;        
        }

    }
    printf("\n");
    closedir(dir);
}

void cmd_clear(int argc, char *argv[]) {
    printf("\033[H\033[J");
}

int main() {
    char input[120];

    while (1) {
        printf("egg-shell> ");
        fgets(input, sizeof(input), stdin);
        input[strcspn(input, "\n")] = 0;

        char *argv[10];
        int argc = 0;

        char *token = strtok(input, " ");
        while (token != NULL) {
            argv[argc++] = token;
            token = strtok(NULL, " ");
        }

        if (argc == 0) continue;

        int found = 0;
        for (int i = 0; i < command_count; i++) {
            if (strcmp(argv[0], commands[i].cmd) == 0) {
                commands[i].func(argc, argv);
                found = 1;
                break;
            }
        }

        if (!found) {
            int pid = fork();
            argv[argc] = NULL;
            if (pid == 0) {
                execvp(argv[0], argv);
                perror("execvp");
                exit(1);
            } else if (pid > 0){
                waitpid(pid, NULL, 0);
            } else {
                perror("fork");
                printf("Unknown command: %s\n", argv[0]);
            }
        }
    }
}