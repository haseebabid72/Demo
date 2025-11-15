#include "data_structures.h"
#include <algorithm>
#include <cstdlib>
#include <numeric>

// ============================================================================
// PIPE QUEUE IMPLEMENTATION
// ============================================================================

void PipeQueue::generatePipes(int count) {
    for (int i = 0; i < count; i++) {
        PipeData pipe;
        pipe.yPosition = rand() % 275 + 75;
        pipe.gapSize = 200;
        pipe.processed = false;
        pipeQueue.push(pipe);
    }
}

PipeData PipeQueue::peek() {
    if (!pipeQueue.empty()) {
        return pipeQueue.front();
    }
    PipeData empty = {300, 200, true};
    return empty;
}

PipeData PipeQueue::dequeue() {
    if (!pipeQueue.empty()) {
        PipeData pipe = pipeQueue.front();
        pipeQueue.pop();
        return pipe;
    }
    PipeData empty = {300, 200, true};
    return empty;
}

void PipeQueue::enqueue(PipeData pipe) {
    pipeQueue.push(pipe);
}

bool PipeQueue::isEmpty() {
    return pipeQueue.empty();
}

int PipeQueue::size() {
    return pipeQueue.size();
}

// ============================================================================
// REPLAY STACK IMPLEMENTATION
// ============================================================================

void ReplayStack::recordState(const ReplayGameState& state) {
    // Limit memory usage by capping stack size
    if (frameCount >= MAX_FRAMES) {
        return;  // Stop recording when limit reached
    }

    states.push(state);
    frameCount++;
}

ReplayGameState ReplayStack::popState() {
    if (!states.empty()) {
        ReplayGameState state = states.top();
        states.pop();
        frameCount--;
        return state;
    }
    // Return empty state if stack is empty
    ReplayGameState empty;
    empty.birdPosition = {250, 300};
    empty.birdVelocity = 0;
    empty.frame = 0;
    empty.score = 0;
    return empty;
}

bool ReplayStack::canReplay() {
    return !states.empty();
}

void ReplayStack::clear() {
    while (!states.empty()) {
        states.pop();
    }
    frameCount = 0;
}

// ============================================================================
// SCORE HISTORY IMPLEMENTATION (Linked List)
// ============================================================================

ScoreHistory::~ScoreHistory() {
    clear();
}

void ScoreHistory::addScore(int score, int timestamp) {
    // Create new node
    ScoreNode* newNode = new ScoreNode(score, timestamp);

    // Insert at front (O(1) operation)
    newNode->next = head;
    head = newNode;
    count++;

    // Remove oldest if exceeds max
    if (count > MAX_HISTORY) {
        ScoreNode* current = head;
        ScoreNode* prev = nullptr;

        // Traverse to second-to-last node
        while (current->next != nullptr) {
            prev = current;
            current = current->next;
        }

        // Remove last node
        if (prev != nullptr) {
            prev->next = nullptr;
            delete current;
            count--;
        }
    }
}

std::vector<int> ScoreHistory::getRecentScores(int n) {
    std::vector<int> scores;
    ScoreNode* current = head;
    int retrieved = 0;

    while (current != nullptr && retrieved < n) {
        scores.push_back(current->score);
        current = current->next;
        retrieved++;
    }

    return scores;
}

float ScoreHistory::getAverage() {
    if (count == 0) return 0.0f;

    int sum = 0;
    ScoreNode* current = head;

    while (current != nullptr) {
        sum += current->score;
        current = current->next;
    }

    return (float)sum / count;
}

void ScoreHistory::clear() {
    while (head != nullptr) {
        ScoreNode* temp = head;
        head = head->next;
        delete temp;
    }
    count = 0;
}

// ============================================================================
// POWER-UP QUEUE IMPLEMENTATION (Priority Queue)
// ============================================================================

void PowerUpQueue::addPowerUp(PowerUpType type) {
    PowerUp powerUp;
    powerUp.type = type;

    switch (type) {
        case SHIELD:
            powerUp.priority = 3;  // Highest priority
            powerUp.duration = 0;   // One-time use
            powerUp.value = 1;
            break;
        case SLOW_MOTION:
            powerUp.priority = 2;
            powerUp.duration = 5.0f;
            powerUp.value = 50;
            break;
        case SCORE_MULTIPLIER:
            powerUp.priority = 1;
            powerUp.duration = 5.0f;
            powerUp.value = 2;
            break;
    }

    powerUps.push(powerUp);
}

PowerUp PowerUpQueue::useNext() {
    if (!powerUps.empty()) {
        PowerUp powerUp = powerUps.top();
        powerUps.pop();
        return powerUp;
    }

    // Return default power-up if empty
    PowerUp empty;
    empty.type = SCORE_MULTIPLIER;
    empty.priority = 0;
    empty.duration = 0;
    empty.value = 0;
    return empty;
}

bool PowerUpQueue::haspowerUps() {
    return !powerUps.empty();
}

int PowerUpQueue::count() {
    return powerUps.size();
}

void PowerUpQueue::clear() {
    while (!powerUps.empty()) {
        powerUps.pop();
    }
}

// ============================================================================
// ACHIEVEMENT SYSTEM IMPLEMENTATION (Hash Map)
// ============================================================================

AchievementSystem::AchievementSystem() {
    // Initialize achievements with O(1) lookup
    achievements["first_point"] = Achievement(
        "First Point", "Score your first point!", 1
    );
    achievements["getting_started"] = Achievement(
        "Getting Started", "Score 5 points", 5
    );
    achievements["novice"] = Achievement(
        "Novice Flyer", "Score 10 points", 10
    );
    achievements["intermediate"] = Achievement(
        "Intermediate", "Score 20 points", 20
    );
    achievements["expert"] = Achievement(
        "Expert Flyer", "Score 50 points", 50
    );
    achievements["master"] = Achievement(
        "Master of Flight", "Score 100 points", 100
    );
}

void AchievementSystem::checkAchievements(int score, int pipes) {
    // O(1) lookup and update for each achievement
    for (auto& pair : achievements) {
        if (!pair.second.unlocked && score >= pair.second.requirement) {
            pair.second.unlocked = true;
        }
    }
}

bool AchievementSystem::isUnlocked(const std::string& id) {
    auto it = achievements.find(id);
    if (it != achievements.end()) {
        return it->second.unlocked;
    }
    return false;
}

std::vector<Achievement> AchievementSystem::getAllAchievements() {
    std::vector<Achievement> result;
    for (const auto& pair : achievements) {
        result.push_back(pair.second);
    }
    return result;
}

int AchievementSystem::getUnlockedCount() {
    int count = 0;
    for (const auto& pair : achievements) {
        if (pair.second.unlocked) count++;
    }
    return count;
}

void AchievementSystem::reset() {
    for (auto& pair : achievements) {
        pair.second.unlocked = false;
    }
}

// ============================================================================
// PERFORMANCE TRACKER IMPLEMENTATION (Deque)
// ============================================================================

void PerformanceTracker::addScore(int score) {
    // Add to back
    recentScores.push_back(score);

    // Remove from front if exceeds window size (sliding window)
    if (recentScores.size() > WINDOW_SIZE) {
        recentScores.pop_front();
    }
}

float PerformanceTracker::getRecentAverage() {
    if (recentScores.empty()) return 0.0f;

    int sum = std::accumulate(recentScores.begin(), recentScores.end(), 0);
    return (float)sum / recentScores.size();
}

int PerformanceTracker::getBestInWindow() {
    if (recentScores.empty()) return 0;

    return *std::max_element(recentScores.begin(), recentScores.end());
}

std::string PerformanceTracker::getTrend() {
    if (recentScores.size() < 3) return "Not enough data";

    // Compare first half average with second half average
    int midpoint = recentScores.size() / 2;
    float firstHalf = 0, secondHalf = 0;

    for (int i = 0; i < midpoint; i++) {
        firstHalf += recentScores[i];
    }
    firstHalf /= midpoint;

    for (size_t i = midpoint; i < recentScores.size(); i++) {
        secondHalf += recentScores[i];
    }
    secondHalf /= (recentScores.size() - midpoint);

    if (secondHalf > firstHalf * 1.1f) return "Improving!";
    else if (secondHalf < firstHalf * 0.9f) return "Declining";
    else return "Stable";
}

void PerformanceTracker::clear() {
    recentScores.clear();
}
