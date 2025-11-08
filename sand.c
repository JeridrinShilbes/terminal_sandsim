#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <stdbool.h>
#include <time.h>

#define SIZE 100
char* CLR_SCRN_ANSI="\e[1;1H\e[2J";

void printFrame(bool **state);
bool** initGrid();
void clearScreen();
void addSand(bool **log);
void delay(int frameRate);
void update(bool** log);
bool peek(int y,int x,bool** log);
int checkFall(int y,int x,bool** log);
void gridCpy(bool** source,bool** target);



int main()
{
	srand(time(NULL));
	int frameRate=24;
	bool** log=initGrid();
	while(1)
	{
		addSand(log);
		printFrame(log);
		delay(frameRate);
		clearScreen();
		update(log);

	}
}


//frame printer function
void printFrame(bool **state)
{
	for(int i=0;i<SIZE;i++)
	{
		for(int j=0;j<SIZE;j++)
		{
			if(peek(i,j,state))printf("\033[43m");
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
void addSand(bool **log)
{
	int sandPos=rand()%SIZE;
	while(*((*log)+sandPos))sandPos=rand()%SIZE;
	*((*log)+sandPos)=true;

}

//adds delay based on framerate
void delay(int frameRate)
{
	usleep(1000000/frameRate);
}


//function to update 
void update(bool** log)
{
	bool **temp=initGrid();
	for(int i=0;i<SIZE;i++)
	{
		for(int j=0;j<SIZE;j++)
		{
			if(peek(i,j,log))
			{


				int fall=checkFall(i,j,log);
				if(!fall)
				{
					*((*(temp+i))+j)=true;
				}
				else if(fall==2)
				{
					*((*(temp+i+1))+j)=true;	

				}
				else if(fall==3)
				{
					*((*(temp+i+1))+j+1)=true;	

				}
				else if(fall==1)
				{
					*((*(temp+i+1))+j-1)=true;	
				}
			}


		}
	}
	gridCpy(temp,log);
	free(temp);
}


//function to make peeking into the array easier without writing pointer arithematic
bool peek(int y,int x,bool** log)
{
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


