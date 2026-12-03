#include <windows.h>
#include <GL/gl.h>
#include <GL/glu.h>

void drawRectangle(float x1, float y1, float x2, float y2) {
    glBegin(GL_QUADS);
        glVertex2f(x1, y1);
        glVertex2f(x2, y1);
        glVertex2f(x2, y2);
        glVertex2f(x1, y2);
    glEnd();
}

void drawTriangle(float x1, float y1, float x2, float y2, float x3, float y3) {
    glBegin(GL_TRIANGLES);
        glVertex2f(x1, y1);
        glVertex2f(x2, y2);
        glVertex2f(x3, y3);
    glEnd();
}

void drawHouse() {
    // House walls - Light yellow
    glColor3f(1.0, 0.8, 0.4);
    drawRectangle(-150, -150, 150, 100);

    // Roof - Red
    glColor3f(0.8, 0.1, 0.1);
    drawTriangle(-180, 100, 180, 100, 0, 250);

    // Door - Brown
    glColor3f(0.4, 0.2, 0.0);
    drawRectangle(-35, -150, 35, 0);

    // Door knob - Yellow
    glColor3f(1.0, 1.0, 0.0);
    glPointSize(8.0);
    glBegin(GL_POINTS);
        glVertex2f(22, -75);
    glEnd();

    // Left window - Blue
    glColor3f(0.2, 0.6, 1.0);
    drawRectangle(-125, -30, -65, 35);

    // Right window - Blue
    drawRectangle(65, -30, 125, 35);

    // Window frames - Black
    glColor3f(0.0, 0.0, 0.0);
    drawRectangle(-97, -30, -93, 35);
    drawRectangle(-125, 0, -65, 4);
    drawRectangle(95, -30, 99, 35);
    drawRectangle(65, 0, 125, 4);

    // Chimney - Dark brown
    glColor3f(0.4, 0.15, 0.05);
    drawRectangle(80, 150, 120, 220);
}

void display() {
    glClear(GL_COLOR_BUFFER_BIT);
    drawHouse();
    glFlush();
}

LRESULT CALLBACK WindowProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
    switch (msg) {
        case WM_PAINT: {
            PAINTSTRUCT ps;
            BeginPaint(hwnd, &ps);
            display();
            EndPaint(hwnd, &ps);
            return 0;
        }
        case WM_DESTROY:
            PostQuitMessage(0);
            return 0;
    }
    return DefWindowProcA(hwnd, msg, wp, lp);
}

int main() {
    HINSTANCE h = GetModuleHandle(NULL);
    WNDCLASSA wc = {};
    wc.lpfnWndProc = WindowProc;
    wc.hInstance = h;
    wc.lpszClassName = "HouseGL";
    wc.hCursor = LoadCursor(NULL, IDC_ARROW);
    RegisterClassA(&wc);

    HWND hwnd = CreateWindowA("HouseGL", "2D House Drawing with Colour Filling",
        WS_OVERLAPPEDWINDOW, 100, 100, 700, 600, NULL, NULL, h, NULL);

    HDC hdc = GetDC(hwnd);
    PIXELFORMATDESCRIPTOR pfd = { sizeof(pfd), 1, PFD_DRAW_TO_WINDOW | PFD_SUPPORT_OPENGL, PFD_TYPE_RGBA, 32 };
    SetPixelFormat(hdc, ChoosePixelFormat(hdc, &pfd), &pfd);
    wglMakeCurrent(hdc, wglCreateContext(hdc));

    glClearColor(0.6, 0.85, 1.0, 1.0);
    gluOrtho2D(-350, 350, -300, 300);

    ShowWindow(hwnd, SW_SHOW);

    MSG msg;
    while (GetMessageA(&msg, NULL, 0, 0) > 0) {
        TranslateMessage(&msg);
        DispatchMessageA(&msg);
    }
    return 0;
}
