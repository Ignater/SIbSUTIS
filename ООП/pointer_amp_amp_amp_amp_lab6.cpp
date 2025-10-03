#include <iostream>
#include <graphics.h>
#include <math.h>
#define COLOR(r,g,b) (r|(g<<8)|(b<<16)|0x0F000000)
using namespace std;
const int N = 2,Wed=800,Hei=800;

class tPoint
{
    protected:
        int x,y,color,kol,lim,iX,iY,R,px,py,i;
    public :
        tPoint()
        {
            x = y = color = kol = lim = iX = iY = R = 0;
        };
        tPoint(int tx,int ty,int tcolor)
        {
            x = tx;
            y = ty;
            color = tcolor;
            kol = 0;
            R = 30;
            iX = 3;
            iY = 3;
            px = tx + R + 10;
            py = ty + R;
        };
        void Move(int pW,int pH);
        void Turn();
        void Move2();

};

void tPoint::Move(int pW,int pH)
{

    x += iX;
    px += iX;
    if ((x > pW-1)||(x < 1)) iX = -iX;
    y += iY;
    py += iY;
    if ((y > pH-1)||(y < 1)) iY = -iY;

}
void tPoint::Turn()
{

    int r = 0;
    r = rand()%60;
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
void tPoint::Move2()
{

    x = 400+round(100*cos(i*M_PI/180));
    y = 400+round(100*sin(i*M_PI/180));
    i++;
}

class Pixel:public tPoint
{
    public:
        Pixel() {}
        Pixel(int tx,int ty,int tcolor):tPoint(tx,ty,tcolor) {}
        virtual void Paint();
        virtual void Clear();
};

void Pixel::Paint()
{
    putpixel(100,y,color);
}

void Pixel::Clear()
{
    putpixel(100,y,0);
}



class Circ:public Pixel
{
    public:
        Circ() {}
        Circ(int tx,int ty,int tcolor):Pixel(tx,ty,tcolor) {}
        void Paint() override;
        void Clear() override;
};

void Circ::Paint()
{
    setcolor(color);
    circle(x,y,R);
}
void Circ::Clear()
{
    setcolor(0);
    circle(x,y,R);
}
class Rect:public Pixel
{
    public :
        Rect() {}
        Rect(int tx,int ty,int tcolor):Pixel(tx,ty,tcolor) {}
        void Paint() override;
        void Clear() override;

};
void Rect::Paint()
{
    setcolor(color);
    rectangle(x,y,px,py);

}
void Rect::Clear()
{
    setcolor(0);
    rectangle(x,y,px,py);
}
class triangle:public Pixel
{
    public:
        triangle() {}
        triangle(int tx,int ty,int tcolor):Pixel(tx,ty,tcolor) {}
        void Paint() override;
        void Clear() override;
};

void triangle::Paint()
{
    setcolor(color);
    line(x,y,x+R,y);
    line(x,y,x+R/2,y-R);
    line(x+R/2,y-R,x+R,y);
}
void triangle::Clear()
{
    setcolor(0);
    line(x,y,x+R,y);
    line(x,y,x+R/2,y-R);
    line(x+R/2,y-R,x+R,y);
}

class Otr:public Pixel
{
    public:
        Otr() {}
        Otr(int tx,int ty,int tcolor):Pixel(tx,ty,tcolor) {}
        void Paint() override;
        void Clear() override;
};
void Otr::Paint()
{
    setcolor(color);
    moveto(x,y);
    lineto(px,py);
}
void Otr::Clear()
{
    setcolor(0);
    moveto(x,y);
    lineto(px,py);
}

class Elipse:public Pixel
{
    public:
        Elipse() {}
        Elipse(int tx,int ty,int tcolor):Pixel(tx,ty,tcolor) {}
        void Paint() override;
        void Clear() override;
};
void Elipse::Paint()
{
    setcolor(color);
    ellipse(x,y,0,0,R,2*R);
}
void Elipse::Clear()
{
    setcolor(0);
    ellipse(x,y,0,0,R,2*R);
}


class romb:public Pixel
{
    public:
        romb() {}
        romb(int tx,int ty,int tcolor):Pixel(tx,ty,tcolor) {}
        void Paint() override;
        void Clear() override;

};

void romb::Paint()
{
    setcolor(color);
    line(x,y,x+R/2,y-R);
    line(x+R/2,y-R,x+R,y);
    line(x,y,x+R/2,y+R);
    line(x+R/2,y+R,x+R,y);
}
void romb::Clear()
{
    setcolor(0);
    line(x,y,x+R/2,y-R);
    line(x+R/2,y-R,x+R,y);
    line(x,y,x+R/2,y+R);
    line(x+R/2,y+R,x+R,y);
}


int main()
{
    initwindow(Wed,Hei);
    Circ circ_arr[N];
    Rect rc_arr[N];
    triangle tr_arr[N];
    Otr ot_arr[N];
    Elipse elips_arr[N];
    Pixel pix_arr[N];
    romb rm_arr[N];
    for(int i = 0; i < N; i++)
    {
        circ_arr[i] = Circ(rand()%800+1,rand()%800+1,COLOR(rand()%255,rand()%255,rand()%255));
        rc_arr[i] = Rect(rand()%800+1,rand()%800+1,COLOR(rand()%255,rand()%255,rand()%255));
        tr_arr[i] = triangle(rand()%800+1,rand()%800+1,COLOR(rand()%255,rand()%255,rand()%255));
        ot_arr[i] = Otr(rand()%800+1,rand()%800+1,COLOR(rand()%255,rand()%255,rand()%255));
        elips_arr[i] = Elipse(rand()%800+1,rand()%800+1,COLOR(rand()%255,rand()%255,rand()%255));
        pix_arr[i] = Pixel(rand()%800+1,rand()%800+1,COLOR(rand()%255,rand()%255,rand()%255));
        rm_arr[i] = romb(rand()%800+1,rand()%800+1,COLOR(rand()%255,rand()%255,rand()%255));
    }

    do
    {
        for(int i = N/2; i < N; i++)
        {
            circ_arr[i].Clear();
            circ_arr[i].Turn();
            circ_arr[i].Move2();
            circ_arr[i].Paint();
        }
        for(int i = 0; i < N/2; i++)
        {
            circ_arr[i].Clear();
            circ_arr[i].Turn();
            circ_arr[i].Move(Wed,Hei);
            circ_arr[i].Paint();
        }
        for(int i=0; i<N; i++)
        {
            rc_arr[i].Clear();
            rc_arr[i].Turn();
            rc_arr[i].Move(Wed,Hei);
            rc_arr[i].Paint();

            ot_arr[i].Clear();
            ot_arr[i].Turn();
            ot_arr[i].Move(Wed,Hei);
            ot_arr[i].Paint();

            rm_arr[i].Clear();
            rm_arr[i].Turn();
            rm_arr[i].Move(Wed,Hei);
            rm_arr[i].Paint();

            elips_arr[i].Clear();
            elips_arr[i].Turn();
            elips_arr[i].Move(Wed,Hei);
            elips_arr[i].Paint();

            tr_arr[i].Clear();
            tr_arr[i].Turn();
            tr_arr[i].Move(Wed,Hei);
            tr_arr[i].Paint();

            pix_arr[i].Clear();
            pix_arr[i].Turn();
            pix_arr[i].Move(Wed,Hei);
            pix_arr[i].Paint();


        }
        delay(10);
    }
    while(!kbhit());




    getch();

}

