#include <GL/freeglut.h>
#include <vector>
#include <cstdlib>
#include <ctime>

float squareAngle = 0.0f;
float triangleAngle = 0.0f;
float circleScale = 1.0f;
int scaleDir = 1;

float objR = 1.0f, objG = 0.0f, objB = 0.0f;
float squareColorR = 1.0f, squareColorG = 1.0f, squareColorB = 1.0f;

float bgR = 0.2f, bgG = 0.2f, bgB = 0.2f;

int mainWindow, subWindow, window2;

struct Circle {
    float x, y, scale, r, g, b;
    int dir;
};
std::vector<Circle> circles;

void drawSquare() {
    glBegin(GL_QUADS);
    glColor3f(squareColorR, squareColorG, squareColorB);
    glVertex2f(-0.5f, -0.5f);
    glVertex2f(0.5f, -0.5f);
    glVertex2f(0.5f, 0.5f);
    glVertex2f(-0.5f, 0.5f);
    glEnd();
}

void drawTriangle() {
    glBegin(GL_TRIANGLES);
    glVertex2f(-0.5f, -0.5f);
    glVertex2f(0.5f, -0.5f);
    glVertex2f(0.0f, 0.5f);
    glEnd();
}

void drawCircle() {
    glBegin(GL_TRIANGLE_FAN);
    glVertex2f(0.0f, 0.0f);
    for (int i = 0; i <= 360; i++) {
        float angle = i * 3.14159f / 180.0f;
        float x = cos(angle);
        float y = sin(angle);
        glVertex2f(x, y);
    }
    glEnd();
}

void drawEllipse() {
    glBegin(GL_TRIANGLE_FAN);
    glVertex2f(0.0f, 0.0f);
    for (int i = 0; i <= 360; i++) {
        float angle = i * 3.14159f / 180.0f;
        float x = cos(angle);
        float y = 0.6f * sin(angle);
        glVertex2f(x, y);
    }
    glEnd();
}

void displayMain() {
    glClear(GL_COLOR_BUFFER_BIT);

    glPushMatrix();
    glRotatef(squareAngle, 0, 0, 1);
    drawSquare();
    glPopMatrix();

    for (auto& c : circles) {
        glPushMatrix();
        glTranslatef(c.x, c.y, 0);
        glScalef(c.scale, c.scale, 1);
        glColor3f(c.r, c.g, c.b);
        drawCircle();
        glPopMatrix();
    }

    glutSwapBuffers();
}

void displaySub() {
    glClearColor(bgR, bgG, bgB, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT);

    glColor3f(1.0f, 0.0f, 0.0f);
    drawEllipse();

    glutSwapBuffers();
}

void displayWindow2() {
    glClear(GL_COLOR_BUFFER_BIT);

    glColor3f(objR, objG, objB);

    glPushMatrix();
    glTranslatef(-0.5f, 0.0f, 0.0f);  
    glScalef(0.5f, 0.5f, 1.0f);      
    glRotatef(triangleAngle, 0, 0, 1);
    drawTriangle();
    glPopMatrix();

    glPushMatrix();
    glTranslatef(0.5f, 0.0f, 0.0f);
    glScalef(0.25f * circleScale, 0.25f * circleScale, 1);
    drawCircle();
    glPopMatrix();

    glutSwapBuffers();
}

void idle() {
    squareAngle += 0.2f;
    triangleAngle -= 0.3f;  

    circleScale += scaleDir * 0.002f;
    if (circleScale > 1.2f || circleScale < 0.8f) scaleDir *= -1;

    for (auto& c : circles) {
        c.scale += c.dir * 0.0008f;
        if (c.scale > 0.25f || c.scale < 0.1f) c.dir *= -1;
    }

    glutPostRedisplay();
}

void processSubMenu(int option) {
    switch (option) {
    case 1: bgR = 1; bgG = 0; bgB = 0; break;
    case 2: bgR = 0; bgG = 1; bgB = 0; break;
    case 3: bgR = 0; bgG = 0; bgB = 1; break;
    }
    glutPostRedisplay();
}

void createSubMenu() {
    int menu = glutCreateMenu(processSubMenu);
    glutAddMenuEntry("Red Background", 1);
    glutAddMenuEntry("Green Background", 2);
    glutAddMenuEntry("Blue Background", 3);
    glutAttachMenu(GLUT_RIGHT_BUTTON);
}

void processMainMenu(int option) {
    switch (option) {
    case 1: glutIdleFunc(NULL); break;
    case 2: glutIdleFunc(idle); break;
    case 3: squareColorR = 1; squareColorG = 1; squareColorB = 1; break;
    case 4: squareColorR = 1; squareColorG = 0; squareColorB = 0; break;
    case 5: squareColorR = 0; squareColorG = 1; squareColorB = 0; break;
    }
    glutPostRedisplay();
}

void createMainMenu() {
    int squareColors = glutCreateMenu(processMainMenu);
    glutAddMenuEntry("White", 3);
    glutAddMenuEntry("Red", 4);
    glutAddMenuEntry("Green", 5);

    int mainMenu = glutCreateMenu(processMainMenu);
    glutAddMenuEntry("Stop Animation", 1);
    glutAddMenuEntry("Start Animation", 2);
    glutAddSubMenu("Square Colors", squareColors);

    glutAttachMenu(GLUT_RIGHT_BUTTON);
}

void keyboard(unsigned char key, int, int) {
    switch (key) {
    case 'r': objR = 1; objG = 0; objB = 0; break;
    case 'g': objR = 0; objG = 1; objB = 0; break;
    case 'b': objR = 0; objG = 0; objB = 1; break;
    case 'y': objR = 1; objG = 1; objB = 0; break;
    case 'o': objR = 1; objG = 0.5f; objB = 0; break;
    case 'p': objR = 1; objG = 0; objB = 1; break;
    case 'w': objR = 1; objG = 1; objB = 1; break;
    }
    glutPostRedisplay();
}

void mouse(int button, int state, int x, int y) {
    if (button == GLUT_LEFT_BUTTON && state == GLUT_DOWN) {
        Circle c;
        c.x = (2.0f * x / 500.0f) - 1.0f;
        c.y = 1.0f - (2.0f * y / 500.0f);
        c.scale = 0.1f;
        c.dir = 1;
        c.r = (float)rand() / RAND_MAX;
        c.g = (float)rand() / RAND_MAX;
        c.b = (float)rand() / RAND_MAX;
        circles.push_back(c);
    }
}

int main(int argc, char** argv) {
    srand(time(0));
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);
    glutInitWindowSize(500, 500);

    mainWindow = glutCreateWindow("Main Window");
    glutDisplayFunc(displayMain);
    glutMouseFunc(mouse);
    createMainMenu();

    subWindow = glutCreateSubWindow(mainWindow, 50, 50, 200, 200);
    glutDisplayFunc(displaySub);
    createSubMenu();

    window2 = glutCreateWindow("Window 2");
    glutDisplayFunc(displayWindow2);
    glutKeyboardFunc(keyboard);

    glutIdleFunc(idle);

    glutMainLoop();
    return 0;
}
