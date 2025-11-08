#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <stdbool.h>
#include <time.h>

#define SIZE 100
char* CLR_SCRN_ANSI="\e[1;1H\e[2J";

void printFrame(bool **state,int** color);
bool** initGrid();
void clearScreen();
void addSand(bool **log,int** color);
void delay(int frameRate);
void update(bool** log,int** colorGrid);
bool peek(int y,int x,bool** log);
int checkFall(int y,int x,bool** log);
void gridCpy(bool** source,bool** target);
int** initColor();


int main()
{
	srand(time(NULL));
	int frameRate=24;
	bool** log=initGrid();
	int** colorGrid=initColor();
	while(1)
	{
		addSand(log,colorGrid);
		printFrame(log,colorGrid);
		delay(frameRate);
		clearScreen();
		update(log,colorGrid);

	}
}


//frame printer function
void printFrame(bool **state,int** color)
{
	for(int i=0;i<SIZE;i++)
	{
		for(int j=0;j<SIZE;j++)
		{
			int c=*((*(color+i)+j));
			if(peek(i,j,state))printf("\033[%dm",c);
			printf("   \033[0m");
		}
		printf("\n");
	}
}


//function to create the array
bool** initGrid()
{
	bool** log=(bool **) malloc(SIZE*sizeof(bool*));
	for(int i=0;i<SIZE;i++)
	{
		log[i]=(bool*) malloc(SIZE*sizeof(bool));
		for(int j=0;j<SIZE;j++) *((*(log+i))+j)=false;
	}
	return log;
}

//funciton to clear screen
void clearScreen()
{
	write(STDOUT_FILENO,CLR_SCRN_ANSI,12);
}

//add sand to it in random
void addSand(bool **log,int** color)
{
	int sandPos=rand()%SIZE;
	while(*((*log)+sandPos))sandPos=rand()%SIZE;
	*((*log)+sandPos)=true;
	*((*color)+sandPos)=(rand()%7)+41;
}

//adds delay based on framerate
void delay(int frameRate)
{
	usleep(1000000/frameRate);
}


//function to update 
void update(bool** log,int** colorGrid)
{
	bool **temp=initGrid();
	for(int i=0;i<SIZE;i++)
	{
		for(int j=0;j<SIZE;j++)
		{
			if(peek(i,j,log))
			{
				int* color=((*(colorGrid+i))+j);

				int fall=checkFall(i,j,log);
				if(!fall)
				{
					*((*(temp+i))+j)=true;
				}
				else if(fall==2)
				{
					*((*(temp+i+1))+j)=true;
					int c= *color;
					*color=0;
					*((*(colorGrid+i+1))+j)=c;		

				}
				else if(fall==3)
				{
					*((*(temp+i+1))+j+1)=true;
					int c= *color;
					*color=0;
					*((*(colorGrid+i+1))+j+1)=c;		

				}
				else if(fall==1)
				{
					*((*(temp+i+1))+j-1)=true;
					int c= *color;
					*color=0;
					*((*(colorGrid+i+1))+j-1)=c;		

				}
			}


		}
	}
	gridCpy(temp,log);
	free(temp);
}


//function to make peeking into the array easier without writing pointer arithematic
bool peek(int y,int x,bool** log)
{https://play.ertdfgcvb.xyz/#/src/basics/performance_test
	return *((*(log+y))+x);
}

//function to see if sand could fall
	//0- cant fall at all
	//1- falls to the left
	//2- falls directly down
	//3- falls to the right
int checkFall(int y,int x,bool **log)
{
	if(y==SIZE-1)return 0;
	if(!peek(y+1,x,log))return 2;
	if(x!=0 && !peek(y+1,x-1,log))return 1;
	if(x!=SIZE-1 && !peek(y+1,x+1,log))return 3;
	return 0;
}
	
//copy data from source grid to target grid
void gridCpy(bool** source,bool** target)
{
	for(int i=0;i<SIZE;i++)
	{
		for(int j=0;j<SIZE;j++)
		{
			*((*(target+i))+j)=peek(i,j,source);
		}
	}
}
//funcrtion to init color grid
int** initColor()
{
	int** log=(int  **) malloc(SIZE*sizeof(int*));
	for(int i=0;i<SIZE;i++)
	{
		log[i]=(int*) malloc(SIZE*sizeof(int));
		for(int j=0;j<SIZE;j++) *((*(log+i))+j)=0;
	}
	return log;
}

