
#include "picture.h"
#include "helper.h"
#include <iostream>
#include <cstdlib>
using namespace std;

Picture img;

int colors[9][3] = {
    { 0, 0, 0 },       // Black
    { 255, 0, 0 },     // Red
    { 0, 255, 0 },     // Green
    { 0, 0, 255 },     // Blue
    { 255, 255, 0 },   // Yellow
    { 255, 255, 255 }, // White
    { 255, 165, 0 },   // Orange
    { 128, 0, 128 },   // Purple
    { 255, 105, 180 }  // Pink
};

int selectedColor = 0;

// LINE FUNCTION
void line(Picture& img, int x1, int y1, int x2, int y2,
    int r, int g, int b)
{
    int dx = x2 - x1;
    int dy = y2 - y1;

    int steps = abs(dx);

    if (abs(dy) > steps)
        steps = abs(dy);

    int i = 0;

    while (i <= steps)
    {
        int x = x1 + i * dx / (steps == 0 ? 1 : steps);
        int y = y1 + i * dy / (steps == 0 ? 1 : steps);

        if (x >= 0 && x < img.W && y >= 0 && y < img.H)
        {
            img.pic[y][x][0] = r;
            img.pic[y][x][1] = g;
            img.pic[y][x][2] = b;
        }

        i++;
    }
}

// RECTANGLE FUNCTION
void drawRect(Picture& img, int x, int y, int w, int h,
    int r, int g, int b)
{
    int dy = 0;

    while (dy < h)
    {
        int dx = 0;

        while (dx < w)
        {
            int px = x + dx;
            int py = y + dy;

            if (px >= 0 && px < img.W &&
                py >= 0 && py < img.H)
            {
                img.pic[py][px][0] = r;
                img.pic[py][px][1] = g;
                img.pic[py][px][2] = b;
            }

            dx++;
        }

        dy++;
    }
}



void drawMenu(Picture& img)
{
    // Main background
    drawRect(img, 0, 0, img.W, img.H, 235, 239, 244);

    // LEFT PANEL - TOOLS
    drawRect(img, 0, 0, 180, img.H, 38, 52, 70);

    // CENTER PANEL - CANVAS
    drawRect(img, 180, 0, 620, img.H, 255, 255, 255);

    // RIGHT PANEL - SETTINGS
    drawRect(img, 800, 0, 200, img.H, 38, 52, 70);

    // Panel separators
    drawRect(img, 178, 0, 2, img.H, 190, 200, 215);
    drawRect(img, 798, 0, 2, img.H, 190, 200, 215);

    // LEFT: TOOL BUTTONS
    int i = 0;

    while (i < 10)
    {
        int y = 55 + i * 65;

        drawRect(img, 15, y, 150, 42,
            60, 78, 100);

        i++;
    }

    // RIGHT: NINE COLOR BOXES
    i = 0;

    while (i < 9)
    {
        int x = 820 + (i % 3) * 55;
        int y = 65 + (i / 3) * 40;

        drawRect(img, x, y, 35, 28,
            colors[i][0],
            colors[i][1],
            colors[i][2]);

        i++;
    }

    // RIGHT: IMAGE ADJUSTMENTS BUTTONS
    i = 0;

    while (i < 4)
    {
        int y = 245 + i * 48;

        drawRect(img, 815, y, 170, 35,
            60, 78, 100);

        i++;
    }

    // RIGHT: EFFECTS BUTTONS
    i = 0;

    while (i < 3)
    {
        int y = 495 + i * 48;

        drawRect(img, 815, y, 170, 35,
            60, 78, 100);

        i++;
    }
}

// MAIN FUNCTION
int main()
{
    img.W = 2000;
    img.H = 900;

    // Initialize image
    int y = 0;

    while (y < img.H)
    {
        int x = 0;

        while (x < img.W)
        {
            img.pic[y][x][0] = 255;
            img.pic[y][x][1] = 255;
            img.pic[y][x][2] = 255;

            x++;
        }

        y++;
    }

    // Draw menu AFTER image initialization
    drawMenu(img);

    cout << "Hold left mouse: Paint | Click: Select color | Q: Quit\n";

    while (display(img, 60))
    {
        // QUIT
        if (is_key_pressed('Q'))
        {
            close_display();
        }

        // MOUSE CLICK
        if (is_mouse_left_pressed())
        {
            Position pos = get_mouse_pos();

            cout << "Clicked at " << pos.x << ", " << pos.y
                << " after " << get_time() << " seconds\n";

            // COLOR SELECTION
            if (pos.y >= 105 && pos.y <= 135)
            {
                int i = 0;

                while (i < 9)
                {
                    int x = 10 + i * 42;

                    if (pos.x >= x && pos.x <= x + 30)
                    {
                        selectedColor = i;

                        cout << "Color selected: " << i << endl;
                    }

                    i++;
                }
            }
        }

        // FREEHAND PAINTING
        if (is_mouse_left_down())
        {
            Position pos = get_mouse_pos();

            if (pos.y >= 145)
            {
                int dy = -2;

                while (dy <= 2)
                {
                    int dx = -2;

                    while (dx <= 2)
                    {
                        int px = pos.x + dx;
                        int py = pos.y + dy;

                        if (px >= 0 && px < img.W &&
                            py >= 145 && py < img.H)
                        {
                            img.pic[py][px][0] = colors[selectedColor][0];
                            img.pic[py][px][1] = colors[selectedColor][1];
                            img.pic[py][px][2] = colors[selectedColor][2];
                        }

                        dx++;
                    }

                    dy++;
                }
            }
        }
    }

    return 0;
}



/*
Build and run on Windows (in the w64devkit terminal that comes with the raylib installer):
g++ paint.cpp helper.cpp -o paint_app.exe -IC:/raylib/raylib/src -LC:/raylib/raylib/src -lraylib -lopengl32 -lgdi32 -lwinmm
./paint_app.exe

Build and run on macOS:
g++ -std=c++17 paint.cpp helper.cpp -o paint_app -I$(brew --prefix)/include -L$(brew --prefix)/lib -lraylib
./paint_app

Build and run on Linux:
g++ -std=c++17 -O2 paint.cpp helper.cpp -o paint_app -lraylib -lGL -lm -lpthread -ldl -lrt -lX11
./paint_app
*/