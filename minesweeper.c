#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>


#define TABLE_SIZE 8
#define NORMAL 7 //amount of mines
#define WIN 1
#define LOST -1
#define CONTINUE 0

//Variables Global
int undermatrix[TABLE_SIZE+2][TABLE_SIZE+2];

char initmatrix[TABLE_SIZE+2][TABLE_SIZE+2];
int num_mine,y=0;
int d_count=0;


void create_undertable();
void initialise_table();
void print_undertable();
void place_mines();
int verify_win_match();
void explorer();
int digging(int rows, int columns);




int main(){
    int row,column;
    int ilerleme;
    int yeniden;
    char action;//Which letter?
    printf("\nMAYIN TARLASI OYUNUMUZA HOSGELDINIZ\n");
    printf("\n");
    create_undertable();
    initialise_table();
    
   do
    {
        print_undertable();
        printf("\n");
        printf("Lutfen Su Formatta Giriniz: c,row,column  veya  d,row,column  veya  e,row,column\n");
        scanf("%c,%d,%d",&action,&row,&column);
        printf("\n");

        if (action=='c')
        {
           ilerleme=digging(row,column);
        }
        else if (action == 'd')
        {
            if (num_mine >d_count)
            {
                d_count++;
                initmatrix[row][column]='D';
                ilerleme=verify_win_match();
            }
            
        }
        else if (action=='e')
        {
            if (d_count>0)
            {
                d_count--;
            }
            initmatrix[row][column]='#';
            ilerleme=(row,column);
        }
        if (ilerleme == LOST)
        {
            printf("OYUNU KAYBETTINIZ!\n");
            print_undertable();
            printf("Oyunu Yeniden Oynamak Istiyor Musunuz? [1-Evet][0-Hayir]");
            scanf("%d",&yeniden);
            switch (yeniden)
            {
            case 0:
                printf("Tesekkürler Gorusuruz\n");
                break;

            case 1:
                d_count=0;
                ilerleme=CONTINUE;
                create_undertable();
                initialise_table();
                break;


            
            default:
                printf("Yanlis Bir Deger Girdiniz!");
                break;
            }

        }
        if (ilerleme=WIN)
        {
            printf("BRAVO KAZANDINIZ!!!");
            print_undertable();
            printf("Oyunu Yeniden Oynamak Istiyor Musunuz? [1-Evet][0-Hayir]");
            scanf("%d",&yeniden);
            switch (yeniden)
            {
            case 0:
                printf("Tesekkürler Gorusuruz\n");
                break;

            case 1:
                d_count=0;
                ilerleme=CONTINUE;
                create_undertable();
                initialise_table();
                break;


            
            default:
                printf("Yanlis Bir Deger Girdiniz!");
                break;
            }
        }
        
        
        
        
        



    } while (1);
    


    return 0;
}


void create_undertable(){
    int i,j,num_mine;

    for ( i = 0; i < TABLE_SIZE+1 ; i++)
    {
        for ( j = 0; j <= TABLE_SIZE+1; j++)  
        {
            undermatrix[i][j]=0;
        }

        
    }
    for ( i = 0; i <= TABLE_SIZE+1 ; i++)
    {
        undermatrix[i][0]=1;
        undermatrix[i][TABLE_SIZE+1]=1;

    }
    for ( j = 0; j <= TABLE_SIZE; j++)
    {
        undermatrix[0][j]=1;
        undermatrix[TABLE_SIZE+1][j]=1;
    }
    num_mine=NORMAL;
    place_mines();
    
    


}

void initialise_table(){
    int i,j;

    for ( i = 0; i < TABLE_SIZE+1 ; i++)
    {
        for ( j = 0; j <= TABLE_SIZE+1; j++)  
        {
            initmatrix[i][j]='#';
        }

        
    }
    for ( i = 0; i <= TABLE_SIZE+1 ; i++)
    {
        initmatrix[i][0]='*';
        initmatrix[i][TABLE_SIZE+1]='*';

    }
    for ( j = 0; j <= TABLE_SIZE; j++)
    {
        initmatrix[0][j]='*';
        initmatrix[TABLE_SIZE+1][j]='*';
    }
}

void print_undertable(){

    int i,j;
    for (i = 1; i <= TABLE_SIZE ; i++)
    {
        printf("%3d",i);
    }
    printf("\n");
    for (  i = 1; i <= TABLE_SIZE ; i++)
    {
        for ( j = 1; j <= TABLE_SIZE; j++)
        {
            printf("%3c",initmatrix[i][j]);
        }
        printf("  |%d",i);
        printf("\n");
        
    }
    for ( i = 1; i <= TABLE_SIZE; i++)
    {
        printf("---");
    }
    
    
    
}

void place_mines(){
    srand(time(NULL));
    int i,j,k,p,rows,columns;
    num_mine=NORMAL;

    for ( i = 1; i <= num_mine; i++)
    {
        rows=1+rand()%TABLE_SIZE;
        columns=1+rand()%TABLE_SIZE;
        if (undermatrix[rows][columns] == -1)
        {
            i--;    
        }
        undermatrix[rows][columns]==-1;
        int i,j;
        for ( k = -1; k <= 1; k++)
        {
            for ( p=-1; p <= 1; p++)
            {
                if (undermatrix[rows][columns] == -1)
                {
                    if (undermatrix[rows+k][columns+p] != -1)
                    {
                        undermatrix[rows+k][columns+p]++;
                    }
                    
                }
                
            }
            
        }
        


        
    }
    


}
int digging(int rows,int columns){
    int x=0;
    if (undermatrix[rows][columns] == -1)
    {
        x=LOST;
    }
    else if (undermatrix[rows][columns] >0)
    {
        initmatrix[rows][columns]=('0'+undermatrix[rows][columns]);
        x=verify_win_match();
        x=CONTINUE;
    }
    else
    {
        explorer(rows,columns);
    }
    
    
    return x;
}

void explorer(int rows,int columns){
        int i,j;
        initmatrix[rows+i][columns+j]='0'+undermatrix[rows+i][columns+j];

        for ( i = -1; i <= 1; i++)
        {
            for ( j = -1; j <=1; j++)
            {
                if (undermatrix[rows+i][columns+j]>0 && initmatrix[rows+i][columns+j]== '#')
                {
                    initmatrix[rows+i][columns+j]='0'+undermatrix[rows+i][columns+j];
                }
                else if (undermatrix[rows+i][columns+j]==0 && initmatrix[rows+i][columns+j]=='#')
                
                    explorer(rows+i,columns+j);
                }
                
                
            }
            
        }

int verify_win_match(){
    int i,j;
    int status;
    
    for ( i = 1; i <=TABLE_SIZE; i++)
    {
        for ( j = 1; j <=TABLE_SIZE; j++)
        {
            if (initmatrix[i][j]=='D'){
                if (undermatrix[i][j]==-1)
                {
                    y++;
                }
                
            }
        }
        
    }
    if (y ==NORMAL)
    {
        status=WIN;

    }
    else
    {
        status=CONTINUE;
    }
    return status;
}
        

