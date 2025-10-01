#include <GL/glut.h>
#include <cmath>
#include <algorithm>
#include <iostream>

float angleX = 0.0f, angleY = 0.0f;
float scale = 1.0f;
float transX = 0.0f, transY = 0.0f, transZ = 0.0f;

enum Mode { MODE_SCALE, MODE_ROTATE, MODE_TRANSLATE };
Mode currentMode = MODE_ROTATE;

float deltaScale = 0.05f;
float deltaRotate = 5.0f;
float deltaTranslate = 0.1f;

GLfloat vertices[][3] = {
    {-0.5,-0.5,-0.5}, {0.5,-0.5,-0.5}, {0.5,0.5,-0.5}, {-0.5,0.5,-0.5},
    {-0.5,-0.5, 0.5}, {0.5,-0.5, 0.5}, {0.5,0.5, 0.5}, {-0.5,0.5, 0.5}
};

GLfloat colors[][3] = {
    {0,0,0}, {1,0,0}, {1,1,0}, {0,1,0},
    {0,0,1}, {1,0,1}, {1,1,1}, {0,1,1}
};

GLubyte cubeIndices[][4] = {
    {0,1,2,3}, {4,5,6,7},
    {0,1,5,4}, {2,3,7,6},
    {0,3,7,4}, {1,2,6,5}
};

void drawCube() {
    for (int i = 0; i < 6; i++) {
        glBegin(GL_QUADS);
        for (int j = 0; j < 4; j++) {
            glColor3fv(colors[cubeIndices[i][j]]);
            glVertex3fv(vertices[cubeIndices[i][j]]);
        }
        glEnd();
    }
}

void display() {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    glPushMatrix();
    glTranslatef(transX, transY, transZ);
    glScalef(scale, scale, scale);
    glRotatef(angleX, 1, 0, 0);
    glRotatef(angleY, 0, 1, 0);

    drawCube();

    glPopMatrix();
    glutSwapBuffers();
}

void reshape(int w, int h) {
    glViewport(0, 0, w, h);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(60, (float)w / h, 1.0, 20.0);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
    gluLookAt(5, 5, 5, 0, 0, 0, 0, 1, 0);
}

void keyboard(unsigned char key, int, int) {
    switch (key) {
        case 's': currentMode = MODE_SCALE; break;
        case 'r': currentMode = MODE_ROTATE; break;
        case 't': currentMode = MODE_TRANSLATE; break;

        case 'x':
            if (currentMode == MODE_TRANSLATE) transX -= deltaTranslate;
            else if (currentMode == MODE_SCALE) scale = std::max(0.1f, scale - deltaScale);
            else if (currentMode == MODE_ROTATE) angleX -= deltaRotate;
            break;

        case 'X':
            if (currentMode == MODE_TRANSLATE) transX += deltaTranslate;
            else if (currentMode == MODE_SCALE) scale += deltaScale;
            else if (currentMode == MODE_ROTATE) angleX += deltaRotate;
            break;

        case 'y': 
            if (currentMode == MODE_ROTATE) angleY -= deltaRotate;
            else if (currentMode == MODE_TRANSLATE) transY -= deltaTranslate;
            break;

        case 'Y':
            if (currentMode == MODE_ROTATE) angleY += deltaRotate;
            else if (currentMode == MODE_TRANSLATE) transY += deltaTranslate;
            break;

        case '+':
            if (currentMode == MODE_SCALE) deltaScale += 0.01f;
            else if (currentMode == MODE_ROTATE) deltaRotate += 1.0f;
            else if (currentMode == MODE_TRANSLATE) deltaTranslate += 0.05f;
            break;

        case '-':
            if (currentMode == MODE_SCALE) deltaScale = std::max(0.01f, deltaScale - 0.01f);
            else if (currentMode == MODE_ROTATE) deltaRotate = std::max(1.0f, deltaRotate - 1.0f);
            else if (currentMode == MODE_TRANSLATE) deltaTranslate = std::max(0.01f, deltaTranslate - 0.05f);
            break;

        case '0':
            angleX = angleY = 0.0f;
            scale = 1.0f;
            transX = transY = transZ = 0.0f;
            deltaScale = 0.05f;
            deltaRotate = 5.0f;
            deltaTranslate = 0.1f;
            break;
    }
    glutPostRedisplay();
}

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
    glutInitWindowSize(600, 600);
    glutCreateWindow("RGB Color Cube");

    glEnable(GL_DEPTH_TEST);

    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutKeyboardFunc(keyboard);

    std::cout << "Controls:\n"
        << " r - rotate mode\n s - scale mode\n t - translate mode\n"
        << " x/X - adjust X (depending on mode)\n"
        << " y/Y - rotate around Y\n"
        << " +/- - adjust delta\n"
        << " 0 - reset\n";

    glutMainLoop();
    return 0;
}
