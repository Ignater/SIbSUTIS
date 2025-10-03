#include <SFML/Graphics.hpp>
#include <conio.h>
#include <iostream>
#include <cstdlib>
#include <clocale>

using namespace std;
using namespace sf;

struct st { int x; int y; int val; };

class Line {
public:
    virtual void SetPos(int X, int Y) = 0;
    virtual void SetCol(int col = 255) = 0;
    virtual void Rot(int A = 0) = 0;
    virtual void draw(RenderWindow& window) = 0;
};

class Vert : public Line {
protected:
    int Height, Weight, Thick, Xm, Ym, color, Angle;
    RectangleShape line;
public:
    Vert() {
        line.setSize(Vector2f(hypot(0, 450), 2));
    }
    Vert(int H, int W, int T) {
        line.setSize(Vector2f(hypot(H, W), T));
        this->Height = H;
        this->Weight = W;
        this->Thick = T;
    }
    void SetPos(int X, int Y) {
        line.setPosition(X, Y);
        this->Xm = X;
        this->Ym = Y;
    }
    void SetCol(int col = 225) {
        line.setFillColor(Color(col, col, col));
        this->color = col;
    }
    void Rot(int A = 90) {
        line.rotate(A);
        this->Angle = A;
    }
    void draw(RenderWindow& window) {
        window.draw(line);
    }
};

class Hor : public Line {
protected:
    int Height, Weight, Thick, Xm, Ym, color, Angle;
    RectangleShape line;
public:
    Hor() {
        line.setSize(Vector2f(hypot(450, 0), 2));
    }
    Hor(int H, int W, int T) {
        line.setSize(Vector2f(hypot(H, W), T));
        this->Height = H;
        this->Weight = W;
        this->Thick = T;
    }
    void SetPos(int X, int Y) {
        line.setPosition(X, Y);
        this->Xm = X;
        this->Ym = Y;
    }
    void SetCol(int col = 225) {
        line.setFillColor(Color(col, col, col));
        this->color = col;
    }
    void Rot(int A = 0) {
        line.rotate(A);
        this->Angle = A;
    }
    void draw(RenderWindow& window) {
        window.draw(line);
    }
};

class Cross {
protected:
    int X1, X2, Y, size, thick;
    RectangleShape cross1;
    RectangleShape cross2;
public:
    Cross() : size(90), thick(4) {
        cross1.setSize(Vector2f(hypot(size, size), thick));
        cross2.setSize(Vector2f(hypot(size, size), thick));
    }
    void setPos(int x, int y) {
        this->Y = y + (size/2);
        this->X1 = x - (size / 2);
        this->X2 = x + (size / 2);
        cross1.setPosition(X1, Y);
        cross2.setPosition(X2, Y);
    }
    void SetCol() {
        cross1.setFillColor(Color(255, 0, 0));
        cross2.setFillColor(Color(255, 0, 0));
    }
    void Rot() {
        cross1.rotate(-45);
        cross2.rotate(225);
    }
    void draw(RenderWindow& window) {
        window.draw(cross1);
        window.draw(cross2);
    }
};

class Zero {
protected:
    int X, Y, size, thick;
    CircleShape zero;
public:
    Zero() : size(60) {
        zero.setRadius(size);
        zero.setOutlineThickness(6.f);
    }
    void SetPos(int x, int y) {
        this->X = x - size;
        this->Y = y - size;
        zero.setPosition(X, Y);
    }
    void SetCol() {
        zero.setFillColor(Color::Transparent);
        zero.setOutlineColor(Color(0, 0, 255));
    }
    void draw(RenderWindow& window) {
        window.draw(zero);
    }
};

class Tekst {
protected:
    Font font;
public:
    Tekst(RenderWindow& window) {
        font.loadFromFile("arial.ttf");
        Text text(L"Вы проиграли!", font, 24);
        text.setStyle(sf::Text::Bold | sf::Text::Underlined);
        text.setPosition(185,0);
        text.setFillColor(Color::Red);
        window.draw(text);
    }
    Tekst(RenderWindow& window, int i) {
        font.loadFromFile("arial.ttf");
        Text text(L"Ничья!", font, 24);
        text.setStyle(sf::Text::Bold | sf::Text::Underlined);
        text.setPosition(223, 0);
        text.setFillColor(Color::Cyan);
        window.draw(text);
    }

};

void square(RenderWindow& window)
{
    Vert* vert = new Vert[4];
    int X1 = -100, Y1 = 50;
    for (int i = 0; i < 4; i++) {
        X1 += 150;
        vert[i].SetPos(X1, Y1);
        vert[i].SetCol();
        vert[i].Rot();
        vert[i].draw(window);
    }

    Hor* hor = new Hor[4];
    int X2 = 50, Y2 = -100;
    for (int i = 0; i < 4; i++) {
        Y2 += 150;
        hor[i].SetPos(X2, Y2);
        hor[i].SetCol();
        hor[i].draw(window);
    }
}

void krest(int x, int y, RenderWindow& window)
{
    Cross cross;
    cross.setPos(x, y);
    cross.SetCol();
    cross.Rot();
    cross.draw(window);
}

void krug(int x, int y, RenderWindow& window)
{
    Zero zero;
    zero.SetPos(x, y);
    zero.SetCol();
    zero.draw(window);
}

void act(int x, int y, int c, RenderWindow& window)
{
    Vert vert1(0, 142, 3), vert2(0, 143, 3);
    vert1.SetPos(x + 70, y - 70);
    vert2.SetPos(x - 70, y - 70);
    vert1.SetCol(c);
    vert2.SetCol(c);
    vert1.Rot();
    vert2.Rot();
    vert1.draw(window);
    vert2.draw(window);

    Hor hor1(140, 0, 3), hor2(140, 0, 3);
    hor1.SetPos(x - 70, y - 70);
    hor2.SetPos(x - 70, y + 70);
    hor1.SetCol(c);
    hor2.SetCol(c);
    hor1.draw(window);
    hor2.draw(window);
}

int win(st** cell)
{
    int x, y, z = 0;
    for (x = 0; x < 3; x++)
        if ((cell[x][0].val == 1) && (cell[x][1].val == 1) && (cell[x][2].val == 1))
            z++;
    for (y = 0; y < 3; y++)
        if ((cell[0][y].val == 1) && (cell[1][y].val == 1) && (cell[2][y].val == 1))
            z++;
    if ((cell[0][0].val == 1) && (cell[1][1].val == 1) && (cell[2][2].val == 1))
        z++;;
    if ((cell[0][2].val == 1) && (cell[1][1].val == 1) && (cell[2][0].val == 1))
        z++;
    if (z != 0)
        return 1;
    else
        return 0;
}

int standoff(st** cell)
{
    int x, y, count = 0;
    for (x = 0; x < 3; x++)
        for (y = 0; y < 3; y++)
        {
            if (cell[x][y].val != 0)
                count++;
        }
    if (count == 9)
        return 1;
    else
        return 0;
}

void aikr(st** cell, int x, int y, int& x1, int& y1)
{
    if (y1 > 4)
    {
        if (y1 > 10)
        {
            y1 = y1 - 20;
            y1 = 2 - y1;
            x1 = x1 - 1;
            if (cell[y1][x1 - 1].val == 0)
                cell[y1][x1 - 1].val = 1;
            else
                cell[x1][2].val = 1;
        }
        else
        {
            y1 = y1 - 5;
            x1--;
            if (cell[x1 - 1][2 - y1].val == 0)
                cell[x1 - 1][2 - y1].val = 1;
            else
                cell[x1 + 1][1].val = 1;
        }
    }
    else if (x1 != -1)
    {
        if (y1 < 0)
        {
            y1 = y1 + 10;
            if (cell[2 - y1][x1 - 1].val == 2)
            {
                y1 = 2 - y1;
                x1 = x1 + 1;
                cell[y1][x1].val = 1;
                y1 = y1 + 20;
            }
            else if (cell[2 - y1][x1 - 1].val == 0)
                cell[2 - y1][x1 - 1].val = 1;
        }
        else
        {
            if (cell[x1 - 1][2 - y1].val == 2)
            {
                y1 = 2 - y1;
                x1 = x1 + 1;
                cell[x1][y1].val = 1;
                y1 = y1 + 5;
            }
            else if (cell[x1 - 1][2 - y1].val == 0)
                cell[x1 - 1][2 - y1].val = 1;
        }
    }
    else
    {
        if (x == 1)
        {
            cell[x + 1][y].val = 1;
            x1 = x;
            y1 = y;
        }
        if (y == 1)
        {
            cell[x][y + 1].val = 1;
            y1 = x - 10;
            x1 = y;
        }
    }
}

void aidi(st** cell, int x, int y, int& x1, int& y1)
{
    if ((x1 != -1) && (cell[x1][1].val == 1))
    {
        if (cell[2 - x1][1].val == 0)
            cell[2 - x1][1].val = 1;
        else
            cell[2 - x1][2 - y1].val = 1;
    }
    else
    {
        if (cell[1][y1].val == 1)
        {
            if (cell[1][2 - y1].val == 0)
                cell[1][2 - y1].val = 1;
            else
                cell[x1][1].val = 1;
        }
        else if (x1 != -1)
        {
            if (cell[2 - x1][y1].val == 0)
                cell[2 - x1][y1].val = 1;
            else
                cell[1][y1].val = 1;
        }
        else
        {
            if (y == 0)
            {
                cell[x][y + 2].val = 1;
                x1 = x;
                y1 = y;
            }
            if (y == 2)
            {
                cell[x][y - 2].val = 1;
                x1 = x;
                y1 = y;
            }
        }
    }

}

int main()
{
    setlocale(LC_ALL, "RUS");
    st** cell;
    int x, y, yg = 125, c = 169, key, x1 = -1, y1 = -1;
    char p = 'n';
    cell = new st * [3];
    for (x = 0; x < 3; x++)
    {
        int ix = 125;
        cell[x] = new st[3];
        for (y = 0; y < 3; y++)
        {
            cell[x][y].x = ix;
            cell[x][y].y = yg;
            cell[x][y].val = 0;
            if ((x == 1) && (y == 1))
                cell[x][y].val = 1;
            ix += 150;
        }
        yg += 150;
    }
    RenderWindow window(VideoMode(550, 550), "Tic Tac Toe");
    while (window.isOpen())
    {
        x = y = 0;
        Event event;
        while (window.pollEvent(event))
        {
            if (event.type == Event::Closed)
                window.close();
        }
        act(cell[x][y].x, cell[x][y].y, c, window);
        square(window);
        window.display();
        while (1)
        {
            window.clear();
            key = _getch();
            act(cell[x][y].x, cell[x][y].y, 0, window);
            switch (key)
            {
            case 27: window.close(); return 0;
            case 75: if (y != 0) y--; break;
            case 77: if (y != 2) y++; break;
            case 72: if (x != 0) x--; break;
            case 80: if (x != 2) x++; break;
            case 13: if (cell[x][y].val == 0)
            {
                cell[x][y].val = 2;
                if ((((x + y) % 2 == 0) && (p == 'n')) || (p == 'd'))
                {
                    aidi(cell, x, y, x1, y1);
                    p = 'd';
                }
                else if ((((x + y) % 2 != 0) && (p == 'n')) || (p == 'k'))
                {
                    aikr(cell, x, y, x1, y1);
                    p = 'k';
                }
            }
                   break;
            }
            for (int a = 0; a < 3; a++)
                for (int b = 0; b < 3; b++)
                {
                    if (cell[a][b].val == 1)
                        krest(cell[a][b].x, cell[a][b].y, window);
                    if (cell[a][b].val == 2)
                        krug(cell[a][b].x, cell[a][b].y, window);
                }
            act(cell[x][y].x, cell[x][y].y, c, window);
            square(window);
            if (win(cell))
            {
                Tekst text(window);
                window.display();
                system("PAUSE");
                window.close();
                return 0;
            }
            else if (standoff(cell))
            {
                Tekst text(window,1);
                window.display();
                system("PAUSE");
                window.close();
                return 0;
            }
            window.display();
        }
    }
}
