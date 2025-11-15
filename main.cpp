#include "raylib.h"
#include "data_structures.h"
#include <iostream>
#include <stdlib.h>
#include <time.h>
#include <vector>
#include <string>
#include <sstream>

using namespace std;

// ============================================================================
// EDUCATIONAL FLAPPY BIRD - DATA STRUCTURES DEMONSTRATION
// This refactored version demonstrates 6 core data structures in action
// ============================================================================

// rect rect collision detection helper function
bool collides(float x1, float y1, float w1, float h1, float x2, float y2, float w2, float h2) {
	if (x1 + w1 >= x2 && x1 <= x2 + w2 && y1 + h1 >= y2 && y1 <= y2 + h2) {
		return true;
	}
	return false;
}

int main() {

	// create the window and set general settings. Plant the seeds
	InitWindow(1000, 600, "Floppy Bird - Data Structures Edition");
	SetTargetFPS(60);
	srand(time(0));
	InitAudioDevice();

	// all sounds will rest in this singleton struct
	struct Sounds {
		Sound ching;
		Sound hop;
		Sound dishk;
	} sounds;

	// load sounds
	sounds.ching = LoadSound("./assets/audio/score.wav");
	sounds.hop = LoadSound("./assets/audio/flap.wav");
	sounds.dishk = LoadSound("./assets/audio/crash.wav");

	// all textures remain in here. Flappy has 3 textures, which will repeadetly draw, creating the illusion of flying.
	struct Textures {
		Texture2D flappy[3];
		Texture2D pipe;
		Texture2D background;
		Texture2D gameover;
	} textures;

	// load textures
	textures.background = LoadTexture("./assets/images/background.png");
	textures.pipe = LoadTexture("./assets/images/pipe.png");
	textures.gameover = LoadTexture("./assets/images/gameover.png");
	textures.flappy[0] = LoadTexture("./assets/images/flappy1.png");
	textures.flappy[1] = LoadTexture("./assets/images/flappy2.png");
	textures.flappy[2] = LoadTexture("./assets/images/flappy3.png");

	// flappy singleton struct.
	// v = vertical speed
	// frame = which texture to print
	struct Flappy {
		double v = 0;
		int frame = 0;
		Vector2 position = {250, 300};
		Vector2 scale = {2, 2};
	} flappy;

	// pipe struct
	struct Pipe {
		Vector2 position;
		Vector2 scale;
		bool isUpper;
		bool scored = false;  // Track if this pipe pair has been scored
	};

	// resizable array of pipes
	vector<Pipe> pipes;

	// Game states
	enum GameState {
		LEVEL_SELECT,  // Choosing difficulty (initial state)
		WAITING,       // Ready to start
		PLAYING,       // Active gameplay
		PAUSED,        // Game paused
		GAME_OVER,     // Lost the game
		REPLAYING,     // Watching replay
		STATS          // Viewing statistics
	};

	// Level difficulties
	enum Level {
		EASY,
		HARD
	};

	// Level configuration
	struct LevelConfig {
		int gapSize;
		float gravity;
		float jumpForce;
		int pipeSpeed;
		int pipeSpawnInterval;
		string name;
		Color themeColor;
	};

	// game settings in singleton game struct
	// frames counts total frames passed since the beginning of time
	struct Game {
		int score = 0;
		int highscore = 0;
		int highscoreEasy = 0;
		int highscoreHard = 0;
		int frames = 0;
		int totalFrames = 0;
		GameState state = LEVEL_SELECT;  // Start at level select
		GameState previousState = LEVEL_SELECT;  // Track previous state
		Level currentLevel = EASY;
		Vector2 backgroundPos[3];
		Font font;
		bool shieldActive = false;
		float invincibilityTimer = 0;  // Invincibility frames after shield breaks
		float slowMotionTimer = 0;
		float scoreMultiplierTimer = 0;
		int currentMultiplier = 1;
	} game;

	// Level configurations
	LevelConfig levelEasy = {
		250,        // gapSize - very generous
		0.35f,      // gravity - lighter
		-6.5f,      // jumpForce - gentler
		2,          // pipeSpeed - slower
		180,        // pipeSpawnInterval - more time between pipes
		"EASY MODE",
		GREEN
	};

	LevelConfig levelHard = {
		180,        // gapSize - tighter gaps
		0.5f,       // gravity - heavier
		-8.5f,      // jumpForce - stronger (harder to control)
		4,          // pipeSpeed - faster
		120,        // pipeSpawnInterval - less time between pipes
		"HARD MODE",
		RED
	};

	// Get current level config
	auto getCurrentConfig = [&]() -> LevelConfig& {
		return (game.currentLevel == EASY) ? levelEasy : levelHard;
	};

	// ========================================================================
	// DATA STRUCTURE INSTANCES - Core of this demonstration
	// ========================================================================

	// 1. QUEUE: Pre-generate pipes for smoother gameplay
	PipeQueue pipeQueue;
	pipeQueue.generatePipes(10);  // Pre-load 10 pipes

	// 2. STACK: Record game states for replay feature
	ReplayStack replayStack;
	bool isRecording = false;

	// 3. LINKED LIST: Track score history across games
	ScoreHistory scoreHistory;

	// 4. PRIORITY QUEUE: Manage power-ups by priority
	PowerUpQueue powerUpQueue;
	vector<ActivePowerUp> activePowerUps;

	// 5. HASH MAP: Achievement system with O(1) lookup
	AchievementSystem achievements;

	// 6. DEQUE: Performance tracking with sliding window
	PerformanceTracker performanceTracker;

	// load font, set positions
	game.font = LoadFont("./assets/fonts/flappy.ttf");
	if (game.font.texture.id == 0) {
		// Font failed to load, use default font
		game.font = GetFontDefault();
	}
	game.backgroundPos[0] = {0, 0};
	game.backgroundPos[1] = {333, 0};
	game.backgroundPos[2] = {666, 0};

	// Add some initial power-ups for demonstration
	powerUpQueue.addPowerUp(SHIELD);
	powerUpQueue.addPowerUp(SLOW_MOTION);
	powerUpQueue.addPowerUp(SCORE_MULTIPLIER);

	// Helper function to reset game
	auto resetGame = [&]() {
		flappy.position = {250, 300};
		flappy.v = 0;
		flappy.frame = 0;
		game.score = 0;
		game.frames = 0;
		game.shieldActive = false;
		game.invincibilityTimer = 0;
		game.slowMotionTimer = 0;
		game.scoreMultiplierTimer = 0;
		game.currentMultiplier = 1;
		pipes.clear();
		replayStack.clear();
		activePowerUps.clear();

		// Refill power-ups
		powerUpQueue.clear();
		powerUpQueue.addPowerUp(SHIELD);
		powerUpQueue.addPowerUp(SLOW_MOTION);
		powerUpQueue.addPowerUp(SCORE_MULTIPLIER);
	};

	// main loop
	while (!WindowShouldClose()) {

		// ====================================================================
		// STATE: REPLAY MODE
		// ====================================================================
		if (game.state == REPLAYING) {
			if (replayStack.canReplay()) {
				ReplayGameState state = replayStack.popState();
				flappy.position = state.birdPosition;
				flappy.v = state.birdVelocity;
				game.score = state.score;

				// Restore pipe positions - rebuild pipes array to match recorded state
				// Clear existing pipes and reconstruct from recorded positions
				pipes.clear();
				for (size_t i = 0; i < state.pipePositions.size(); i += 2) {
					// Each pair has lower pipe then upper pipe
					if (i + 1 < state.pipePositions.size()) {
						// Lower pipe
						Pipe pipeL;
						pipeL.position = state.pipePositions[i];
						pipeL.scale = {2, 2};
						pipeL.isUpper = false;
						pipeL.scored = false;

						// Upper pipe
						Pipe pipeU;
						pipeU.position = state.pipePositions[i + 1];
						pipeU.scale = {2, -2};
						pipeU.isUpper = true;
						pipeU.scored = false;

						pipes.push_back(pipeL);
						pipes.push_back(pipeU);
					}
				}
			} else {
				// Replay finished, go back to game over
				game.state = GAME_OVER;
			}

			// Exit replay
			if (IsKeyPressed(KEY_ESCAPE) || IsKeyPressed(KEY_R)) {
				game.state = GAME_OVER;
				replayStack.clear();
			}
		}

		// ====================================================================
		// STATE: LEVEL SELECT
		// ====================================================================
		else if (game.state == LEVEL_SELECT) {
			// Select Easy
			if (IsKeyPressed(KEY_ONE) || IsKeyPressed(KEY_E)) {
				game.currentLevel = EASY;
				resetGame();
				game.state = WAITING;
			}
			// Select Hard
			else if (IsKeyPressed(KEY_TWO) || IsKeyPressed(KEY_H)) {
				game.currentLevel = HARD;
				resetGame();
				game.state = WAITING;
			}
			// View Stats
			else if (IsKeyPressed(KEY_TAB)) {
				game.previousState = LEVEL_SELECT;
				game.state = STATS;
			}
		}

		// ====================================================================
		// STATE: STATS SCREEN
		// ====================================================================
		else if (game.state == STATS) {
			// Return to previous state
			if (IsKeyPressed(KEY_TAB) || IsKeyPressed(KEY_ESCAPE)) {
				game.state = game.previousState;
			}
		}

		// ====================================================================
		// STATE: WAITING & PLAYING (Active Gameplay)
		// ====================================================================
		else if (game.state == WAITING || game.state == PLAYING) {

			// update flappy
			float fx = flappy.position.x;
			float fy = flappy.position.y;
			float fw = 34 * flappy.scale.x;
			float fh = 24 * flappy.scale.y;

			// flap the wings animation
			if (game.frames % 6 == 0) {
				flappy.frame += 1;
			}
			if (flappy.frame == 3) {
				flappy.frame = 0;
			}

			// Apply slow motion effect
			float gameSpeed = 1.0f;
			if (game.slowMotionTimer > 0) {
				gameSpeed = 0.5f;
				game.slowMotionTimer -= GetFrameTime();
			}

			// move flappy (only when playing)
			if (game.state == PLAYING) {
				LevelConfig& config = getCurrentConfig();
				flappy.position.y += flappy.v * gameSpeed;
				flappy.v += config.gravity * gameSpeed;

				// STACK: Record state for replay every 2 frames
				if (isRecording && game.frames % 2 == 0) {
					ReplayGameState state;
					state.birdPosition = flappy.position;
					state.birdVelocity = flappy.v;
					state.frame = game.frames;
					state.score = game.score;

					// Record pipe positions
					for (auto& pipe : pipes) {
						state.pipePositions.push_back(pipe.position);
					}

					replayStack.recordState(state);
				}

				// Boundary checks
				if (fy < 0) {
					flappy.position.y = 0;
					flappy.v = 0;
				} else if (fy > 600) {
					// Hit bottom - game over
					flappy.v = 0;
					if (!game.shieldActive) {
						game.state = GAME_OVER;
						PlaySound(sounds.dishk);

						// Update high scores
						if (game.currentLevel == EASY && game.score > game.highscoreEasy) {
							game.highscoreEasy = game.score;
						} else if (game.currentLevel == HARD && game.score > game.highscoreHard) {
							game.highscoreHard = game.score;
						}

						// LINKED LIST: Add score to history
						scoreHistory.addScore(game.score, game.totalFrames);

						// DEQUE: Track performance
						performanceTracker.addScore(game.score);

						isRecording = false;
					} else {
						// Shield absorbed the hit - give invincibility and bounce bird up
						game.shieldActive = false;
						game.invincibilityTimer = 1.0f;  // 1 second of invincibility
						flappy.position.y = 300;  // Move bird to safe position
						flappy.v = -7;  // Strong upward bounce
						PlaySound(sounds.hop);  // Play bounce sound
					}
				}
			}

			// Update timers
			if (game.invincibilityTimer > 0) {
				game.invincibilityTimer -= GetFrameTime();
			}

			if (game.scoreMultiplierTimer > 0) {
				game.scoreMultiplierTimer -= GetFrameTime();
				game.currentMultiplier = 2;
			} else {
				game.currentMultiplier = 1;
			}

			// count the score (only when playing)
			// Use range check instead of exact equality to work with all pipe speeds
			if (game.state == PLAYING) {
				LevelConfig& config = getCurrentConfig();
				float birdX = flappy.position.x;

				for (vector<Pipe>::iterator itr = pipes.begin(); itr != pipes.end(); itr++) {
					// Check if pipe just passed the bird (within speed range) and hasn't been scored yet
					if (!(*itr).scored &&
						(*itr).position.x + 52 * (*itr).scale.x < birdX &&
						(*itr).position.x + 52 * (*itr).scale.x + config.pipeSpeed >= birdX) {

						// Only count score once per pipe pair (only score the lower pipe)
						if (!(*itr).isUpper) {
							game.score += game.currentMultiplier;
							PlaySound(sounds.ching);

							// HASH MAP: Check achievements
							achievements.checkAchievements(game.score, pipes.size() / 2);
						}

						// Mark this pipe as scored
						(*itr).scored = true;
					}
				}
			}

			// QUEUE: Generate pipes using pre-generated queue
			LevelConfig& config = getCurrentConfig();
			if (game.state == PLAYING && game.frames % config.pipeSpawnInterval == 0) {
				PipeData pipeData;

				if (!pipeQueue.isEmpty()) {
					pipeData = pipeQueue.dequeue();
					// Override gap size with level config
					pipeData.gapSize = config.gapSize;
					// Generate new pipe for queue to maintain buffer
					pipeQueue.generatePipes(1);
				} else {
					// Fallback if queue is empty
					pipeData.yPosition = rand() % 275 + 75;
					pipeData.gapSize = config.gapSize;
				}

				// lower pipe
				Pipe pipeL;
				pipeL.position = {1000, pipeData.yPosition + pipeData.gapSize};
				pipeL.scale = {2, 2};
				pipeL.isUpper = false;

				// upper pipe
				Pipe pipeU;
				pipeU.position = {1000, pipeData.yPosition};
				pipeU.scale = {2, -2};
				pipeU.isUpper = true;

				// push to the array
				pipes.push_back(pipeL);
				pipes.push_back(pipeU);
			}

			// move pipes (only when playing)
			if (game.state == PLAYING) {
				LevelConfig& config = getCurrentConfig();
				for (vector<Pipe>::iterator itr = pipes.begin(); itr != pipes.end(); itr++) {
					(*itr).position.x -= config.pipeSpeed * gameSpeed;
				}
			}

			// remove pipes if offscreen
			if (game.frames % 100 == 0) {
				vector<Pipe>::iterator startitr = pipes.begin();
				vector<Pipe>::iterator enditr = pipes.begin();

				for (; enditr != pipes.end(); enditr++) {
					if ((*enditr).position.x > -104) {
						break;
					}
				}

				pipes.erase(startitr, enditr);
			}

			// collision detection (only when playing)
			if (game.state == PLAYING) {
				for (vector<Pipe>::iterator itr = pipes.begin(); itr != pipes.end(); itr++) {

					float px, py, pw, ph;

					if ((*itr).scale.y > 0) {
						px = (*itr).position.x;
						py = (*itr).position.y;
						pw = 52 * (*itr).scale.x;
						ph = 320 * (*itr).scale.y;
					} else {
						pw = 52 * (*itr).scale.x;
						ph = -320 * (*itr).scale.y;
						px = (*itr).position.x;
						py = (*itr).position.y - ph;
					}

					if (collides(fx, fy, fw, fh, px, py, pw, ph)) {
						// Check if player has shield or invincibility
						if (game.shieldActive) {
							// Shield protects from collision - activate invincibility
							game.shieldActive = false;
							game.invincibilityTimer = 1.0f;  // 1 second of invincibility
							flappy.position.y = 300;  // Move bird to safe position
							flappy.v = -7;  // Strong upward bounce
							PlaySound(sounds.hop);  // Play bounce sound
						} else if (game.invincibilityTimer <= 0) {
							// No protection - game over
							game.state = GAME_OVER;
							PlaySound(sounds.dishk);

							// Update high scores
							if (game.currentLevel == EASY && game.score > game.highscoreEasy) {
								game.highscoreEasy = game.score;
							} else if (game.currentLevel == HARD && game.score > game.highscoreHard) {
								game.highscoreHard = game.score;
							}

							// LINKED LIST: Add final score
							scoreHistory.addScore(game.score, game.totalFrames);

							// DEQUE: Track in performance window
							performanceTracker.addScore(game.score);

							isRecording = false;
						}
						// If invincibilityTimer > 0, ignore collision (invincible)
					}
				}
			}
		}

		// ====================================================================
		// INPUT HANDLING
		// ====================================================================

		// SPACE: Start game or flap
		if (IsKeyPressed(KEY_SPACE)) {
			if (game.state == WAITING) {
				// Start the game
				game.state = PLAYING;
				isRecording = true;
				replayStack.clear();
			} else if (game.state == PLAYING) {
				// Flap
				LevelConfig& config = getCurrentConfig();
				flappy.v = config.jumpForce;
				PlaySound(sounds.hop);
			}
		}

		// P: Use power-up (only during gameplay)
		if (IsKeyPressed(KEY_P) && game.state == PLAYING) {
			if (powerUpQueue.haspowerUps()) {
				PowerUp powerUp = powerUpQueue.useNext();

				switch (powerUp.type) {
					case SHIELD:
						game.shieldActive = true;
						break;
					case SLOW_MOTION:
						game.slowMotionTimer = powerUp.duration;
						activePowerUps.push_back(ActivePowerUp(powerUp.type, powerUp.duration));
						break;
					case SCORE_MULTIPLIER:
						game.scoreMultiplierTimer = powerUp.duration;
						activePowerUps.push_back(ActivePowerUp(powerUp.type, powerUp.duration));
						break;
				}
			}
		}

		// R: Start replay (from game over screen)
		if (IsKeyPressed(KEY_R) && game.state == GAME_OVER) {
			if (replayStack.canReplay()) {
				game.state = REPLAYING;
			}
		}

		// TAB: Toggle stats (from waiting or game over)
		if (IsKeyPressed(KEY_TAB) && (game.state == WAITING || game.state == GAME_OVER)) {
			game.previousState = game.state;
			game.state = STATS;
		}

		// L: Back to level select (from waiting or game over)
		if (IsKeyPressed(KEY_L) && (game.state == WAITING || game.state == GAME_OVER)) {
			game.state = LEVEL_SELECT;
		}

		// C: Restart game (from game over screen)
		if (IsKeyPressed(KEY_C) && game.state == GAME_OVER) {
			resetGame();
			game.state = WAITING;
		}

		// ====================================================================
		// RENDERING
		// ====================================================================

		BeginDrawing();
		ClearBackground(RAYWHITE);

		// draw backgrounds
		DrawTextureEx(textures.background, game.backgroundPos[0], 0, 1.15625f, WHITE);
		DrawTextureEx(textures.background, game.backgroundPos[1], 0, 1.15625f, WHITE);
		DrawTextureEx(textures.background, game.backgroundPos[2], 0, 1.15625f, WHITE);

		// ====================================================================
		// LEVEL SELECT SCREEN
		// ====================================================================
		if (game.state == LEVEL_SELECT) {
			DrawRectangle(0, 0, 1000, 600, Fade(BLACK, 0.7f));

			DrawText("SELECT DIFFICULTY", 250, 100, 50, GOLD);

			// Easy mode option
			Color easyColor = (game.currentLevel == EASY) ? GREEN : DARKGREEN;
			DrawRectangle(200, 250, 250, 100, easyColor);
			DrawRectangleLinesEx({200, 250, 250, 100}, 3, GREEN);
			DrawText("EASY", 260, 270, 40, WHITE);
			DrawText("Press 1 or E", 215, 310, 20, LIGHTGRAY);

			// Hard mode option
			Color hardColor = (game.currentLevel == HARD) ? RED : MAROON;
			DrawRectangle(550, 250, 250, 100, hardColor);
			DrawRectangleLinesEx({550, 250, 250, 100}, 3, RED);
			DrawText("HARD", 600, 270, 40, WHITE);
			DrawText("Press 2 or H", 565, 310, 20, LIGHTGRAY);

			// Level descriptions
			DrawText("Easy: Bigger gaps, slower pipes", 150, 400, 20, GREEN);
			DrawText("Hard: Tight gaps, faster pipes", 500, 400, 20, RED);

			// High scores
			string easyHS = "Easy Best: " + to_string(game.highscoreEasy);
			string hardHS = "Hard Best: " + to_string(game.highscoreHard);
			DrawText(easyHS.c_str(), 225, 480, 22, YELLOW);
			DrawText(hardHS.c_str(), 575, 480, 22, YELLOW);

			DrawText("Press TAB for Stats", 350, 550, 20, SKYBLUE);
		}
		
		// Only draw game elements if not in stats mode or level select
		if (game.state != STATS && game.state != LEVEL_SELECT) {
			// draw flappy (with flashing effect if invincible)
			Texture2D currentFlappyTexture = textures.flappy[flappy.frame];
			Rectangle sourceRec = {0, 0, (float)currentFlappyTexture.width, (float)currentFlappyTexture.height};
			Rectangle destRec = {flappy.position.x, flappy.position.y,
								 currentFlappyTexture.width * flappy.scale.x,
								 currentFlappyTexture.height * flappy.scale.y};

			// Flash the bird during invincibility (blink every 0.1 seconds)
			if (game.invincibilityTimer > 0) {
				int flashFrame = (int)(game.invincibilityTimer * 10);
				if (flashFrame % 2 == 0) {
					DrawTexturePro(currentFlappyTexture, sourceRec, destRec, {0, 0}, 0, WHITE);
				}
				// Draw invincibility aura
				DrawCircleLines(flappy.position.x + 34, flappy.position.y + 24, 45, YELLOW);
				DrawCircleLines(flappy.position.x + 34, flappy.position.y + 24, 47, GOLD);
			} else {
				DrawTexturePro(currentFlappyTexture, sourceRec, destRec, {0, 0}, 0, WHITE);
			}

			// Draw shield effect
			if (game.shieldActive) {
				DrawCircleLines(flappy.position.x + 34, flappy.position.y + 24, 40, SKYBLUE);
				DrawCircleLines(flappy.position.x + 34, flappy.position.y + 24, 42, BLUE);
			}

			// draw pipes
			for (vector<Pipe>::iterator itr = pipes.begin(); itr != pipes.end(); itr++) {
				float pipeWidth = textures.pipe.width * (*itr).scale.x;

				if ((*itr).isUpper) {
					// upper pipe (flipped vertically)
					float pipeHeight = 320 * 2;
					Rectangle pipeSource = {0, 0, (float)textures.pipe.width, -(float)textures.pipe.height};
					Rectangle pipeDest = {(*itr).position.x, (*itr).position.y - pipeHeight,
										 pipeWidth, pipeHeight};
					DrawTexturePro(textures.pipe, pipeSource, pipeDest, {0, 0}, 0, WHITE);
				} else {
					// lower pipe
					float pipeHeight = 320 * 2;
					Rectangle pipeSource = {0, 0, (float)textures.pipe.width, (float)textures.pipe.height};
					Rectangle pipeDest = {(*itr).position.x, (*itr).position.y,
										 pipeWidth, pipeHeight};
					DrawTexturePro(textures.pipe, pipeSource, pipeDest, {0, 0}, 0, WHITE);
				}
			}

			// draw scores
			string scoreStr = to_string(game.score);
			if (game.currentMultiplier > 1) {
				scoreStr += " x" + to_string(game.currentMultiplier);
			}

			// Show level-specific high score
			LevelConfig& config = getCurrentConfig();
			int levelHighscore = (game.currentLevel == EASY) ? game.highscoreEasy : game.highscoreHard;
			string highscoreStr = "HI " + to_string(levelHighscore);

			DrawTextEx(game.font, scoreStr.c_str(), {30, 0}, 75, 2, WHITE);
			DrawTextEx(game.font, highscoreStr.c_str(), {30, 80}, 20, 2, WHITE);

			// Show current level indicator
			DrawText(config.name.c_str(), 800, 20, 25, config.themeColor);

			// Draw power-up count
			string powerUpStr = "PowerUps: " + to_string(powerUpQueue.count()) + " (P)";
			DrawText(powerUpStr.c_str(), 30, 550, 20, YELLOW);

			// Draw active power-up timers
			int yOffset = 450;

			// Show invincibility timer if active
			if (game.invincibilityTimer > 0) {
				string invincText = "INVINCIBLE: " + to_string((int)game.invincibilityTimer + 1) + "s";
				DrawText(invincText.c_str(), 700, yOffset, 20, YELLOW);
				yOffset += 25;
			}

			for (auto& active : activePowerUps) {
				if (active.timeRemaining > 0) {
					string timerText;
					switch (active.type) {
						case SLOW_MOTION:
							timerText = "SLOW: " + to_string((int)game.slowMotionTimer) + "s";
							break;
						case SCORE_MULTIPLIER:
							timerText = "2X SCORE: " + to_string((int)game.scoreMultiplierTimer) + "s";
							break;
						default:
							break;
					}
					if (!timerText.empty()) {
						DrawText(timerText.c_str(), 700, yOffset, 20, GOLD);
						yOffset += 25;
					}
				}
			}

			// Replay indicator
			if (game.state == REPLAYING) {
				DrawText("<<< REPLAY >>>", 400, 50, 30, RED);
			}

			// Waiting screen instructions
			if (game.state == WAITING) {
				DrawRectangle(200, 200, 600, 200, Fade(BLACK, 0.8f));
				DrawRectangleLinesEx({200, 200, 600, 200}, 3, GOLD);

				DrawText("READY TO PLAY", 330, 220, 35, GOLD);
				DrawText("SPACE - Jump/Fly", 320, 270, 25, WHITE);
				DrawText("P - Use PowerUp", 340, 310, 25, YELLOW);
				DrawText("TAB - View Stats", 340, 350, 20, SKYBLUE);
			}

			// gameover screen
			if (game.state == GAME_OVER) {
				// Draw game over image centered
				float gameoverWidth = textures.gameover.width * 2.0f;
				float gameoverHeight = textures.gameover.height * 2.0f;
				float gameoverX = (1000 - gameoverWidth) / 2;
				float gameoverY = 125;

				Rectangle gameoverSource = {0, 0, (float)textures.gameover.width, (float)textures.gameover.height};
				Rectangle gameoverDest = {gameoverX, gameoverY, gameoverWidth, gameoverHeight};
				DrawTexturePro(textures.gameover, gameoverSource, gameoverDest, {0, 0}, 0, WHITE);

				// Instructions
				DrawText("Press C to continue", 350, 250, 30, WHITE);
				DrawText("Press R to replay", 370, 290, 25, YELLOW);
				DrawText("Press TAB for stats", 350, 330, 25, SKYBLUE);
				DrawText("Press L for level select", 320, 370, 25, ORANGE);
			}
		}

		// ====================================================================
		// STATS SCREEN - Display all data structure information
		// ====================================================================
		if (game.state == STATS) {
			DrawRectangle(0, 0, 1000, 600, Fade(BLACK, 0.8f));

			DrawText("=== DATA STRUCTURES STATS ===", 250, 30, 30, GOLD);

			int y = 80;

			// LINKED LIST: Score History
			DrawText("LINKED LIST - Score History:", 50, y, 20, SKYBLUE);
			y += 25;
			vector<int> recentScores = scoreHistory.getRecentScores(5);
			string scoresText = "Recent: ";
			for (int score : recentScores) {
				scoresText += to_string(score) + " ";
			}
			DrawText(scoresText.c_str(), 70, y, 18, WHITE);
			y += 25;
			string avgText = "Average: " + to_string((int)scoreHistory.getAverage());
			DrawText(avgText.c_str(), 70, y, 18, WHITE);
			y += 40;

			// DEQUE: Performance Tracker
			DrawText("DEQUE - Performance Window:", 50, y, 20, LIME);
			y += 25;
			string perfAvg = "Recent Avg: " + to_string((int)performanceTracker.getRecentAverage());
			DrawText(perfAvg.c_str(), 70, y, 18, WHITE);
			y += 25;
			string perfBest = "Best in Window: " + to_string(performanceTracker.getBestInWindow());
			DrawText(perfBest.c_str(), 70, y, 18, WHITE);
			y += 25;
			string trend = "Trend: " + performanceTracker.getTrend();
			DrawText(trend.c_str(), 70, y, 18, WHITE);
			y += 40;

			// HASH MAP: Achievements
			DrawText("HASH MAP - Achievements:", 50, y, 20, ORANGE);
			y += 25;
			vector<Achievement> allAchievements = achievements.getAllAchievements();
			for (const auto& achievement : allAchievements) {
				string achText = achievement.name + ": ";
				achText += achievement.unlocked ? "[UNLOCKED]" : "[LOCKED]";
				Color achColor = achievement.unlocked ? GREEN : GRAY;
				DrawText(achText.c_str(), 70, y, 16, achColor);
				y += 20;
			}
			y += 20;

			// QUEUE: Pipe Queue Status
			DrawText("QUEUE - Pipe Buffer:", 50, y, 20, PURPLE);
			y += 25;
			string queueSize = "Pipes Ready: " + to_string(pipeQueue.size());
			DrawText(queueSize.c_str(), 70, y, 18, WHITE);
			y += 40;

			// STACK: Replay Info
			DrawText("STACK - Replay Frames:", 50, y, 20, RED);
			y += 25;
			string stackFrames = "Recorded: " + to_string(replayStack.getFrameCount());
			DrawText(stackFrames.c_str(), 70, y, 18, WHITE);

			DrawText("Press TAB or ESC to return", 300, 560, 20, YELLOW);
		}

		EndDrawing();

		// Update frame counters
		if (game.state != REPLAYING && game.state != STATS) {
			game.frames++;
		}
		game.totalFrames++;
	}

	// cleanup
	UnloadTexture(textures.background);
	UnloadTexture(textures.pipe);
	UnloadTexture(textures.gameover);
	UnloadTexture(textures.flappy[0]);
	UnloadTexture(textures.flappy[1]);
	UnloadTexture(textures.flappy[2]);
	UnloadSound(sounds.ching);
	UnloadSound(sounds.hop);
	UnloadSound(sounds.dishk);
	if (game.font.texture.id != GetFontDefault().texture.id) {
		UnloadFont(game.font);
	}
	CloseAudioDevice();
	CloseWindow();

	return 0;
}
