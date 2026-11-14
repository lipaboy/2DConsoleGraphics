#include "Frame.h"

#include <wchar.h>
#include <stdio.h>

int sqr(int x)
{
    return x * x;
}

void square(Frame *frame, int *per,int x,int y,short Colour,int newline);
void moveXY(int  *const p_x,int  * const p_is_right,int znach);
int absolute(int a);
void red_left_yellow_right(int x_red,int size,int x_yellow,int y_red,int y_yellow,int * const  is_right_yellow,int * const is_right_red,int *const is_Up1,int *const is_Up);
int main()

{

    Frame *frame = (Frame *)malloc(sizeof(Frame));
    frameInit(frame);

    make2DConsole(frame, 8, 8, L"Your title");

    int xCenter = S_WIDTH / 2;
    int yCenter = S_HEIGHT / 2;

    drawBackground(frame, blackF);
    display(frame);
    int x_red=20;
    int y_red=35;
    int x_yellow=20;
    int y_yellow=2;
    int per = 0;
    int is_right_red=1;
    int is_Up=1;
    int is_right_yellow=0;
    int is_Up1=1;
    int size=17;
    
    while (1)
    {
        if (GetAsyncKeyState(VK_ESCAPE))
        {
            break;
        }

        drawBackground(frame, blackF);

        square(frame,&per,x_red,y_red,redF,size);
        square(frame, &per,x_yellow,y_yellow,yellowF,size);
        display(frame);
        red_left_yellow_right(x_red,size, x_yellow,y_red, y_yellow,&is_right_yellow,&is_right_red,&is_Up1,&is_Up);

        
       // moveXY(&x_red,&is_right_red,S_WIDTH -size);
        Sleep(100);
        moveXY(&y_red,&is_Up,S_HEIGHT -size);
       // moveXY(&x_yellow,&is_right_yellow,S_WIDTH -size);
        moveXY(&y_yellow,&is_Up1,S_HEIGHT -size);


        

    // if (GetAsyncKeyState(VK_LEFT))
    // {
    //     *per -= 1;
    //     Sleep(100);
    // }
    }

    make2DConsole(frame, 10, 16, L"Your title");

    frameDeinit(frame);
    free(frame);
}

 void red_left_yellow_right(int x_red,int size,int x_yellow,int y_red,int y_yellow,int * const  is_right_yellow,int * const is_right_red,int *const is_Up1,int *const is_Up)
    {
         if ((x_red+size>=x_yellow && absolute(x_red+size-x_yellow)<=1) || (x_red<=x_yellow+size && absolute(x_yellow+size-x_red)<=1)
            && absolute(y_red-y_yellow)>=0 && absolute(y_red-y_yellow)<=size)
        {
            (*is_right_yellow)=1-(*is_right_yellow);
            (*is_right_red)=1-(*is_right_red);
        }
        if ((y_red<=y_yellow+size && absolute(y_yellow+size-y_red)<=1)|| (y_red+size>=y_yellow && absolute(y_yellow-(y_red+size))<=1 )
            && absolute(x_red-x_yellow)>=0 && absolute(x_red-x_yellow)<=size)
        {
            (*is_Up1)=1-(*is_Up1);
            (*is_Up)=1-(*is_Up);
        }
        
    }
    
        
int absolute(int a)
{
    if(a<0)
    {
        a=(a*(-1));
    }
    return a;
}

void moveXY(int  *const p_coordinate,int  * const p_is_forward,int border)
{
    if ((*p_coordinate)!=border && (*p_is_forward)==1)
    {   
        (*p_coordinate)+=1;
        
    }
    if (*p_coordinate==border)
    {
        (*p_is_forward)=0;
    }
    if ((*p_coordinate)!=1 && (*p_is_forward)==0)
    {   
        (*p_coordinate)-=1;
        
    }
    if (*p_coordinate==1)
    {
        (*p_is_forward)=1;
    }
}




void line(Frame *frame,int x,int y,int x1,int y1)
{
    if (y==y1)// горизонтальная линия
    {
        while (x != x1)
        {
            paint_pixel(frame, x, y);
            x += 1;
        }
    }
    if (x==x1)// вертикальная линия
    {
        while (y != y1)
        {
            paint_pixel(frame, x, y);
            y += 1;
        }
    }
}

void square(Frame *frame, int *per,int x,int y,short Colour,int size)
{
    
    frame->penColor =Colour;
    frame->penWchar = 0x2588;
    wchar_t debugStr[256];
    swprintf_s(debugStr, 256, L" %d %d %d", x, y, *per);
    drawText(frame, 0, 0, debugStr, wcslen(debugStr), whiteF);
    line(frame, x+ *per,y,x+size+ *per,y);//X
    line(frame, x+ *per,y,x+ *per,y+size);//Y
    line(frame, x+ *per,y+size,x+size+ *per,y+size);//X
    line(frame, x+size+ *per,y,x+size+ *per,y+size+1);
}


