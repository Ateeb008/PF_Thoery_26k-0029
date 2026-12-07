#include<stdio.h>
#include<stdlib.h>

int main(void){
    int n;
    printf("ENter an add value of N(>=3):");
    if(scanf("%d", &n) != 1 ||n<3 ||n%2 == 0){
        printf("Invalid input: N must be an odd integer>=3.\n");
        return 1;
    }

    int width = 4*n -3;         /*number of columns*/
    int height =2*n-1;          /*number of rows*/
    int center = 2*n-2;          /*column of the apex*/


    char *canvas= malloc((size_t)width * height);
    if(canvas==NULL){printf("Out of memory\n"); return 1;}
    for(int i=0; i<width*height; i++)
    canvas[i] = ' ';
    #define PUT(r,c) (canvas[(r) * width + (c)] = '*')

    /*Upeeer side*/
    for(int r=0; r<n; r++){
        PUT(r, center-2*r);
        PUT(r, center+2 *r);
    }
    /*Lower side*/
    for(int k=1; k<n; k++){
        PUT(n-1+k, k);
        PUT(n-1+k, width -1-k);
    }
    /*Bottom side*/
    for(int i=0;i<n;i++){
        PUT(height-1,(n-1)+2 *i);
    }

    /*print row by row*/
    for(int r=0;r<height;r++){
        int last = width-1;
        while(last>=0 && canvas[r * width +last] ==' ') last--;
        for(int c=0;c<=last;c++) putchar(canvas[r*width +c]);
        putchar('\n')
    }
    free(canvas);
    return 0;
}