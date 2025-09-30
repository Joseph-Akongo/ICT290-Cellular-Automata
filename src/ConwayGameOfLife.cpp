// ConwayGameOfLife.cpp
// ICT290 Exercise 3
// Compile with: g++ ConwayGameOfLife.cpp -lfreeglut -lopengl32 -lglu32 -std=c++14 -o life

#include <GL/freeglut.h>
#include <vector>
#include <iostream>
#include <cstdlib>
#include <ctime>

int n;                     // grid size n x n
std::vector<std::vector<int>> grid, nextGrid;
int cellSize = 10;         // pixel size of each cell
bool running = true;       // pause/resume

// Count live neighbours for (x,y)
int countNeighbours(int x, int y) {
    int count = 0;
    for (int dx = -1; dx <= 1; dx++) {
        for (int dy = -1; dy <= 1; dy++) {
            if (dx == 0 && dy == 0) continue;
            int nx = x + dx, ny = y + dy;
            if (nx >= 0 && nx < n && ny >= 0 && ny < n) {
                count += grid[nx][ny];
            }
        }
    }
    return count;
}

// Update the grid using Conway’s rules
void updateGrid() {
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            int neighbours = countNeighbours(i, j);
            if (grid[i][j] == 1) {
                if (neighbours < 2 || neighbours > 3)
                    nextGrid[i][j] = 0;
                else
                    nextGrid[i][j] = 1;
            }
            else {
                if (neighbours == 3)
                    nextGrid[i][j] = 1;
                else
                    nextGrid[i][j] = 0;
            }
        }
    }
    grid.swap(nextGrid);
}

// Draw the grid
void display() {
    glClear(GL_COLOR_BUFFER_BIT);

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            if (grid[i][j] == 1) {
                glColor3f(0.0f, 1.0f, 0.0f); // green for alive
            }
            else {
                glColor3f(0.0f, 0.0f, 0.0f); // black for dead
            }
            int x = i * cellSize;
            int y = j * cellSize;
            glBegin(GL_QUADS);
            glVertex2i(x, y);
            glVertex2i(x + cellSize, y);
            glVertex2i(x + cellSize, y + cellSize);
            glVertex2i(x, y + cellSize);
            glEnd();
        }
    }

    glutSwapBuffers();
}

// Timer callback for updating
void timer(int value) {
    if (running) {
        updateGrid();
        glutPostRedisplay();
    }
    glutTimerFunc(100, timer, 0); // call again in 100 ms
}

// Keyboard controls
void keyboard(unsigned char key, int, int) {
    if (key == 27) exit(0);        // ESC to quit
    if (key == ' ') running = !running; // Space toggles pause
}

int main(int argc, char** argv) {
    std::cout << "Enter grid size n: ";
    std::cin >> n;

    grid.resize(n, std::vector<int>(n, 0));
    nextGrid = grid;

    srand((unsigned)time(nullptr));
    // random initial state
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            grid[i][j] = rand() % 2;

    int windowSize = n * cellSize;

    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);
    glutInitWindowSize(windowSize, windowSize);
    glutCreateWindow("Conway's Game of Life");

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(0, windowSize, 0, windowSize);

    glutDisplayFunc(display);
    glutKeyboardFunc(keyboard);
    glutTimerFunc(100, timer, 0);

    glutMainLoop();
    return 0;
}
