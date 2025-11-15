#pragma once
#include "raylib.h"
#include "datastructures.h"

/*
 * POWERUP SYSTEM
 * Manages power-ups using:
 * - PRIORITY QUEUE to process power-ups by importance
 */

enum PowerUpType {
    POWERUP_SHIELD = 3,      // Priority 3 (Highest - prevents death)
    POWERUP_SLOW_TIME = 2,   // Priority 2 (Slows game speed)
    POWERUP_SCORE_BOOST = 1  // Priority 1 (Double points)
};

struct PowerUp {
    Vector2 position;
    PowerUpType type;
    float radius;
    bool active;
    float duration;
    float lifetime;
    int priority;
    Color color;

    PowerUp() : position({0, 0}), type(POWERUP_SCORE_BOOST), radius(20),
                active(true), duration(5.0f), lifetime(0), priority(1), color(GOLD) {}

    PowerUp(float x, float y, PowerUpType t)
        : position({x, y}), type(t), radius(20), active(true),
          duration(5.0f), lifetime(0) {

        // Set priority and visuals based on type
        switch(type) {
            case POWERUP_SHIELD:
                priority = 3;
                color = SKYBLUE;
                break;
            case POWERUP_SLOW_TIME:
                priority = 2;
                color = PURPLE;
                break;
            case POWERUP_SCORE_BOOST:
                priority = 1;
                color = GOLD;
                break;
        }
    }

    Rectangle getHitbox() const {
        return { position.x - radius, position.y - radius, radius * 2, radius * 2 };
    }
};

class PowerUpManager {
private:
    // PRIORITY QUEUE: Process power-ups by importance
    // WHY: Shield (prevents death) should activate before score boost
    PriorityQueue<PowerUp> activePowerUps;

    std::vector<PowerUp> worldPowerUps;  // Power-ups in the game world
    float spawnTimer;
    float spawnInterval;
    float screenWidth;
    float screenHeight;

    // Active effects
    bool shieldActive;
    bool slowTimeActive;
    bool scoreBoostActive;
    float shieldTimer;
    float slowTimeTimer;
    float scoreBoostTimer;

public:
    PowerUpManager();

    void init(float scrWidth, float scrHeight);
    void update(float deltaTime, bool isPlaying, float scrollSpeed);
    void draw();
    void reset();

    void spawnPowerUp();
    PowerUp* checkCollision(Rectangle birdHitbox);
    void activatePowerUp(const PowerUp& powerUp);
    void updateActiveEffects(float deltaTime);

    // Visualize priority queue
    void drawPriorityQueueVisualization(Font font, int x, int y);

    // Getters for active effects
    bool hasShield() const { return shieldActive; }
    bool hasSlowTime() const { return slowTimeActive; }
    bool hasScoreBoost() const { return scoreBoostActive; }
    float getTimeScale() const { return slowTimeActive ? 0.5f : 1.0f; }
    int getScoreMultiplier() const { return scoreBoostActive ? 2 : 1; }
};
