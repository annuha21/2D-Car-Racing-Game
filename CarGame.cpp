#include <GLUT/glut.h>
#include <cstdlib>
#include <ctime>
#include <string>
#include <sstream>
#include <cmath>

float playerX = 0.0f;

float enemyX[3] = {-0.42f, 0.42f, 0.0f};
float enemyY[3] = {1.2f, 2.0f, 2.8f};

float roadLineY[8] = {
    -1.0f, -0.7f, -0.4f, -0.1f,
     0.2f, 0.5f, 0.8f, 1.1f
};

float speed = 0.012f;
int score = 0;

bool gameStarted = false;
bool paused = false;
bool gameOver = false;

void rectangle(float x1, float y1, float x2, float y2) {
    glBegin(GL_QUADS);
    glVertex2f(x1, y1);
    glVertex2f(x2, y1);
    glVertex2f(x2, y2);
    glVertex2f(x1, y2);
    glEnd();
}

void drawText(float x, float y, std::string text) {
    glRasterPos2f(x, y);

    for (char c : text) {
        glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, c);
    }
}

void drawCar(float x, float y, float r, float g, float b) {

    glColor3f(0.05f, 0.05f, 0.05f);
    rectangle(x - 0.09f, y - 0.17f, x + 0.09f, y + 0.17f);

    glColor3f(r, g, b);
    rectangle(x - 0.075f, y - 0.15f, x + 0.075f, y + 0.15f);

    glColor3f(0.65f, 0.85f, 1.0f);
    rectangle(x - 0.055f, y + 0.035f, x + 0.055f, y + 0.105f);

    glColor3f(0.15f, 0.25f, 0.35f);
    rectangle(x - 0.055f, y - 0.105f, x + 0.055f, y - 0.035f);

    glColor3f(1.0f, 1.0f, 0.5f);
    rectangle(x - 0.065f, y + 0.12f, x - 0.025f, y + 0.15f);
    rectangle(x + 0.025f, y + 0.12f, x + 0.065f, y + 0.15f);

    glColor3f(0.1f, 0.1f, 0.1f);
    rectangle(x - 0.105f, y - 0.11f, x - 0.075f, y - 0.03f);
    rectangle(x + 0.075f, y - 0.11f, x + 0.105f, y - 0.03f);
    rectangle(x - 0.105f, y + 0.04f, x - 0.075f, y + 0.12f);
    rectangle(x + 0.075f, y + 0.04f, x + 0.105f, y + 0.12f);
}

void drawRoad() {

    glColor3f(0.15f, 0.55f, 0.18f);
    rectangle(-1.0f, -1.0f, 1.0f, 1.0f);

    glColor3f(0.22f, 0.22f, 0.22f);
    rectangle(-0.62f, -1.0f, 0.62f, 1.0f);

    glColor3f(1.0f, 1.0f, 1.0f);
    rectangle(-0.65f, -1.0f, -0.62f, 1.0f);
    rectangle(0.62f, -1.0f, 0.65f, 1.0f);

    for (int i = 0; i < 8; i++) {
        rectangle(-0.015f, roadLineY[i],
                   0.015f, roadLineY[i] + 0.15f);
    }
}

void resetGame() {

    playerX = 0.0f;

    enemyX[0] = -0.42f;
    enemyX[1] = 0.42f;
    enemyX[2] = 0.0f;

    enemyY[0] = 1.2f;
    enemyY[1] = 2.0f;
    enemyY[2] = 2.8f;

    for (int i = 0; i < 8; i++) {
        roadLineY[i] = -1.0f + i * 0.3f;
    }

    score = 0;
    speed = 0.012f;

    paused = false;
    gameOver = false;
    gameStarted = true;
}

void drawScene() {

    glClear(GL_COLOR_BUFFER_BIT);

    drawRoad();

    for (int i = 0; i < 3; i++) {
        drawCar(enemyX[i], enemyY[i], 0.9f, 0.1f, 0.1f);
    }

    drawCar(playerX, -0.65f, 0.1f, 0.35f, 1.0f);

    glColor3f(1.0f, 1.0f, 1.0f);

    drawText(-0.95f, 0.90f, "CAR RACING");

    std::stringstream ss;
    ss << "Score: " << score;
    drawText(0.55f, 0.90f, ss.str());

    if (!gameStarted) {

        glColor3f(1.0f, 1.0f, 0.2f);
        drawText(-0.22f, 0.25f, "CAR RACING");

        glColor3f(1.0f, 1.0f, 1.0f);
        drawText(-0.25f, 0.05f, "Press ENTER to Start");
        drawText(-0.25f, -0.10f, "A/D or Arrow Keys");
    }

    if (paused && gameStarted && !gameOver) {

        glColor3f(1.0f, 1.0f, 0.0f);
        drawText(-0.12f, 0.15f, "PAUSED");

        glColor3f(1.0f, 1.0f, 1.0f);
        drawText(-0.23f, 0.00f, "Press P to Resume");
    }

    if (gameOver) {

        glColor3f(1.0f, 0.1f, 0.1f);
        drawText(-0.22f, 0.15f, "GAME OVER");

        glColor3f(1.0f, 1.0f, 1.0f);
        drawText(-0.25f, 0.00f, "Press R to Restart");
    }

    glutSwapBuffers();
}

void update(int value) {

    if (gameStarted && !paused && !gameOver) {

        for (int i = 0; i < 8; i++) {

            roadLineY[i] -= speed * 2.0f;

            if (roadLineY[i] < -1.1f) {
                roadLineY[i] = 1.1f;
            }
        }

        for (int i = 0; i < 3; i++) {

            enemyY[i] -= speed;

            if (enemyY[i] < -1.3f) {

                enemyY[i] = 1.3f;
                enemyX[i] = (rand() % 3 - 1) * 0.42f;

                score++;

                if (speed < 0.035f) {
                    speed += 0.0005f;
                }
            }

            if (enemyY[i] < -0.42f &&
                enemyY[i] > -0.90f &&
                fabs(playerX - enemyX[i]) < 0.17f) {

                gameOver = true;
            }
        }
    }

    glutPostRedisplay();
    glutTimerFunc(16, update, 0);
}

void moveLeft() {

    if (gameStarted && !paused && !gameOver &&
        playerX > -0.42f) {

        playerX -= 0.42f;
    }

    glutPostRedisplay();
}

void moveRight() {

    if (gameStarted && !paused && !gameOver &&
        playerX < 0.42f) {

        playerX += 0.42f;
    }

    glutPostRedisplay();
}

void specialKeys(int key, int x, int y) {

    if (key == GLUT_KEY_LEFT) {
        moveLeft();
    }

    if (key == GLUT_KEY_RIGHT) {
        moveRight();
    }
}

void keyboard(unsigned char key, int x, int y) {

    if (key == 13 && !gameStarted) {
        resetGame();
    }

    else if ((key == 'p' || key == 'P') &&
             gameStarted && !gameOver) {

        paused = !paused;
    }

    else if ((key == 'r' || key == 'R') &&
             gameOver) {

        resetGame();
    }

    else if (key == 'a' || key == 'A') {
        moveLeft();
    }

    else if (key == 'd' || key == 'D') {
        moveRight();
    }

    glutPostRedisplay();
}

void init() {

    glClearColor(0.1f, 0.5f, 0.1f, 1.0f);

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();

    glOrtho(-1.0, 1.0, -1.0, 1.0, -1.0, 1.0);
}

int main(int argc, char** argv) {

    srand(time(0));

    glutInit(&argc, argv);

    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);
    glutInitWindowSize(800, 700);
    glutInitWindowPosition(100, 50);

    glutCreateWindow("2D Car Racing Game");

    init();

    glutDisplayFunc(drawScene);
    glutSpecialFunc(specialKeys);
    glutKeyboardFunc(keyboard);
    glutTimerFunc(16, update, 0);

    glutMainLoop();

    return 0;
}
