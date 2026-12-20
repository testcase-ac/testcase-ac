#include<iostream>
#include<cmath>
using namespace std;

class circle
{
	public :
		circle();
		circle(int setX, int setY, int setR);
		bool inside(int coX, int coY);
	
	private :
		int r;
		int x;
		int y;
};
 
int main()
{
	int testCase;
	int *count;
	//cout << "test 개수는 몇개지요??? : ";
	cin >> testCase;
	
	count=new int[testCase];
	for(int i=0; i<testCase; i++)
	{
		circle *a;
		int num, sx, sy, lx, ly, x, y, r; // sx, sy 출발좌표 lx, ly 도착좌표 x, y, r 원의 좌표와 반지름
		count[i]=0;
		
		cin >> sx >> sy >> lx >> ly;
		cin >> num;
		a=new circle[num];
		
		for(int j=0; j<num; j++)
		{
			cin >> x >> y >> r;
			circle b(x, y, r);
			a[j]=b; 
			if(a[j].inside(sx, sy) ^ a[j].inside(lx, ly))
				count[i]++;
		}
		
		delete [] a;
	}
	
	for(int i=0; i<testCase; i++)
		cout << count[i] << endl;
		
	delete [] count;
}

circle::circle()
{
	r=0;
	x=0;
	y=0;
}

circle::circle(int setX, int setY, int setR)
{
	r=setR;
	x=setX;
	y=setY;
}

bool circle::inside(int coX, int coY) // 원 내부에 좌표가 있는지 확인
{
	int area;
	double distance;
	
	area=pow(r,2);
	
	distance=pow(x-coX,2)+pow(y-coY,2);
	
	if(distance<area)
		return true;
	
	else
		return false;
}
