#include <GL/glew.h>
#include <GLFW/glfw3.h>
#include <math.h>

#define WINDOW_WIDTH 1024
#define WINDOW_HEIGHT 512
#define PI 3.1415926535
#define FOV (PI / 3) // 60 degrees
#define NUM_RAYS 60
float px, py, pdx, pdy, pa;

float boxPosX = 0.0f, boxPosY = 0.0f;
float px = 300, py = 300;

int mapX = 8, mapY = 8, mapS = 64;

// Set when the picture may have changed; display() only draws when it is set
int needsRedraw = 1;

int map[] =
    {
        1,
        1,
        1,
        1,
        1,
        1,
        1,
        1,
        1,
        0,
        0,
        0,
        0,
        0,
        0,
        1,
        1,
        1,
        0,
        0,
        0,
        1,
        1,
        1,
        1,
        0,
        0,
        1,
        0,
        0,
        0,
        1,
        1,
        1,
        0,
        0,
        0,
        1,
        1,
        1,
        1,
        0,
        0,
        0,
        0,
        0,
        0,
        1,
        1,
        1,
        1,
        0,
        0,
        0,
        1,
        1,
        1,
        1,
        1,
        1,
        1,
        1,
        1,
        1,

};

void drawRays3D()
{
    int r, step;
    int rayX[NUM_RAYS], rayY[NUM_RAYS], wallTop[NUM_RAYS], wallBottom[NUM_RAYS];
    float faceX = cos(pa), faceY = sin(pa);
    float screenEdge = tan(FOV / 2);
    int startX = floor(px / mapS), startY = floor(py / mapS);

    for (r = 0; r < NUM_RAYS; r++)
    {
        // Each ray points one unit ahead plus some amount sideways, spaced evenly
        // across the screen from -screenEdge to +screenEdge so flat walls stay flat
        float side = ((r + 0.5f) * 2 / NUM_RAYS - 1) * screenEdge;
        float dirX = faceX - faceY * side;
        float dirY = faceY + faceX * side;

        // Distance to the next vertical and horizontal grid line, and between lines.
        // A ray parallel to the lines never reaches one.
        int tileX = startX, tileY = startY;
        float gapX = dirX == 0 ? INFINITY : mapS / fabs(dirX);
        float gapY = dirY == 0 ? INFINITY : mapS / fabs(dirY);
        float nextX = dirX == 0 ? INFINITY : ((tileX + (dirX > 0)) * mapS - px) / dirX;
        float nextY = dirY == 0 ? INFINITY : ((tileY + (dirY > 0)) * mapS - py) / dirY;

        // Walk from tile to tile until the ray enters a wall. The ray moves one unit
        // ahead per unit of distance, so distance needs no fisheye correction.
        float distance = 0;
        int hit = 0;
        for (step = 0; step < mapX + mapY && !hit; step++)
        {
            if (nextX < nextY)
            {
                distance = nextX;
                nextX += gapX;
                tileX += dirX > 0 ? 1 : -1;
            }
            else
            {
                distance = nextY;
                nextY += gapY;
                tileY += dirY > 0 ? 1 : -1;
            }
            hit = tileX >= 0 && tileX < mapX && tileY >= 0 && tileY < mapY && map[tileY * mapX + tileX] == 1;
        }

        rayX[r] = px + dirX * distance;
        rayY[r] = py + dirY * distance;

        //Draw 3D Walls

        float lineH = 0;
        if (hit)
            lineH = distance > mapS ? (mapS * 320) / distance : 320;
        float lineO = 160 - lineH/2;

        wallTop[r] = lineO;
        wallBottom[r] = lineH + lineO;
    }

    // Changing the line width between lines forces a separate draw for each one,
    // so draw all the rays together and then all the walls
    glColor3f(1, 0, 0);
    glLineWidth(3);
    glBegin(GL_LINES);
    for (r = 0; r < NUM_RAYS; r++)
    {
        glVertex2i(px, py);
        glVertex2i(rayX[r], rayY[r]);
    }
    glEnd();

    glLineWidth(8);
    glBegin(GL_LINES);
    for (r = 0; r < NUM_RAYS; r++)
    {
        glVertex2i(r*8+530, wallTop[r]);
        glVertex2i(r*8+530, wallBottom[r]);
    }
    glEnd();
}

void refreshCallback(GLFWwindow *window)
{
    needsRedraw = 1;
}

void framebufferSizeCallback(GLFWwindow *window, int width, int height)
{
    needsRedraw = 1;
}

void keyCallback(GLFWwindow *window, int key, int scancode, int action, int mods)
{
    const float speed = 5.0f;

    if (action == GLFW_PRESS || action == GLFW_REPEAT)
    {
        needsRedraw = 1;
        switch (key)
        {
        case GLFW_KEY_A:
            pa -= 0.1;
            if (pa < 0)
            {
                pa += 2 * PI;
            }
            pdx = cos(pa) * 5;
            pdy = sin(pa) * 5;
            break;
        case GLFW_KEY_D:
            pa += 0.1;
            if (pa > 2 * PI)
            {
                pa -= 2 * PI;
            }
            pdx = cos(pa) * 5;
            pdy = sin(pa) * 5;
            break;
        case GLFW_KEY_W:
            px += pdx;
            py += pdy;
            break;
        case GLFW_KEY_S:
            px -= pdx;
            py -= pdy;
            break;
        }
    }
}

void drawPlayer()
{
    glColor3f(1, 1, 0);
    glPointSize(8);
    glBegin(GL_POINTS);
    glVertex2f(px, py);
    glEnd();

    glLineWidth(3);
    glBegin(GL_LINES);
    glVertex2i(px, py);
    glVertex2i(px + pdx * 5, py + pdy * 5);
    glEnd();
}

void drawMap2D()
{
    int x, y, xo, yo;

    glBegin(GL_QUADS);
    for (y = 0; y < mapY; y++)
    {
        for (x = 0; x < mapX; x++)
        {
            if (map[y * mapX + x] == 1)
            {
                glColor3f(1, 1, 1);
            }
            else
            {
                glColor3f(0, 0, 0);
            }
            xo = x * mapS;
            yo = y * mapS;
            glVertex2f(xo + 1, yo + 1);
            glVertex2f(xo + 1, yo + mapS - 1);
            glVertex2f(xo + mapS - 1, yo + mapS - 1);
            glVertex2f(xo + mapS - 1, yo + 1);
        }
    }
    glEnd();
}

int display(GLFWwindow *window)
{
    if (!window)
    {
        glfwTerminate();
        return -1;
    }

    glfwMakeContextCurrent(window);
    if (glewInit() != GLEW_OK)
    {
        return -1;
    }

    glfwSetKeyCallback(window, keyCallback);
    glfwSetWindowRefreshCallback(window, refreshCallback);
    glfwSetFramebufferSizeCallback(window, framebufferSizeCallback);

    int window_width = 1024, window_height = 512;

    glfwGetFramebufferSize(window, &window_width, &window_height);

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    glOrtho(0, window_width, window_height, 0, -1, 1);
    glMatrixMode(GL_MODELVIEW);

    glClearColor(0.3, 0.3, 0.3, 0);

    while (!glfwWindowShouldClose(window))
    {
        if (needsRedraw)
        {
            needsRedraw = 0;
            glClear(GL_COLOR_BUFFER_BIT);

            glLoadIdentity();

            drawMap2D();
            drawPlayer();
            drawRays3D();

            glfwSwapBuffers(window);
        }

        // Sleep until there is input instead of redrawing an unchanged picture
        glfwWaitEvents();
    }

    return 0;
}

int main()
{
    pdx = cos(pa) * 5;
    pdy = sin(pa) * 5;
    px = 300, py = 300;

    if (!glfwInit())
    {
        return -1;
    }

    GLFWwindow *window = glfwCreateWindow(1024, 512, "Raycaster", NULL, NULL);

    display(window);

    glfwTerminate();
    return 0;
}
