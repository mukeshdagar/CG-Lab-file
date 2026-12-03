#include <windows.h>
#include <GL/gl.h>
#include <GL/glu.h>
#include <cstdlib>
#include <cmath>

// Traffic signal states
enum SignalState {
    RED,
    GREEN,
    YELLOW
};

SignalState signalState = RED;

float carX = -350.0f;
int signalTimer = 0;

// Draw a filled rectangle
void drawRectangle(float x1, float y1, float x2, float y2)
{
    glBegin(GL_QUADS);
        glVertex2f(x1, y1);
        glVertex2f(x2, y1);
        glVertex2f(x2, y2);
        glVertex2f(x1, y2);
    glEnd();
}

void drawCircle(float cx, float cy, float radius)
{
    glBegin(GL_TRIANGLE_FAN);
        glVertex2f(cx, cy);
        for (int i = 0; i <= 100; i++)
        {
            float angle = 2.0f * 3.1415926f * i / 100;
            glVertex2f(
                cx + radius * std::cos(angle),
                cy + radius * std::sin(angle)
            );
        }
    glEnd();
}

// Draw traffic signal
void drawTrafficSignal()
{
    // Signal housing
    glColor3f(0.15f, 0.15f, 0.15f);
    drawRectangle(180, 40, 250, 240);

    // Red light
    if (signalState == RED)
        glColor3f(1, 0, 0);
    else
        glColor3f(0.3f, 0, 0);
    drawCircle(215, 200, 22);

    // Yellow light
    if (signalState == YELLOW)
        glColor3f(1, 1, 0);
    else
        glColor3f(0.3f, 0.3f, 0);
    drawCircle(215, 140, 22);

    // Green light
    if (signalState == GREEN)
        glColor3f(0, 1, 0);
    else
        glColor3f(0, 0.3f, 0);
    drawCircle(215, 80, 22);

    // Signal pole
    glColor3f(0.3f, 0.3f, 0.3f);
    drawRectangle(207, -80, 223, 40);
}

// Draw road
void drawRoad()
{
    glColor3f(0.25f, 0.25f, 0.25f);
    drawRectangle(-400, -150, 400, -40);

    // Road markings
    glColor3f(1, 1, 1);
    for (int x = -380; x < 400; x += 100)
        drawRectangle(x, -98, x + 50, -93);
}

// Draw car
void drawCar()
{
    // Car body
    glColor3f(0.1f, 0.4f, 1.0f);
    drawRectangle(carX, -110, carX + 90, -70);

    // Car roof
    drawRectangle(carX + 20, -70, carX + 65, -45);

    // Wheels
    glColor3f(0, 0, 0);
    drawCircle(carX + 20, -112, 12);
    drawCircle(carX + 70, -112, 12);
}

// Timer-based signal and car update
void update()
{
    signalTimer++;

    if (signalTimer >= 50) {
        signalTimer = 0;
        if (signalState == RED)
            signalState = GREEN;
        else if (signalState == GREEN)
            signalState = YELLOW;
        else
            signalState = RED;
    }

    if (signalState == GREEN) {
        carX += 3.0f;
        if (carX > 420)
            carX = -450;
    }
}

// Display function
void display()
{
    glClear(GL_COLOR_BUFFER_BIT);
    drawRoad();
    drawTrafficSignal();
    drawCar();
    glFlush();
}

LRESULT CALLBACK WindowProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp)
{
    switch (msg) {
        case WM_CREATE:
            SetTimer(hwnd, 1, 100, NULL);
            return 0;
        case WM_TIMER:
            update();
            InvalidateRect(hwnd, NULL, FALSE);
            return 0;
        case WM_PAINT: {
            PAINTSTRUCT ps;
            BeginPaint(hwnd, &ps);
            display();
            EndPaint(hwnd, &ps);
            return 0;
        }
        case WM_DESTROY:
            KillTimer(hwnd, 1);
            PostQuitMessage(0);
            return 0;
    }
    return DefWindowProcA(hwnd, msg, wp, lp);
}

int main()
{
    HINSTANCE h = GetModuleHandle(NULL);
    WNDCLASSA wc = {};
    wc.lpfnWndProc = WindowProc;
    wc.hInstance = h;
    wc.lpszClassName = "TrafficGL";
    wc.hCursor = LoadCursor(NULL, IDC_ARROW);
    RegisterClassA(&wc);

    HWND hwnd = CreateWindowA("TrafficGL", "2D Traffic Signal Simulation",
        WS_OVERLAPPEDWINDOW, 100, 100, 800, 600, NULL, NULL, h, NULL);

    HDC hdc = GetDC(hwnd);
    PIXELFORMATDESCRIPTOR pfd = { sizeof(pfd), 1, PFD_DRAW_TO_WINDOW | PFD_SUPPORT_OPENGL, PFD_TYPE_RGBA, 32 };
    SetPixelFormat(hdc, ChoosePixelFormat(hdc, &pfd), &pfd);
    wglMakeCurrent(hdc, wglCreateContext(hdc));

    glClearColor(0.8f, 0.9f, 1.0f, 1.0f);
    gluOrtho2D(-400, 400, -300, 300);

    ShowWindow(hwnd, SW_SHOW);

    MSG msg;
    while (GetMessageA(&msg, NULL, 0, 0) > 0) {
        TranslateMessage(&msg);
        DispatchMessageA(&msg);
    }
    return 0;
}
