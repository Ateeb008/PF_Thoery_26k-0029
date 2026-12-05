/*Written by M.Ateeb (26k-0029*/

#include<stdio.h>
#include<stdlib.h>
#include<math.h>

typedef struct{
    float *block;
    float **rows;
    float ***sheets;
}Volume;

static int allocVolume(Volume *v, int n){
    size_t n2 = (size_t)n * n, n3 = n2*n;
    v->block = (float * )calloc(n3, sizeof(float));
    v->rows = (float **)malloc(n2*sizeof(float*));
    v->sheets = (float ***)malloc((size_t)n * sizeof(float**));

    if(!v->block || !v->rows || v->sheets)return 0;
    for(size_t i=0; i<n2; i++)v->rows[i]= v->block+i*n;
    for(int s=0; s<n; s++) v->sheets[s] = v->rows +(size_t)s *n;
    return 1;
}

static void freeVolume(Volume *v){
    free(v->sheets); free(v->rows);free(v->block);
    v->sheets = NULL; v->block=NULL; v->rows= NULL;
}

void fft1D(float *real , float *imag, int N){
    for(int i=1, j=0;i<N; i++){
        int bit=N>>1;
        for(; j &bit; bit>>=1) j^=bit;
        j^=bit;
        if(i<j){
            float t= real[i];real[i]= real[j];real[j]=t;
            t=imag[i]; imag[i]=imag[j]; imag[j]= t;
        }
    }

    for(int len =2;len<=N;len<<=1){
        double ang=-2.0*M_PI/ len;
        for(int i=0; i<N; i+=len){
            for(int k=0;k<len/2;k++){
                float wr= (float)cos(ang*k), wi=(float)sin(ang*k);
                int a=i+k, b= i+k+len/2;
                float xr = real[b]*wr-imag[b]*wi;
                float xi= real[b]*wi+imag[b]*wr;
                real[b]=real[a]-xr; imag[b]= imag[a]-xi;
                real[a]+=xr;        imag[a]+=xi;
            }
        }
    }

}

void fft2D(float **real_sheet, float **imag_sheet, int N){

    for(int i=0;i<N;i++)fft1D(real_sheet[i], imag_sheet[i],N);

    float *tr = (float*)malloc((size_t)N * sizeof(float));
    float *ti=(float*)malloc((size_t)N*sizeof(float));
    if(!tr ||!ti){fprintf(stderr, "fft2D: out of memory\n"); exit(1);}
    for(int j=0; j<N;j++){
        for(int i=0;i<N;i++)    {   tr[i]=real_sheet[i][j]; 
            ti[i]= imag_sheet[i][j];}
        fft1D(tr,ti,N);
        for(int i=0;i<N;i++){real_sheet[i][j] = tr[i]; imag_sheet[i][j];}
    }
    free(tr);
    free(ti);
}

int main(int argc, char *argv[]){
    const char *fname = (argc >=2) ? argv[1]:"grid3d.txt";
    FILE *fp = fopen(fname,"r");
    if(!fp){fprintf(stderr,"Error: cannot open '%s\n",fname);return 1;}

    int N;
    if(fscanf(fp,"%d", &N) !=1 || N<=0 || (N &(N-1))!=0){
        fprintf(stderr,"Error: N must be a positive power of two\n");
        fclose(fp);return 1;
    }

    Volume re= {0}, im={0}, tre={0}, tim={0};
    if(!allocVolume(&re, N)||!allocVolume(&im,N)||
    !allocVolume(&tre, N)||!allocVolume(&tim, N)){
        fprintf(stderr, "Error: memory allocation failed\n");
        freeVolume(&re); freeVolume(&im); freeVolume(&tre); freeVolume(&tim);
        fclose(fp); return 1;
    }

    for(int s=0; s<N;s++)
        for(int r=0;r<N;r++)
            for(int c=0;c<N;c++)
                if(fscanf(fp,"%f",&re.sheets[s][r][c]) !=1){
                   fprintf(stderr,"Error: not enough Data in file\n");
                freeVolume(&re); freeVolume(&im); freeVolume(&tre); freeVolume(&tim);
                fclose(fp); 
                return 1;
                }
    fclose(fp);

    for(int s=0; s<N; s++) fft2D(re.sheets[s], im.sheets[s], N);

    for(int s=0;s<N; s++)
        for(int r=0; r<N;r++)
                for(int c=0;c<N;c++){
                    tre.sheets[c][r][s]= re.sheets[s][r][c];
                    tim.sheets[c][r][s]=im.sheets[s][r][c];
                }


    for(int c=0;c<N;c++)
        for(int r=0;r<N;r++)
        ff1D(tre.sheets[c][r], tim.sheets[c][r], N);

    printf("Magnitude of 3D-FFT spectrum, slice z=0:\n");
    for(int y=0;y<N;y++){
        for(int x=0;x<N;x++){
            float a = tre.sheets[0][y][x], b= tim.sheets[0][y][x];
            printf("%9.4f", sqrt(a*a + b*b));
            }
            printf("\n");
        }

        freeVolume(&re); freeVolume(&im); freeVolume(&tre); freeVolume(&tim);
        return 0;
}
