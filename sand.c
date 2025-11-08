#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <stdbool.h>
#include <time.h>

#define SIZE 100
char* CLR_SCRN_ANSI="\e[1;1H\e[2J";
int sandSource=SIZE/2;
int sourceDir=1;
int borderColor=47;
int sandColor=43;
int solidColor=41;

void printFrame(bool **state,bool** solid);
bool** initGrid();
void clearScreen();
void addSand(bool **log);
void delay(int frameRate);
void update(bool** log,bool** solid);
bool peek(int y,int x,bool** log);
int checkFall(int y,int x,bool** log);
void gridCpy(bool** source,bool** target);
void setSolid(bool** solid,int s);



int main()
{
	srand(time(NULL));
	int frameRate=24;
	bool** log=initGrid();
	bool** solid=initGrid();
	setSolid(solid,20);
	while(1)
	{
		addSand(log);
		printFrame(log,solid);
		delay(frameRate);
		clearScreen();
		update(log,solid);

	}
}


//frame printer function
void printFrame(bool **state,bool** solid)
{
	printf("\033[%dm",borderColor);
	for(int i=0;i<3*SIZE +2;i++)printf(" ");
	printf("\033[0m\n");
	for(int i=0;i<SIZE;i++)
	{
		printf("\033[%dm \033[0m",borderColor);
		for(int j=0;j<SIZE;j++)
		{
			if(peek(i,j,solid)){printf("\033[%dm",solidColor);}
			else if(peek(i,j,state))printf("\033[%dm",sandColor);
			printf("   \033[0m");
		}
		printf("\033[%dm \033[0m\n",borderColor);
	}
	printf("\033[%dm",borderColor);
	for(int i=0;i<3*SIZE +2;i++)printf(" ");
	printf("\033[0m\n");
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
	// int sandPos=rand()%SIZE;
	// while(*((*log)+sandPos))sandPos=rand()%SIZE;
	// *((*log)+sandPos)=true;
	*((*log)+ (sandSource))=true;
	//to make the sand source move
	// sandSource+=sourceDir;
	// if(sandSource==0 || sandSource==SIZE-1)sourceDir*=-1;

}

//adds delay based on framerate
void delay(int frameRate)
{
	usleep(1000000/frameRate);
}


//function to update 
void update(bool** log,bool** solid)
{
	bool **temp=initGrid();
	for(int i=0;i<SIZE;i++)
	{
		for(int j=0;j<SIZE;j++)
		{
			if(peek(i,j,solid))
			{
				*((*(temp+i))+j)=true;
			}
			else if(peek(i,j,log))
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
	//no drop
	if(y==SIZE-1)return 0;
	//drop straight
	if(!peek(y+1,x,log))return 2;
	//drop either side
	if((x!=0 && !peek(y+1,x-1,log))
	&& 
	(x!=SIZE-1 && !peek(y+1,x+1,log)))return (rand()%2)?1:2;
	//drop left
	if(x!=0 && !peek(y+1,x-1,log))return 1;
	//drop right
	if(x!=SIZE-1 && !peek(y+1,x+1,log))return 3;
	//no drop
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
//function to make a solid container inside the frame
void setSolid(bool** solid,int s)
{
	int n=(SIZE-s)/2;
	for(int i=n;i<n+s;i++)
	{
		*((*(solid+SIZE-1))+i)=true;
		*((*(solid+SIZE-s+(i-n)))+n)=true;
		*((*(solid+SIZE-s+(i-n)))+n+s)=true;
	}
}
