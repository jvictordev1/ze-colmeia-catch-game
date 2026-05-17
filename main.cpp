#include <GL/glut.h>
#include <SDL2/SDL.h>
#include <SDL2/SDL_mixer.h>
#include <cmath>
#include <ctime>
#include <iostream>
#include <string>
#include <vector>

// Configurações da Janela
const int WINDOW_WIDTH = 800;
const int WINDOW_HEIGHT = 600;

// Tipos de Itens
enum ItemType { HONEY_POT, BASKET, BEE };

// Entidade Base
struct GameObject {
    float x, y;
    float width, height;
};

// Estrutura do Item
struct Item : GameObject {
    ItemType type;
    bool active;
};

// Estado Global do Jogo
GameObject player = {350.0f, 20.0f, 100.0f, 60.0f};
std::vector<Item> items;
int score = 0;
int lives = 3;
float fallSpeed = 3.0f;
bool gameOver = false;
int currentLevel = 0;

// Sons
Mix_Chunk* soundPoint = nullptr;
Mix_Chunk* soundDamage = nullptr;
Mix_Chunk* soundLevelUp = nullptr;

// Protótipos
void drawPlayer();
void drawItem(const Item& item);
void drawText(float x, float y, const std::string& text);
void drawCenteredText(float y, const std::string& text);
void update(int value);
void spawnItem(int value);
void resetGame();
void cleanup();

void drawCircle(float x, float y, float radius, float r, float g, float b) {
    glColor3f(r, g, b);
    glBegin(GL_POLYGON);
    for (int i = 0; i < 360; i++) {
        float theta = i * 3.14159f / 180.0f;
        glVertex2f(x + radius * cos(theta), y + radius * sin(theta));
    }
    glEnd();
}

void drawPlayer() {
    drawCircle(player.x + 50, player.y + 40, 25, 0.4f, 0.2f, 0.0f);
    drawCircle(player.x + 30, player.y + 60, 8, 0.4f, 0.2f, 0.0f);
    drawCircle(player.x + 70, player.y + 60, 8, 0.4f, 0.2f, 0.0f);
    glColor3f(0.5f, 0.25f, 0.05f);
    glBegin(GL_QUADS);
    glVertex2f(player.x, player.y);
    glVertex2f(player.x + player.width, player.y);
    glVertex2f(player.x + player.width, player.y + player.height / 2);
    glVertex2f(player.x, player.y + player.height / 2);
    glEnd();

    glColor3f(1.0f, 1.0f, 1.0f);
    glBegin(GL_TRIANGLES);
    glVertex2f(player.x + 40, player.y + 35);
    glVertex2f(player.x + 60, player.y + 35);
    glVertex2f(player.x + 50, player.y + 25);
    glEnd();
}

void drawItem(const Item& item) {
    if (!item.active) return;

    if (item.type == HONEY_POT) {
        glColor3f(1.0f, 0.7f, 0.0f);
        glBegin(GL_POLYGON);
        glVertex2f(item.x + 5, item.y);
        glVertex2f(item.x + item.width - 5, item.y);
        glVertex2f(item.x + item.width, item.y + item.height - 5);
        glVertex2f(item.x, item.y + item.height - 5);
        glEnd();
        glColor3f(0.6f, 0.3f, 0.0f);
        glBegin(GL_QUADS);
        glVertex2f(item.x - 2, item.y + item.height - 5);
        glVertex2f(item.x + item.width + 2, item.y + item.height - 5);
        glVertex2f(item.x + item.width + 2, item.y + item.height);
        glVertex2f(item.x - 2, item.y + item.height);
        glEnd();
    } else if (item.type == BASKET) {
        glColor3f(0.8f, 0.0f, 0.0f);
        glBegin(GL_QUADS);
        glVertex2f(item.x, item.y);
        glVertex2f(item.x + item.width, item.y);
        glVertex2f(item.x + item.width, item.y + item.height);
        glVertex2f(item.x, item.y + item.height);
        glEnd();
    } else if (item.type == BEE) {
        drawCircle(item.x + 15, item.y + 15, 12, 1.0f, 1.0f, 0.0f);
        glColor3f(0.0f, 0.0f, 0.0f);
        glLineWidth(3);
        glBegin(GL_LINES);
        glVertex2f(item.x + 10, item.y + 5);
        glVertex2f(item.x + 10, item.y + 25);
        glVertex2f(item.x + 20, item.y + 5);
        glVertex2f(item.x + 20, item.y + 25);
        glEnd();
    }
}

void drawText(float x, float y, const std::string& text) {
    glRasterPos2f(x, y);
    for (char c : text) {
        glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, c);
    }
}

void drawCenteredText(float y, const std::string& text) {
    int textWidth = 0;
    for (char c : text) {
        textWidth += glutBitmapWidth(GLUT_BITMAP_HELVETICA_18, c);
    }
    float x = (WINDOW_WIDTH - textWidth) / 2.0f;
    glRasterPos2f(x, y);
    for (char c : text) {
        glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, c);
    }
}

void resetGame() {
    score = 0;
    lives = 3;
    fallSpeed = 3.0f;
    gameOver = false;
    currentLevel = 0;
    items.clear();
    player.x = 350.0f;
    glutTimerFunc(1000, spawnItem, 0);
    glutTimerFunc(16, update, 0);
}

void keyboard(unsigned char key, int x, int y) {
    if (gameOver && (key == 'r' || key == 'R')) {
        resetGame();
    }
    if (key == 27) { // ESC
        cleanup();
        exit(0);
    }
}

void display() {
    glClear(GL_COLOR_BUFFER_BIT);

    // Desenha o chão
    glColor3f(0.3f, 0.2f, 0.1f);
    glBegin(GL_QUADS);
    glVertex2f(0, 0);
    glVertex2f(WINDOW_WIDTH, 0);
    glVertex2f(WINDOW_WIDTH, 20);
    glVertex2f(0, 20);
    glEnd();

    if (!gameOver) {
        drawPlayer();
        for (const auto& item : items) {
            drawItem(item);
        }

        // HUD
        glColor3f(1.0f, 1.0f, 1.0f);
        drawText(20, WINDOW_HEIGHT - 30, "Pontuação: " + std::to_string(score));
        drawText(WINDOW_WIDTH - 100, WINDOW_HEIGHT - 30, "Vidas: " + std::to_string(lives));
    } else {
        glColor3f(1.0f, 0.0f, 0.0f);
        drawCenteredText(WINDOW_HEIGHT / 2 + 20, "FIM DE JOGO");
        glColor3f(1.0f, 1.0f, 1.0f);
        drawCenteredText(WINDOW_HEIGHT / 2 - 10, "Pontuação Final: " + std::to_string(score));
        drawCenteredText(WINDOW_HEIGHT / 2 - 40, "Pressione 'R' para Reiniciar");
    }

    glutSwapBuffers();
}

void keyboardSpecial(int key, int x, int y) {
    if (gameOver) return;

    float step = 20.0f;
    switch (key) {
        case GLUT_KEY_LEFT:
            if (player.x > 0) player.x -= step;
            break;
        case GLUT_KEY_RIGHT:
            if (player.x + player.width < WINDOW_WIDTH) player.x += step;
            break;
    }
    glutPostRedisplay();
}

bool checkCollision(GameObject a, GameObject b) {
    return (a.x < b.x + b.width && a.x + a.width > b.x && a.y < b.y + b.height && a.y + a.height > b.y);
}

void spawnItem(int value) {
    if (gameOver) return;

    Item newItem;
    newItem.x = rand() % (WINDOW_WIDTH - 40);
    newItem.y = WINDOW_HEIGHT;
    newItem.width = 30;
    newItem.height = 30;
    newItem.active = true;

    int r = rand() % 100;
    if (r < 70)
        newItem.type = HONEY_POT;
    else if (r < 85)
        newItem.type = BASKET;
    else
        newItem.type = BEE;

    items.push_back(newItem);

    int nextSpawn = 1000 + (rand() % 1000);
    glutTimerFunc(nextSpawn, spawnItem, 0);
}

void update(int value) {
    if (gameOver) return;

    for (auto it = items.begin(); it != items.end();) {
        if (it->active) {
            it->y -= fallSpeed;

            if (checkCollision(player, *it)) {
                if (it->type == HONEY_POT) {
                    score++;
                    if (soundPoint) Mix_PlayChannel(-1, soundPoint, 0);
                } else if (it->type == BASKET) {
                    score += 3;
                    if (soundPoint) Mix_PlayChannel(-1, soundPoint, 0);
                } else if (it->type == BEE) {
                    lives--;
                    if (soundDamage) Mix_PlayChannel(-1, soundDamage, 0);
                }

                it->active = false;
            } else if (it->y + it->height < 0) {
                if (it->type == HONEY_POT) {
                    lives--;
                    if (soundDamage) Mix_PlayChannel(-1, soundDamage, 0);
                }
                it->active = false;
            }
        }

        if (!it->active) {
            it = items.erase(it);
        } else {
            ++it;
        }
    }

    if (lives <= 0) {
        gameOver = true;
    }

    fallSpeed = 3.0f + (score / 10.0f);

    int newLevel = score / 10;
    if (newLevel > currentLevel) {
        if (soundLevelUp) Mix_PlayChannel(-1, soundLevelUp, 0);
        currentLevel = newLevel;
    }

    glutPostRedisplay();
    glutTimerFunc(16, update, 0);
}

void cleanup() {
    if (soundPoint) Mix_FreeChunk(soundPoint);
    if (soundDamage) Mix_FreeChunk(soundDamage);
    if (soundLevelUp) Mix_FreeChunk(soundLevelUp);
    Mix_CloseAudio();
    SDL_Quit();
}

void init() {
    glClearColor(0.1f, 0.4f, 0.1f, 1.0f);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(0, WINDOW_WIDTH, 0, WINDOW_HEIGHT);
    srand(time(NULL));

    // Inicializa SDL Audio
    if (SDL_Init(SDL_INIT_AUDIO) < 0) {
        std::cerr << "Erro SDL: " << SDL_GetError() << std::endl;
        return;
    }

    if (Mix_OpenAudio(44100, MIX_DEFAULT_FORMAT, 2, 2048) < 0) {
        std::cerr << "Erro Mix: " << Mix_GetError() << std::endl;
        return;
    }

    // Carrega sons
    soundPoint = Mix_LoadWAV("point.wav");
    soundDamage = Mix_LoadWAV("damage.wav");
    soundLevelUp = Mix_LoadWAV("levelup.wav");

    if (!soundPoint || !soundDamage || !soundLevelUp) {
        std::cerr << "Erro ao carregar arquivos .wav" << std::endl;
    }
}

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);
    glutInitWindowSize(WINDOW_WIDTH, WINDOW_HEIGHT);
    glutCreateWindow("Ze Colmeia: Pegue o Mel");

    init();

    glutDisplayFunc(display);
    glutKeyboardFunc(keyboard);
    glutSpecialFunc(keyboardSpecial);
    glutTimerFunc(16, update, 0);
    glutTimerFunc(1000, spawnItem, 0);

    glutMainLoop();
    cleanup();
    return 0;
}
