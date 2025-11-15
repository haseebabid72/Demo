#pragma once
#include "raylib.h"
#include "datastructures.h"

/*
 * PIPE CLASS & MANAGER
 * Manages pipes using:
 * - QUEUE for spawning and removing pipes in FIFO order
 */

struct Pipe {
    Vector2 position;
    float width;
    float gapHeight;
    float gapY;
    bool scored;

    Pipe() : position({0, 0}), width(80), gapHeight(180), gapY(0), scored(false) {}
    Pipe(float x, float gapY, float gapH)
        : position({x, 0}), width(80), gapHeight(gapH), gapY(gapY), scored(false) {}

    Rectangle getTopRect() const {
        return { position.x, 0, width, gapY };
    }

    Rectangle getBottomRect(float screenHeight) const {
        return { position.x, gapY + gapHeight, width, screenHeight - (gapY + gapHeight) };
    }
};

class PipeManager {
private:
    // QUEUE: Pipes spawn on right and exit on left (FIFO)
    // WHY: Natural ordering - first pipe spawned is first to exit screen
    Queue<Pipe> pipes;

    float spawnTimer;
    float spawnInterval;
    float scrollSpeed;
    float screenWidth;
    float screenHeight;

    int pipesSpawned;
    int pipesRemoved;

public:
    PipeManager();

    void init(float scrWidth, float scrHeight);
    void update(float deltaTime, bool isPlaying);
    void draw(Texture2D pipeTexture);
    void reset();

    void spawnPipe();
    void removeOffscreenPipes();

    // Check collision with bird
    bool checkCollision(Rectangle birdHitbox);

    // Check if bird passed pipe for scoring
    bool checkScoring(float birdX);

    // Visualize queue for educational purposes
    void drawQueueVisualization(Font font, int x, int y);

    // Getters
    int getPipeCount() const { return pipes.size(); }
    Queue<Pipe>& getPipes() { return pipes; }
    float getScrollSpeed() const { return scrollSpeed; }
    void setScrollSpeed(float speed) { scrollSpeed = speed; }
};
