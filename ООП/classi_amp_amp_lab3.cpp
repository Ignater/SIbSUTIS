#include <iostream>
#include <graphics.h>
#define COLOR(r,g,b) (r|(g<<8)|(b<<16)|0x0F000000)
using namespace std;
const int N = 100,Wed=800,Hei=800;

class tPoint
{
    private :
        int x,y,color,kol,lim,iX,iY;
    public :
        tPoint()
        {
            x = y = color = kol = lim = iX = iY = 0;
        };
        tPoint(int tx,int ty,int tcolor)
        {
            x = tx;
            y = ty;
            color = tcolor;
            kol = 0;
            lim = 30;
            iX = 3;
            iY = 3;
        };
        void Paint();
        void Move(int pW,int pH);
        void Turn();
        void Clear();
};

void tPoint::Paint()
{
    putpixel(x,y,color);
}

void tPoint::Clear()
{
    putpixel(x,y,0);
}

void tPoint::Move(int pW,int pH)
{
    x+= iX;
    if ((x > pW-1)||(x < 1)) iX = -iX;
    y +=iY;
    if ((y > pH-1)||(y < 1)) iY = -iY;
    kol++;
}
void tPoint::Turn()
{
    int r = 0;
    r = rand()%30;
    if(r == 4)
    {
        iY = iY-1;
        kol = 0;
    }
    if(r == 6)
    {
        iX = iX-1;
        kol = 0;
    }



}

int main()
{
    initwindow(Wed,Hei);
    tPoint pixel_arr[N] ;

    for(int i = 0; i < N; i++)
        pixel_arr[i] = tPoint(rand()%800+1,rand()%800+1,COLOR(rand()%255,rand()%255,rand()%255));


    do
    {
        for(int i=0; i<N; i++)
        {

            pixel_arr[i].Clear();
            pixel_arr[i].Turn();
            pixel_arr[i].Move(Wed,Hei);
            pixel_arr[i].Paint();

        }
        delay(10);
    }
    while(!kbhit());




    getch();

}

