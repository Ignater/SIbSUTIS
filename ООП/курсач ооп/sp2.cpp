#include <stdio.h>
#include <math.h>
#include <time.h>
#include <locale.h>
#include <stdlib.h>
#include <iostream>
#include "graphics.h"
//int x, y;
int m[3606];
const int width = 800, height = 800;
char ch;
using namespace std;

class tFigure
{
    protected :
        //int dX, dY;
        //int time;
        //int color;
    public:
        tFigure();
        void GraphicsWindow();
        void DrawFigure();
        void MoveFigure() {};
};


class tSquare : public tFigure
{
    protected :
        int xSq, ySq, xSq2, ySq2;
    public :
        tSquare()
        {
            xSq = 35;
            ySq = 20;
            xSq2 = 40;
            ySq2 = 30;
        }
        void DrawFigure();
        void MoveFigure();

};

class tRectangle : public tFigure
{
    protected :
        int xRect, yRect, xRect2, yRect2;
    public :
        tRectangle()
        {
            xRect = 15;
            yRect = 43;
            xRect2 = 45;
            yRect2 = 40;
        }
        tRectangle(int a, int b) :xRect(a), yRect(b)
        {}
        void DrawFigure();
        void MoveFigure();
};

class tCircle : public tFigure
{
    protected :
        int xCir, yCir, Rad;
    public :
        tCircle() : xCir{30}, yCir{30}, Rad{25}
        {
        }
        void DrawFigure();
        void MoveFigure();
};

tFigure :: tFigure()
{
//    dX = 4;
//    dY = 5;
}


void tSquare :: DrawFigure()
{
    setcolor(14);
    rectangle(xSq, ySq, xSq2, ySq2);
}

void tRectangle :: DrawFigure()
{
    setcolor(14);
    rectangle(xRect, yRect, xRect2, yRect2);
}

void tCircle :: DrawFigure()
{
    setcolor(14);
    circle(xCir, yCir, Rad);

}

void tCircle::MoveFigure()
{
	getimage(0, 0, 59, 59, m);putimage(0, 0, m, 1);
	xCir = yCir = 400;
	do{
		putimage(xCir,yCir,m,1);
		ch=getch();
		putimage(xCir,yCir,m,1);
			if(ch==72) yCir-=10;
			if(ch==80) yCir+=10;
			if(ch==75) xCir-=10;
			if(ch==77) xCir+=10;
	}while(ch!=13);
}

void tSquare::MoveFigure()
{
	getimage(0, 0, 59, 59, m);putimage(0, 0, m, 1);
	xSq = ySq = 400;
	do{
		putimage(xSq,ySq,m,1);
		ch=getch();
		putimage(xSq,ySq,m,1);
			if(ch==72) ySq-=10;
			if(ch==80) ySq+=10;
			if(ch==75) xSq-=10;
			if(ch==77) xSq+=10;
	}while(ch!=13);
}

void tRectangle::MoveFigure()
{
	getimage(0, 0, 59, 59, m);putimage(0, 0, m, 1);
	xRect = yRect = 400;
	do{
		putimage(xRect,yRect,m,1);
		ch=getch();
		putimage(xRect,yRect,m,1);
			if(ch==72) yRect-=10;
			if(ch==80) yRect+=10;
			if(ch==75) xRect-=10;
			if(ch==77) xRect+=10;
	}while(ch!=13);
}

void tFigure::GraphicsWindow()
{
    initwindow(width, height);

}

int main()
{
    setlocale(LC_ALL, "RUS");
    tFigure obj;
    tSquare objSq;
    tRectangle objRect;
    tCircle objCir;
    obj.GraphicsWindow();
	try{
		int fl = 1;
		if(fl){
		    while (1)
		    {
		        objRect.DrawFigure();
		        objSq.DrawFigure();
		        objCir.DrawFigure();
		        objCir.MoveFigure();
		        objRect.MoveFigure();
		        objSq.MoveFigure();   
		    }
		}else{
			throw (505);
		}

	}
	catch(int err){
		cout << "Error" << endl;	
		cout << "N - " << err << endl;	
	}

    system("pause");
}