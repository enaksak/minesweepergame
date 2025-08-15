#include <stdio.h>
#include <stdlib.h>
#include <string.h>


#define TABLE_SIZE 8
#define NORMAL 7 //amount of mines
#define WIN 1
#define LOST -1
#define CONTINUE 0

//Variables Global
int matrix[TABLE_SIZE+2][TABLE_SIZE+2];

void create_undertable();
void initialise_table();
void print_undertable();
void print_table();
void place_mines();
void verify_win_match();
void explorer();
int digging(int rows, int columns);




int main(){

    printf("MAYIN TARLASI OYUNUMUZA HOSGELDINIZ\n");
    void create_undertable();














    return 0;
}


void create_undertable(){
    int i,j,num_mine;

    for ( i = 0; i < TABLE_SIZE+1 ; i++)
    {
        for ( j = 0; j <= TABLE_SIZE+1; j++)  
        {
            matrix[i][j]=0;
        }

        
    }
    for ( i = 0; i <= TABLE_SIZE+1 ; i++)
    {
        matrix[i][0]=1;
        matrix[i][TABLE_SIZE+1]=1;

    }
    for ( j = 0; j <= TABLE_SIZE; j++)
    {
        matrix[0][j]=1;
        matrix[TABLE_SIZE+1][j]=1;
    }
    num_mine=NORMAL;
    place_mines();
    
    


}
