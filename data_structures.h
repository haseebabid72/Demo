#pragma once
#include "raylib.h"
#include <vector>
#include <queue>
#include <stack>
#include <unordered_map>
#include <deque>
#include <string>

// ============================================================================
// EDUCATIONAL DATA STRUCTURES FOR FLAPPY BIRD
// Each data structure is chosen based on specific use cases and performance
// ============================================================================

// ----------------------------------------------------------------------------
// 1. QUEUE - Pipe Generation System (FIFO - First In First Out)
// ----------------------------------------------------------------------------
// WHY QUEUE: Pipes need to be generated and displayed in order. The first
// pipe generated should be the first one displayed (FIFO principle).
// TIME COMPLEXITY: enqueue O(1), dequeue O(1)
// SPACE COMPLEXITY: O(n) where n is number of pre-generated pipes
// ----------------------------------------------------------------------------
struct PipeData {
    float yPosition;      // Y position of the gap
    int gapSize;          // Size of the gap between pipes
    bool processed;       // Has this pipe been spawned?
};

class PipeQueue {
private:
    std::queue<PipeData> pipeQueue;

public:
    // Pre-generate pipes for smooth gameplay
    void generatePipes(int count);

    // Get next pipe without removing (peek operation)
    PipeData peek();

    // Get and remove next pipe
    PipeData dequeue();

    // Add new pipe to queue
    void enqueue(PipeData pipe);

    bool isEmpty();
    int size();
};

// ----------------------------------------------------------------------------
// 2. STACK - Game Replay System (LIFO - Last In First Out)
// ----------------------------------------------------------------------------
// WHY STACK: For replay, we need to reverse time - the most recent state
// should be shown first when rewinding (LIFO principle).
// TIME COMPLEXITY: push O(1), pop O(1)
// SPACE COMPLEXITY: O(m) where m is max replay frames (we limit to 600)
// ----------------------------------------------------------------------------
struct ReplayGameState {
    Vector2 birdPosition;
    double birdVelocity;
    int frame;
    int score;
    std::vector<Vector2> pipePositions;
};

class ReplayStack {
private:
    std::stack<ReplayGameState> states;
    const int MAX_FRAMES = 600;  // 10 seconds at 60 FPS
    int frameCount;

public:
    ReplayStack() : frameCount(0) {}

    // Record current game state
    void recordState(const ReplayGameState& state);

    // Get previous state (for replay)
    ReplayGameState popState();

    // Check if replay available
    bool canReplay();

    // Clear replay data
    void clear();

    int getFrameCount() { return frameCount; }
};

// ----------------------------------------------------------------------------
// 3. LINKED LIST - Score History (Dynamic Size)
// ----------------------------------------------------------------------------
// WHY LINKED LIST: Score history grows dynamically and we frequently
// insert at the front. Linked lists excel at insertions without reallocation.
// TIME COMPLEXITY: insert at front O(1), traversal O(n)
// SPACE COMPLEXITY: O(k) where k is number of scores stored
// ----------------------------------------------------------------------------
struct ScoreNode {
    int score;
    int timestamp;      // Game frame when achieved
    ScoreNode* next;

    ScoreNode(int s, int t) : score(s), timestamp(t), next(nullptr) {}
};

class ScoreHistory {
private:
    ScoreNode* head;
    int count;
    const int MAX_HISTORY = 10;

public:
    ScoreHistory() : head(nullptr), count(0) {}
    ~ScoreHistory();

    // Add new score at front
    void addScore(int score, int timestamp);

    // Get last N scores
    std::vector<int> getRecentScores(int n);

    // Get average of all scores
    float getAverage();

    // Clear history
    void clear();

    int getCount() { return count; }
};

// ----------------------------------------------------------------------------
// 4. PRIORITY QUEUE - Power-up System (Highest Priority First)
// ----------------------------------------------------------------------------
// WHY PRIORITY QUEUE: Power-ups should be used based on priority/value.
// Most valuable power-ups should be used first (max heap).
// TIME COMPLEXITY: insert O(log n), extract-max O(log n)
// SPACE COMPLEXITY: O(p) where p is number of power-ups
// ----------------------------------------------------------------------------
enum PowerUpType {
    SHIELD,         // Priority 3 - Protects from one collision
    SLOW_MOTION,    // Priority 2 - Slows game speed
    SCORE_MULTIPLIER // Priority 1 - 2x score for 5 seconds
};

struct PowerUp {
    PowerUpType type;
    int priority;
    float duration;     // How long it lasts (seconds)
    int value;          // Score value or effectiveness

    // For priority queue comparison (higher priority first)
    bool operator<(const PowerUp& other) const {
        return priority < other.priority;
    }
};

class PowerUpQueue {
private:
    std::priority_queue<PowerUp> powerUps;

public:
    // Add power-up to queue
    void addPowerUp(PowerUpType type);

    // Use highest priority power-up
    PowerUp useNext();

    // Check if any power-ups available
    bool haspowerUps();

    int count();

    // Clear all power-ups
    void clear();
};

// ----------------------------------------------------------------------------
// 5. HASH MAP - Achievements System (Fast Lookup)
// ----------------------------------------------------------------------------
// WHY HASH MAP: Achievements need O(1) lookup to check if unlocked.
// Hash maps provide constant time access by key.
// TIME COMPLEXITY: insert O(1), lookup O(1), delete O(1)
// SPACE COMPLEXITY: O(a) where a is number of achievements
// ----------------------------------------------------------------------------
struct Achievement {
    std::string name;
    std::string description;
    bool unlocked;
    int requirement;    // Score/pipes needed to unlock

    Achievement() : unlocked(false), requirement(0) {}
    Achievement(std::string n, std::string d, int req)
        : name(n), description(d), unlocked(false), requirement(req) {}
};

class AchievementSystem {
private:
    std::unordered_map<std::string, Achievement> achievements;

public:
    AchievementSystem();

    // Check and unlock achievements based on score
    void checkAchievements(int score, int pipes);

    // Get achievement status
    bool isUnlocked(const std::string& id);

    // Get all achievements
    std::vector<Achievement> getAllAchievements();

    // Get unlocked count
    int getUnlockedCount();

    // Reset all achievements
    void reset();
};

// ----------------------------------------------------------------------------
// 6. DEQUE - Performance Tracking (Sliding Window)
// ----------------------------------------------------------------------------
// WHY DEQUE: Track last N scores efficiently with O(1) operations at both ends.
// Perfect for sliding window algorithms (remove old, add new).
// TIME COMPLEXITY: push_back O(1), push_front O(1), pop O(1)
// SPACE COMPLEXITY: O(w) where w is window size
// ----------------------------------------------------------------------------
class PerformanceTracker {
private:
    std::deque<int> recentScores;
    const int WINDOW_SIZE = 10;

public:
    // Add new score (removes oldest if full)
    void addScore(int score);

    // Get average of recent scores
    float getRecentAverage();

    // Get highest score in window
    int getBestInWindow();

    // Get trend (improving/declining)
    std::string getTrend();

    // Clear tracking data
    void clear();

    int getWindowSize() { return recentScores.size(); }
};

// ----------------------------------------------------------------------------
// ACTIVE POWER-UP TRACKING
// ----------------------------------------------------------------------------
struct ActivePowerUp {
    PowerUpType type;
    float timeRemaining;

    ActivePowerUp(PowerUpType t, float time) : type(t), timeRemaining(time) {}
};
