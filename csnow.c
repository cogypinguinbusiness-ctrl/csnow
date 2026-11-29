#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <windows.h>
#include <string.h>
#define g  "\033[32m" //green
#define r    "\033[31m" //red
#define dg "\033[38;5;22m" //dark green
#define b  "\033[38;5;130m" //brown
#define reset  "\033[0m"

typedef struct {
    int  x;
    int  y;
    int  speed;
    char shape;

} init_flakes;


typedef struct {
    int x;
    int y;
    int w;
    int h;
    char shape[10][20];

} tree;

void draw_tree(int w,int h){
        tree tree = {
    .w = 20,
    .h = 10,
    .shape = {
        "        *",
        "      /**o\\",
        "     /*****\\",
        "    /**o****\\",
        "   /*********\\",
        "  /***********\\",
        " /o********o***\\",
        "/****************\\",
        "       mmmm ",
        "       mmmm  "
    }
};
    tree.x = w / 2 - 10;
    int fuck_off = h - tree.h;
    tree.y = fuck_off;
    for (int i = 0; i < tree.h; i++) {
        printf("\033[%d;1H", tree.y + i + 1);
        for (int s = 0; s < tree.x; s++) {
            printf(" ");
        }
        for (int j = 0; tree.shape[i][j] != '\0'; j++) {
            if(tree.shape[i][j]=='*'){
                printf("%s%c%s",dg,tree.shape[i][j],reset);
            }else if(tree.shape[i][j]=='m'){
                printf("%s%c%s",b,tree.shape[i][j],reset);
            }else if(tree.shape[i][j]=='o'){
                printf("%s%c%s",r,tree.shape[i][j],reset);
            }else if (tree.shape[i][j]=='/'|| tree.shape[i][j]=='\\'){
                printf("%s%c%s",g,tree.shape[i][j],reset);
            }else{
                printf("%c",tree.shape[i][j]);
            }
        }
        printf("\n");
    }

}


int get_terminal_size(int *width, int *height) {

    HANDLE console = CreateFileA(
        "CONOUT$",
        GENERIC_READ | GENERIC_WRITE,
        FILE_SHARE_READ | FILE_SHARE_WRITE,
        NULL,
        OPEN_EXISTING,
        0,
        NULL
    );

    if (console == INVALID_HANDLE_VALUE) {
        return 0;
    }

    CONSOLE_SCREEN_BUFFER_INFO csbi;

    if (!GetConsoleScreenBufferInfo(console, &csbi)) {
        CloseHandle(console);
        return 0;
    }

    *width = csbi.srWindow.Right - csbi.srWindow.Left + 1;
    *height = csbi.srWindow.Bottom - csbi.srWindow.Top + 1;

    CloseHandle(console);

    return 1;
}


int main (int argc, char *argv[]) {

    if (argc >1 && strcmp(argv[1], "--version")==0) {
        printf("Version 0.0.2\n");
        return 0;
    }

    if (argc > 1 && strcmp (argv[1], "--help")==0) {
        printf(
                "csnow - Terminal snowfall animation\n\n"
                "Usage:\n"
                "  csnow [NUMBER] [OPTION]\n\n"
                "Arguments:\n"
                "  NUMBER       Set the number of snowflakes (default: 30)\n\n"
                "Options:\n"
                "  --help       Display this help message\n"
                "  --version    Display the program version\n\n"
                "Examples:\n"
                "  csnow\n"
                "  csnow 40\n"
                "  csnow 100\n"
                "  csnow --help\n"
                "  csnow --version\n\n"

                "IMPORTANT:\n Number cannot be negative.\n the programm will defaul to 30 if your number is <0!"
            );
        return 0;
    }

    int count = 30;
    
    if (argc >1) {
    count = atoi(argv[1]);
    if (count <= 0) {
        count = 30;
    } }

    srand(time(NULL));
    int w,h;
    get_terminal_size(&w,&h);

    init_flakes snowflakes[count];

    for (int i = 0; i < count; i++) {
        snowflakes[i].shape = '*';
        snowflakes[i].x = rand() % w;
        snowflakes[i].y = rand() % h;
    }

    for (int i = 0; i < count; i+=2) {
        snowflakes[i].shape = '.';
        snowflakes[i].x = rand() % w;
        snowflakes[i].y = rand() % h;
    }

    while(1){
        system("cls");
        draw_tree(w,h);
    for (int i = 0; i < count; i++){
        snowflakes[i].y++;
        printf("\033[%d;%dH", snowflakes[i].y + 1, snowflakes[i].x + 1);
        printf("%c", snowflakes[i].shape);
        if (snowflakes[i].y >= h) {
        snowflakes[i].y = 0;
        snowflakes[i].x = rand() % w;
        snowflakes[i].y++;
     }
        
    }   
    }
    
    return 0;
}
