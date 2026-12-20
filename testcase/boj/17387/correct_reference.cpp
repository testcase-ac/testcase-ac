#include<stdio.h>
#include<algorithm>
using namespace std;
struct P{
	long long int x;
	long long int y;
};

int judge(P a, P b, P c){
	if((b.y-a.y)*(c.x-a.x) == (c.y-a.y)*(b.x-a.x)) return 0;
	else if((b.y-a.y)*(c.x-a.x) < (c.y-a.y)*(b.x-a.x)) return 1;
	else return -1;
}

bool include(P a, P b, P c){
	return min(a.x, b.x) <= c.x && c.x <= max(a.x,b.x) && min(a.y, b.y) <= c.y && c.y <= max(a.y,b.y);
}

int main(){
	P p[4],temp;
	for(int i=0;i<4;i++)
		scanf("%lld%lld",&p[i].x,&p[i].y);
	int j1,j2,j3,j4;
	j1 = judge(p[0],p[1],p[2]);
	j2 = judge(p[0],p[1],p[3]);
	j3 = judge(p[2],p[3],p[0]);
	j4 = judge(p[2],p[3],p[1]);
	if(j1*j2 < 0 && j3*j4 < 0)
		printf("1");
	else if(j1*j2 < 0 && j3*j4 == 0)
		printf("1");
	else if(j1*j2 == 0 && j3*j4 < 0)
		printf("1");
	else if(j1*j2 == 0 && j3*j4 == 0){
		if(include(p[0],p[1],p[2]) || include(p[0],p[1],p[3]) || include(p[2],p[3],p[0]) || include(p[2],p[3],p[1]))
			printf("1");
		else
			printf("0");
	}
	else
		printf("0");
}
