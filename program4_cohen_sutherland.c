// Program 4: Develop a program to clip lines using Cohen-Sutherland algorithm

#include <windows.h>
#include <GL/glut.h>
#include <stdio.h>

float xmin = 50, ymin = 50, xmax = 100, ymax = 100;
float xvmin = 200, yvmin = 200, xvmax = 300, yvmax = 300;
float m;
int LEFT = 1, RIGHT = 2, BOTTOM = 4, TOP = 8;
float x1, y1, x2, y2;
float sx, sy, vx1, vy1, vx2, vy2;

int outcode(float x, float y)
{
    int code = 0;
    if (y > ymax) // above the clip window
        code = TOP;
    else if (y < ymin) // below the clip window
        code = BOTTOM;
    if (x > xmax) // to the right of clip window
        code = RIGHT;
    else if (x < xmin) // to the left of clip window
        code = LEFT;
    return code;
}

void cohen(float x1, float y1, float x2, float y2)
{
    float x, y;
    int accept = 0, done = 0, code, OC1, OC2;
    OC1 = outcode(x1, y1);
    OC2 = outcode(x2, y2);
    m = (y2 - y1) / (x2 - x1);

    do
    {
        if ((OC1 | OC2) == 0)
        {
            accept = 1;
            done = 1;
        }
        else if ((OC1 & OC2) != 0)
        {
            done = 1;
        }
        else
        {
            code = OC1 ? OC1 : OC2;
            if (code & TOP)
            {
                x = x1 + (1 / m) * (ymax - y1);
                y = ymax;
            }
            else if (code & BOTTOM)
            {
                x = x1 + (1 / m) * (ymin - y1);
                y = ymin;
            }
            else if (code & RIGHT)
            {
                y = y1 + m * (xmax - x1);
                x = xmax;
            }
            else
            {
                x = xmin;
                y = y1 + m * (xmin - x1);
            }

            if (code == OC1)
            {
                x1 = x;
                y1 = y;
                OC1 = outcode(x1, y1);
            }
            else
            {
                x2 = x;
                y2 = y;
                OC2 = outcode(x2, y2);
            }
        }
    } while (!done);

    if (accept)
    {
        sx = (xvmax - xvmin) / (xmax - xmin);
        sy = (yvmax - yvmin) / (ymax - ymin);
        vx1 = xvmin + (x1 - xmin) * sx;
        vy1 = yvmin + (y1 - ymin) * sy;
        vx2 = xvmin + (x2 - xmin) * sx;
        vy2 = yvmin + (y2 - ymin) * sy;
    }
}

void display()
{
    glClear(GL_COLOR_BUFFER_BIT);
    glLineWidth(2);

    // Below code is to draw the user entered line
    glColor3f(1.0, 0.0, 0.0);
    glBegin(GL_LINES);
    glVertex2d(x1, y1);
    glVertex2d(x2, y2);
    glEnd();

    // Below code is to draw the clipping window
    glBegin(GL_LINE_LOOP);
    glVertex2f(xmin, ymin);
    glVertex2f(xmax, ymin);
    glVertex2f(xmax, ymax);
    glVertex2f(xmin, ymax);
    glEnd();

    cohen(x1, y1, x2, y2);

    // Below code is to draw the viewport
    glBegin(GL_LINE_LOOP);
    glVertex2f(xvmin, yvmin);
    glVertex2f(xvmax, yvmin);
    glVertex2f(xvmax, yvmax);
    glVertex2f(xvmin, yvmax);
    glEnd();

    // to draw the clipped lines at viewport
    glBegin(GL_LINES);
    glVertex2d(vx1, vy1);
    glVertex2d(vx2, vy2);
    glEnd();

    glFlush();
}

void myinit()
{
    glClearColor(1.0, 1.0, 1.0, 1.0);
    glColor3f(1.0, 0.0, 0.0);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(0, 500, 0, 500);
}

int main(int argc, char **argv)
{
    // Case 1: (55, 55, 90, 90)
    // Case 2: (10, 20, 30, 40)
    // Case 3: x1=60, y1=20, x2=80, y2=120
    // Case 3: (55, 25, 111, 86)
    printf("\nEnter the point\n");
    scanf("%f%f%f%f", &x1, &y1, &x2, &y2);

    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);
    glutInitWindowSize(500, 500);
    glutCreateWindow("Cohen Suderland Line Clipping Algorithm");
    glutDisplayFunc(display);
    myinit();
    glutMainLoop();
    return 0;
}
