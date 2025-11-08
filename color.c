#include <stdio.h>

int main()
{
	printf("---background---\n");
	for(int i=40;i<48;i++)
	{
		printf("\033[%dm    \033[0m - %d\n",i,i);
	}
	printf("---foreground---\n");
	for(int i=1;i<97;i++)
	{
		printf("\033[%dmHELLO \033[0m - %d\n",i,i);
		if(i==8)i=29;
		if(i==36)i=89;
	}
}
