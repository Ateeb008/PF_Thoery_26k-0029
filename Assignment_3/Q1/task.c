/*Assignment 3 
 ===> subject:  Programing Fundamental
 ===> Written by: Muhammad Ateeb(26k-0029)*/
#include<stdio.h>
#include<stdlib.h>

//function that allocates an N x N grid using double pointers
int **allocateGrid(int N){
    int **grid = (int **)malloc(N *sizeof(int *));
    if(!grid){
        perror("Memory Allocation failed");
        exit(EXIT_FAILURE);
    }//end if

    for(int i=0; i< N; i++){
        grid[i]= (int *)malloc (N * sizeof(int *));
        if(!grid[i]){
            perror("Memory allocation failed");
            exit(EXIT_FAILURE);
        }//end if
    }//end for loop
    return grid;
}

//frees an N x N grid
void freeGrid(int **grid, int N){
    for(int i =0; i<N; i++){
        free(grid[i]);
    }// end for loop; this loop free each individual row 
    free(grid);// freea outer aryy of row pointers
}

//counts live neighbours around (r, c)
int countLiveNeighbours(int **grid, int N, int r, int c){
    int count = 0;
    for(int dr=-1; dr<=1; dr++){
        for(int dc=-1;dc<=1; dc++){
            if(dr == 0 && dc == 0) continue;
            int nr = r +dr;         //nr = neighbour cells in row
            int nc = c+ dc;         // nc = neighbour cell in column
            if(nr>=0 && nr< N && nc>= 0 && nc < N){
                count += grid[nr][nc];
            }// end if
        }//end inner loop
    }//end inner loop
    return count;
}//end function

void printGrid(int **gird, int N, int gen){
    printf("Generation %d: \n", gen);
    for(int i=0; i<N; i++){
        for(int j=0;j<N;j++){
            printf("%d",gird[i][j]);
        }//end inner loop
        printf("\n");
    }//end outer loop
    printf("\n");
}//end function 

int main(int argc, char *argv[]){
    if(argc !=2){
        fprintf(stderr, "Usage: %a <input_file.txt>\n", argv[0]);
        return EXIT_FAILURE;
    }

    FILE *fp = fopen(argv[1], "r");
    if(!fp){
        perror("Error openning input file");
        return EXIT_FAILURE;
    }

    int N,G;
    if(fscanf(fp, "%d %d" , &N , &G) != 2 || N <=0 || G<0){
        fprintf(stderr, "Invalid grid dimensions or generation count. \n");
        fclose(fp);
        return EXIT_FAILURE;
    }

    int **curr_grid = allocateGrid(N);
    int **next_grid = allocateGrid(N);

    for(int i=0;i<N,i++){
        for(int j=0;j<N;j++){
            if(fscanf(fp, "%d" , &curr_grid[i][j]) !=1)){
                
            }
        }
    }
}