/*Written by M.Ateeb(26k-0029*/
#include<stdio.h>
#include<stdlib.h>


static int **allocGrid(int n){
    int **g= (int **)malloc((size_t)n * sizeof(int*));
    if(g==NULL) return NULL;
    for(int i=0; i<n; i++){
        g[i] = (int *)calloc((size_t)n, sizeof(int));
        if(g[i]==NULL){
            for(int j=0;j<i;j++)free(g[i]);
            free(g);
            return NULL;
        }
    }
    return g;
}

static void freeGrid(int **g, int n){
    if(g==NULL) return;

    for(int i=0;i<n;i++){
        free(g[i]);
    }
        free(g);
    
}

static int countNeighbors(int**g, int n, int r, int c){
    int count =0;
    for(int dr = -1; dr <=1; dr++)
    for(int dc =-1; dc<=1; dc++){
        if(dr ==0 && dc == 0)continue;
        int rr = r+dr, cc = c+dc;
        if(rr >=0 && rr<n && cc>=0 && cc<n) count +=g[rr][cc];
    } 
    return count;
}

static void printGrid(int **g, int n, int gen){
    printf("Generation %d: \n", gen);
    for(int i=0;i<n;i++){
        for(int j=0; j<n;j++)printf("%c",g[i][j]? '#':'-');
        printf("\n");
    }
    printf("\n");
}


int main(int argc, char *argv[]){
    if(argc != 2){
        fprintf(stderr, "Error: expected 1 argument.\nUsage: %s<input_file>\n", argv[0]);
        return 1;
    }

    FILE *fp=fopen(argv[1], "r");
    if(fp =NULL){
        fprintf(stderr, "Error: cannot open file '%s'\n", argv[1]);
        return 1;

    }
     int n, generations;
     if(fscanf(fp, "%d %d", &n,&generations) !=2 || n<=0 || generations < 0){
        fprintf(stderr, "Error: Invalid N or G in file.\n");
        fclose(fp);
        return 1;
     }


    int **curr_grid = allocGrid(n);
    int **next_grid = allocGrid(n);
    if(curr_grid ==NULL || next_grid ==NULL){
        fprintf(stderr, "Error: memory allocation failed\n");
        freeGrid(curr_grid, n);
        freeGrid(next_grid, n);
        fclose(fp);
        return 1;
    }

    for(int i=0; i<n; i++){
        for(int j=0; j<n; j++){
            if(fscanf(fp, "%d", &curr_grid[i][j]) != 1 || (curr_grid[i][j] != 0 && curr_grid[i][j]!=1)){
                fprintf(stderr, "Error: bad cell value at row%d, col %d\n", i, j);
                freeGrid(curr_grid, n);
                freeGrid(next_grid, n);
                fclose(fp);
                return 1;
            }
            fclose(fp);
        }
    }
    
    printGrif(curr_grid, n, 0);

    for(int gen = 1; gen <=generations; gen++){
        for(int i=0; i<n;i++){
            for(int j=0;j<n;j++){
                int nb = countNeighbors(curr_grid,n,i,j);
                if(curr_grid[i][j] == 1)    next_grid[i][j]=(nb ==2 || nb==3)? 1:0;
                else
                    next_grid[i][j] = (nb==3) ? 1:0;
            }
        }

        int **temp = curr_grid;
        curr_grid = next_grid;
        next_grid = temp;

        printGrid(curr_grid, n,gen);
    }

    freeGrid(curr_grid, n);
    freeGrid(next_grid, n);
    return 0;

}
