# Flappy Bird - Data Structures Edition

An educational refactoring of Flappy Bird that demonstrates 6 fundamental data structures in action!

## 🎮 Game Features

### Core Gameplay
- Classic Flappy Bird mechanics with raylib graphics
- Smooth 60 FPS gameplay
- Sound effects and visual feedback
- Collision detection with pipes

### New Features (Data Structure Powered!)

1. **📹 Replay System** (Stack)
   - Press **R** after game over to watch your last run
   - Rewinds frame-by-frame in reverse order
   - Powered by Stack (LIFO - Last In First Out)

2. **⚡ Power-ups** (Priority Queue)
   - Press **P** during gameplay to use power-ups
   - **Shield**: Protects from one collision (Priority 3)
   - **Slow Motion**: Slows game for 5 seconds (Priority 2)
   - **Score Multiplier**: 2x score for 5 seconds (Priority 1)
   - Auto-uses highest priority power-up first

3. **📊 Statistics Screen** (Multiple DS)
   - Press **TAB** to view detailed stats
   - Score history, performance trends, achievements
   - Real-time data from all 6 data structures

4. **🏆 Achievement System** (Hash Map)
   - 6 achievements to unlock
   - Instant O(1) lookup via hash map
   - Displayed in stats screen

5. **📈 Performance Tracking** (Deque)
   - Tracks your last 10 scores
   - Shows trend (improving/declining/stable)
   - Sliding window algorithm

6. **🎯 Smart Pipe Generation** (Queue)
   - Pre-generates pipes for smooth gameplay
   - FIFO (First In First Out) ordering
   - No lag during pipe spawning

---

## 📚 Data Structures Explained

### 1. **Queue** - Pipe Generation
```cpp
PipeQueue pipeQueue;
pipeQueue.generatePipes(10);  // Pre-load 10 pipes
```

**Why?**
Pipes need to appear in the order they were generated. Queue ensures FIFO (First-In-First-Out) ordering.

**Real-world example**: Print queue - documents print in submission order.

**Time Complexity**:
- Enqueue: O(1)
- Dequeue: O(1)

---

### 2. **Stack** - Replay System
```cpp
ReplayStack replayStack;
replayStack.recordState(currentState);  // During gameplay
GameState oldState = replayStack.popState();  // During replay
```

**Why?**
To replay, we need to reverse time. Stack's LIFO (Last-In-First-Out) naturally provides this.

**Real-world example**: Browser back button - most recent page first.

**Time Complexity**:
- Push: O(1)
- Pop: O(1)

---

### 3. **Linked List** - Score History
```cpp
ScoreHistory scoreHistory;
scoreHistory.addScore(finalScore, timestamp);
vector<int> recent = scoreHistory.getRecentScores(5);
```

**Why?**
Scores are frequently added at the front. Linked lists excel at O(1) insertions without array reallocation.

**Real-world example**: Train cars - easy to add/remove cars at front.

**Time Complexity**:
- Add at front: O(1)
- Get recent N: O(N)
- Get average: O(K) where K = total scores

---

### 4. **Priority Queue** - Power-up Management
```cpp
PowerUpQueue powerUpQueue;
powerUpQueue.addPowerUp(SHIELD);  // Priority 3
powerUpQueue.addPowerUp(SLOW_MOTION);  // Priority 2
PowerUp best = powerUpQueue.useNext();  // Gets highest priority
```

**Why?**
We want to use the most valuable power-up first. Priority queue (max heap) always provides the highest priority element.

**Real-world example**: Emergency room triage - most critical patients first.

**Time Complexity**:
- Insert: O(log N)
- Extract max: O(log N)

**Priority Levels**:
1. Shield (3) - Prevents death
2. Slow Motion (2) - Tactical advantage
3. Score Multiplier (1) - Bonus points

---

### 5. **Hash Map** - Achievements
```cpp
AchievementSystem achievements;
achievements.checkAchievements(currentScore, pipeCount);
bool unlocked = achievements.isUnlocked("expert");  // O(1)!
```

**Why?**
Need instant lookup to check if achievements are unlocked. Hash map provides O(1) average-case lookup.

**Real-world example**: Dictionary - jump directly to a word instead of scanning every page.

**Time Complexity**:
- Lookup: O(1) average
- Insert: O(1) average

**Achievements**:
- First Point (1 point)
- Getting Started (5 points)
- Novice Flyer (10 points)
- Intermediate (20 points)
- Expert Flyer (50 points)
- Master of Flight (100 points)

---

### 6. **Deque** - Performance Tracker
```cpp
PerformanceTracker tracker;
tracker.addScore(score);  // Maintains sliding window of size 10
float avg = tracker.getRecentAverage();
string trend = tracker.getTrend();  // "Improving!", "Declining", "Stable"
```

**Why?**
Need to efficiently add new scores and remove old ones (sliding window). Deque provides O(1) operations at both ends.

**Real-world example**: Conveyor belt with fixed slots - new item pushes oldest off.

**Time Complexity**:
- Add to back: O(1)
- Remove from front: O(1)
- Get average: O(W) where W = window size (10)

**Sliding Window**:
```
[5, 3, 7, 12, 8, 6, 9, 4, 11, 10] <- size 10
Add 15 →
[3, 7, 12, 8, 6, 9, 4, 11, 10, 15] <- removed 5
```

---

## 🎯 Controls

| Key | Action |
|-----|--------|
| **SPACE** | Flap / Start game |
| **P** | Use power-up (during gameplay) |
| **R** | Replay last game (after game over) |
| **TAB** | View statistics screen |
| **C** | Continue / Restart (after game over) |
| **ESC** | Exit replay or stats |

---

## 🏗️ Project Structure

```
FlappyBird/Demo/
├── main.cpp                  # Main game loop with DS integration
├── data_structures.h         # DS class declarations
├── data_structures.cpp       # DS implementations
├── COMPLEXITY_ANALYSIS.md    # Detailed complexity analysis
├── README_DS.md              # This file
├── assets/
│   ├── images/              # Game sprites
│   ├── audio/               # Sound effects
│   └── fonts/               # Game font
└── Makefile                 # Build configuration
```

---

## 🔧 Building & Running

### Prerequisites
- C++ compiler (g++, clang, MSVC)
- Raylib library
- Make (optional)

### Compile
```bash
g++ -std=c++11 main.cpp data_structures.cpp -o flappy -lraylib -lpthread
```

### Run
```bash
./flappy
```

---

## 📖 Educational Value

### Learning Objectives

1. **Understand DS characteristics**
   - When to use each data structure
   - Time/space complexity trade-offs
   - Real-world applications

2. **See DSin action**
   - Not just theory - working implementations
   - Immediate visual feedback
   - Performance impact visible

3. **Compare alternatives**
   - Why Queue over Array for pipes?
   - Why Hash Map over Binary Search Tree for achievements?
   - See the "why" not just the "what"

### For Students

**Beginner Level**:
- Start with Queue (simplest concept)
- Play with power-ups to see Priority Queue in action
- Watch replay to understand Stack reversal

**Intermediate Level**:
- Read COMPLEXITY_ANALYSIS.md
- Modify power-up priorities and observe behavior
- Experiment with window sizes in Deque

**Advanced Level**:
- Implement additional DS (BST for sorted scores?)
- Add new features (undo last power-up with Stack?)
- Optimize memory usage further

---

## 🎓 Key Concepts Demonstrated

### 1. FIFO vs LIFO
- **Queue** (FIFO): Pipes appear in generation order
- **Stack** (LIFO): Replay reverses time

### 2. Average-case vs Worst-case
- **Hash Map**: O(1) average, O(N) worst-case with collisions
- Demonstrated with achievement lookups

### 3. Amortized Complexity
- **Deque**: Sometimes resizes (O(N)) but amortized O(1)
- Explained in COMPLEXITY_ANALYSIS.md

### 4. Space-Time Tradeoffs
- **Stack**: Limited to 600 frames to prevent memory explosion
- Pre-buffering pipes uses more memory for smoother gameplay

### 5. Sliding Window Algorithm
- **Deque**: Maintains recent scores without storing all history
- O(1) add/remove, O(W) statistics

---

## 🔬 Performance Metrics

### Memory Usage
- Queue: ~320 bytes (10 pipes)
- Stack: ~57 KB max (600 frames)
- Linked List: ~240 bytes (10 scores)
- Priority Queue: ~160 bytes (10 power-ups)
- Hash Map: ~640 bytes (6-20 achievements)
- Deque: ~80 bytes (10 scores)
- **Total: ~60 KB**

### Frame Overhead
- Recording state: ~100 μs per frame
- Checking achievements: ~5 μs per score
- Queue operations: ~1 μs
- **Total: 0.66% of 16.67ms frame budget** ✅

See `COMPLEXITY_ANALYSIS.md` for detailed breakdown.

---

## 🎯 Features Walkthrough

### Playing a Game

1. **Start**: Press SPACE to begin
2. **Use Power-up**: Press P (uses highest priority first)
3. **Game Over**: Hit a pipe or fall off screen
4. **View Stats**: Press TAB to see all DS data
5. **Replay**: Press R to watch your game in reverse
6. **Restart**: Press C to play again

### Stats Screen Breakdown

When you press TAB, you'll see:

```
=== DATA STRUCTURES STATS ===

LINKED LIST - Score History:
  Recent: 5 3 7 12 8
  Average: 7

DEQUE - Performance Window:
  Recent Avg: 8
  Best in Window: 12
  Trend: Improving!

HASH MAP - Achievements:
  First Point: [UNLOCKED]
  Getting Started: [LOCKED]
  ...

QUEUE - Pipe Buffer:
  Pipes Ready: 10

STACK - Replay Frames:
  Recorded: 245
```

---

## 💡 Implementation Highlights

### Smart Pipe Generation (Queue)
```cpp
// Pre-generate pipes for smooth gameplay
if (!pipeQueue.isEmpty()) {
    pipeData = pipeQueue.dequeue();
    pipeQueue.generatePipes(1);  // Maintain buffer
}
```

### Replay Recording (Stack)
```cpp
// Record every 2 frames to save memory
if (isRecording && game.frames % 2 == 0) {
    GameState state;
    state.birdPosition = flappy.position;
    state.birdVelocity = flappy.v;
    state.pipePositions = /* copy all pipe positions */;
    replayStack.recordState(state);
}
```

### Achievement Checking (Hash Map)
```cpp
// O(1) lookup for each achievement
if (!achievements["first_point"].unlocked && score >= 1) {
    achievements["first_point"].unlocked = true;
}
```

### Performance Tracking (Deque)
```cpp
// Sliding window - add new, remove old
recentScores.push_back(score);
if (recentScores.size() > 10) {
    recentScores.pop_front();  // O(1)
}
```

---

## 🤔 Discussion Questions

1. **Why not use an array for the replay system?**
   - Answer: Arrays require knowing size upfront. Stack grows dynamically and LIFO matches rewind behavior.

2. **Could we use a vector instead of a deque for performance tracking?**
   - Answer: Yes, but removing from front would be O(N). Deque provides O(1) at both ends.

3. **Why hash map for achievements and not a sorted tree?**
   - Answer: Don't need sorted order. Hash map provides O(1) vs O(log N) for lookups.

4. **What if we removed the stack size limit?**
   - Answer: Long games could use gigabytes of RAM. Limit ensures predictable memory usage.

5. **How would you optimize the replay system further?**
   - Ideas: Compress states, record delta changes only, use circular buffer

---

## 🚀 Extension Ideas

### Easy
- Add more achievements
- Change power-up priorities
- Modify window size for performance tracker

### Medium
- Implement binary search tree for sorted high scores
- Add graph data structure for pipe patterns
- Create persistent storage (save scores to file)

### Hard
- Implement delta compression for replay (store changes, not full states)
- Add network multiplayer with queue for network packets
- Create AI player using decision tree

---

## 📚 Additional Resources

### Data Structures
- [Big-O Cheat Sheet](https://www.bigocheatsheet.com/)
- [Visualgo - DS Visualizations](https://visualgo.net/)
- [GeeksforGeeks - DS Articles](https://www.geeksforgeeks.org/data-structures/)

### Raylib
- [Raylib Official](https://www.raylib.com/)
- [Raylib Cheatsheet](https://www.raylib.com/cheatsheet/cheatsheet.html)

### Game Development
- [Game Programming Patterns](https://gameprogrammingpatterns.com/)

---

## 🙏 Credits

- **Original Flappy Bird**: Dong Nguyen
- **Raylib**: Ramon Santamaria
- **Educational Refactoring**: Data Structures Implementation

---

## 📝 License

This project is for educational purposes.

---

## 🎉 Have Fun Learning!

This project proves that data structures aren't just abstract concepts - they power real applications! Each time you use a power-up, watch a replay, or check your stats, you're seeing computer science fundamentals in action.

**Happy Flapping! 🐦**
