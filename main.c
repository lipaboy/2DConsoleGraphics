#include "Frame.h"

#include <wchar.h>
#include <stdio.h>

int sqr(int x)
{
    return x * x;
}

void square(Frame *frame,int x,int y,short Colour,int newline);
void moveXY(int  *const p_x,int  * const p_is_right,int znach);
int absolute(int a);
void collision_squares(int x_red,int size,int x_yellow,int y_red,int y_yellow,int * const  is_right_yellow,int * const is_right_red,int *const is_Up1,int *const is_Up);
int main()

{

    Frame *frame = (Frame *)malloc(sizeof(Frame));
    frameInit(frame);

    make2DConsole(frame, 8, 8, L"Your title");

    int xCenter = S_WIDTH / 2;
    int yCenter = S_HEIGHT / 2;

    drawBackground(frame, blackF);
    display(frame);
    int x_squares[4];
    int y_squares[4];
    
    x_squares[0]=20;
    x_squares[1]=50;
    x_squares[2]=50;
    x_squares[3]=70;
    y_squares[0]=35;
    y_squares[1]=35;
    y_squares[2]=12;
    y_squares[3]=35;
    int arr_right[4];
    int arr_Up[4];
    arr_right[0]=1;
    arr_right[1]=0;
    arr_right[2]=0;
    arr_right[3]=1;
    arr_Up[0]=1;
    arr_Up[1]=0;
    arr_Up[2]=0;
    arr_Up[3]=1;
    int size=17;
    short int colours[4];
    colours[0]=redF;
    colours[1]=yellowF;
    colours[2]=dgreenF;
    colours[3]=magentaF;
    
    
    while (1)
    {
        if (GetAsyncKeyState(VK_ESCAPE))
        {
            break;
        }

        drawBackground(frame, blackF);
        // 0 и 1
      
        int count =0;
        while(count!=1)
        {
            collision_squares(x_squares[count],size, x_squares[count+1],y_squares[count],
                 y_squares[count+1],&arr_right[count+1],&arr_right[count],&arr_Up[count+1],&arr_Up[count]);
            count +=1;
        }
        //2 and 0 
        //2 and 1
        count =0;
        while(count!=2){
            collision_squares(x_squares[count],size, x_squares[2],y_squares[count], y_squares[2],&arr_right[2],&arr_right[count],&arr_Up[2],&arr_Up[count]);
            count +=1;
        }

       
        // 1 and 3
        // 2 and 3
        // 0 and 3
        collision_squares(x_squares[1],size, x_squares[3],y_squares[1], y_squares[3],&arr_right[3],&arr_right[1],&arr_Up[3],&arr_Up[1]);
        collision_squares(x_squares[3],size, x_squares[2],y_squares[3], y_squares[2],&arr_right[2],&arr_right[3],&arr_Up[2],&arr_Up[3]);
        collision_squares(x_squares[0],size, x_squares[3],y_squares[0], y_squares[3],&arr_right[3],&arr_right[0],&arr_Up[3],&arr_Up[0]);
        // 4 0, 4 1, 4 2, 4 3 
        count =0;
        while(count!=4)
        {   
            moveXY(&x_squares[count],&arr_right[count],S_WIDTH -size);
            moveXY(&y_squares[count],&arr_Up[count],S_HEIGHT -size);
            square(frame,x_squares[count],y_squares[count],colours[count],size);
            count+=1;
        }
        
        display(frame);
        Sleep(100);
        
       
    }

    make2DConsole(frame, 10, 16, L"Your title");

    frameDeinit(frame);
    free(frame);
}

 void collision_squares(int x_red,int size,int x_yellow,int y_red,int y_yellow,int * const  is_right_yellow,int * const is_right_red,int *const is_Up1,int *const is_Up)
    {
         if ( (x_red<=x_yellow+size && absolute(x_yellow+size-x_red)<=1)
            && absolute(y_red-y_yellow)>=0 && absolute(y_red-y_yellow)<=size)
        {
            (*is_right_yellow)=0;
            (*is_right_red)=1;// горизонт. отталкиванивние,красный справа
        }
        else if  (((y_red<=y_yellow+size && absolute(y_yellow+size-y_red)<=1)|| (y_red+size>=y_yellow && absolute(y_yellow-(y_red+size))<=1 ))
            && absolute(x_red-x_yellow)>=0 && absolute(x_red-x_yellow)<=size)
        {
            (*is_Up1)=1-(*is_Up1);// верт. отталкивание 
            (*is_Up)=1-(*is_Up);
        }
        if ((x_red+size>=x_yellow && absolute(x_red+size-x_yellow)<=1) && absolute(y_red-y_yellow)>=0 && absolute(y_red-y_yellow)<=size)
        {
            (*is_right_red)=0;
            (*is_right_yellow)=1;// горизонт. отталкиванивние,желтый справа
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

void square(Frame *frame,int x,int y,short int Colour,int size)
{
    
    frame->penColor =Colour;
    frame->penWchar = 0x2588;
   // wchar_t debugStr[256];
    //swprintf_s(debugStr, 256, L" %d %d", x, y);
    //drawText(frame, 0, 0, debugStr, wcslen(debugStr), whiteF);
    line(frame, x,y,x+size,y);//X
    line(frame, x,y,x,y+size);//Y
    line(frame, x,y+size,x+size,y+size);//X
    line(frame, x+size,y,x+size,y+size+1);
}


