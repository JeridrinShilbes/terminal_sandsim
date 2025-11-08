#include <stdio.h>
#include <unistd.h>

int n=50;
const char *CLR_SCREEN_ANSI = "\e[1:1H\e[2J";

void move(int* pos,int* speed);
void printBoard(int x,int y);

int main()
{
	int frameRate=24;
	int Frames=0;
	int x=0,y=0;
	int speedx=2,speedy=3;
	while(++Frames)
	{
		write(STDOUT_FILENO,CLR_SCREEN_ANSI,12);
		printf(" \nframe no:%d || Posx:%d || Posy:%d\n",Frames,x,y);
		printBoard(x,y);
		Frames++;
		move(&x,&speedx);
		move(&y,&speedy);
		usleep(1000000/frameRate);
	}
}

//function to move pos

void move(int* position,int* speed)
{
	*position+=*speed;
	if(*position>=n-1)*position=n-1;
	if(*position<=0)*position=0;
	if(*position==n-1 || *position==0) *speed*=-1;
	printf("New pos:%d\n",*position);
}

//printer function
void printBoard(int x,int y)
{
	printf("\033[41m");
	for(int i=0;i<3*n +2;i++)printf(" ");
	printf("\033[0m\n");
	for(int i=0;i<n;i++)
	{	
		printf("\033[41m \033[0m");
		for(int j=0;j<n;j++)
		{
			if(i==y && j==x)
			{
				printf("\033[42m   \033[0m");
				continue;
			}
				printf("\033[0m   \033[0m");
			}
		printf("\033[41m \033[0m\n");
	}

	printf("\033[41m");
	for(int i=0;i<3*n +2;i++)printf(" ");
	printf("\033[0m\n");
}
