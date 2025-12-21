/*
 * Timber!!! Enhanced - A C++/SFML arcade game
 * Copyright (C) 2025 Leandro Ferreira <leandro.ff7v2@gmail.com>
 *
 * This program is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation; the version 2 of the License.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program; if not, write to the Free Software Foundation, Inc.,
 * 51 Franklin Street, Fifth Floor, Boston, MA 02110-1301 USA.
 * Or see <https://www.gnu.org/licenses/old-licenses/gpl-2.0.txt>.
 */


#include <SFML/Graphics.hpp>
#include <SFML/Graphics/Rect.hpp>
#include <SFML/Graphics/RectangleShape.hpp>
#include <SFML/System/Time.hpp>
#include <SFML/Window.hpp>
#include <SFML/Window/Keyboard.hpp>
#include <SFML/Audio.hpp>
#include <SFML/Window/Window.hpp>
#include <SFML/Window/WindowEnums.hpp>
#include <string>
#include <vector>
#include <random> // std::mt19937 aka Mersenne Twister


// Stuff for the Branches
const int NUM_BRANCHES = 4;
enum class side {LEFT, RIGHT, NONE};
side branchPositions[NUM_BRANCHES];
void updateBranches(int seed);

// Random machinery, Mersenne and seed from random_device
std::mt19937 rng(std::random_device{}());

int main() {
    // Setting up the window and resolution
    sf::VideoMode vm({1920, 1080});
    sf::RenderWindow window(vm, "Timber", sf::Style::Default, sf::State::Fullscreen);
    window.setFramerateLimit(70u);

    // Background image
    sf::Texture backgroundTexture("graphics/background.png");
    sf::Sprite backgroundSprite(backgroundTexture);
    backgroundSprite.setPosition({0, 0});

    // Tree -- tree[0] as the main and the others for decoration
    const int NUM_TREES = 4;

    sf::Texture treeTexture("graphics/tree.png");
    std::vector<sf::Sprite> trees {NUM_TREES, sf::Sprite(treeTexture)};

    sf::FloatRect treeRect = trees[0].getLocalBounds();
    for (int i {0}; i < NUM_TREES; ++i) {
        trees[i].setOrigin({treeRect.position.x + treeRect.size.x / 2.0f, 0});
    }

    trees[1].setScale({0.5f, 1.0f});
    trees[2].setScale({0.3f, 1.0f});
    trees[3].setScale({-0.4f, 1.0f});
    trees[1].setPosition({300.0f, -200.0f});
    trees[2].setPosition({1500.0f, -250.0f});
    trees[3].setPosition({1700.0f, -100.0f});

    const float TREE_POSITION_X = (1920 / 2.0f);
    trees[0].setPosition({TREE_POSITION_X, -50.0f});
    trees[0].setScale({0.6f, 1.0f});

    // Log
    sf::Texture logTexture("graphics/log.png");
    sf::Sprite logSprite(logTexture);

    logSprite.setScale({.6f, 1.0f});
    logSprite.setOrigin(trees[0].getOrigin());

    sf::Vector2 LOG_INIT_POSITION = {969.0f, 840.0f}; // log's x0 and y0
    logSprite.setPosition(LOG_INIT_POSITION);

    sf::Vector2 LOG_POSITION = {0.0f, 0.0f}; // current log's x and y
    sf::Vector2 LOG_INIT_SPEED = {1000.0f, 4000.0f};

    bool logActive = false;
    float logDeltaT = 0.0f;

    // Player
    sf::Texture playerTexture("graphics/player.png");
    sf::Sprite playerSprite(playerTexture);

    sf::IntRect playerRect({0, 0}, {285, 492});
    playerSprite.setTextureRect(playerRect);

    sf::Vector2f PLAYER_SCALE_RIGHT = {-.6f, .6f};
    sf::Vector2f PLAYER_SCALE_LEFT = {.6f, .6f};
    playerSprite.setScale(PLAYER_SCALE_LEFT);

    side playerSide = side::LEFT;

    const float PLAYER_POSITION_X_LEFT = (1920 / 2.0f) - 310.0f;
    const float PLAYER_POSITION_X_RIGHT = (1920 / 2.0f) + 310.0f;
    const float PLAYER_POSITION_Y = 670;
    playerSprite.setPosition({PLAYER_POSITION_X_LEFT, PLAYER_POSITION_Y});

    // Axe - player character hitting the tree with axe swing
    sf::IntRect axeRect({285, 0}, {384, 492});
    sf::Sprite axeSprite(playerTexture);

    axeSprite.setTextureRect(axeRect);
    axeSprite.setScale(PLAYER_SCALE_LEFT);

    const float AXE_POSITION_LEFT = PLAYER_POSITION_X_LEFT + 32.0f;
    const float AXE_POSITION_RIGHT = PLAYER_POSITION_X_RIGHT - 32.0f;
    axeSprite.setPosition({0, -2000});

    // Grass (to cover the bottom of the trees)
    sf::Texture grassTexture("graphics/grass.png");
    std::vector<sf::Sprite> grass {NUM_TREES, sf::Sprite(grassTexture)};
    sf::FloatRect grassRect = grass[0].getLocalBounds();

    for (int i {0}; i < NUM_TREES; ++i) {
        grass[i].setScale({0.7f, 0.7f});
        grass[i].setOrigin({grassRect.position.x +
            grassRect.size.x / 2.0f, 0});
        grass[i].setPosition({trees[i].getPosition().x, 950 +
            trees[i].getPosition().y});
    }

    // Gravestone
    sf::Texture ripTexture("graphics/rip.png");
    sf::Sprite ripSprite(ripTexture);

    ripSprite.setScale({.7f, .7f});
    ripSprite.setPosition({0, -2000});

    // Bee, 300x100 texture, 3 frames total
    sf::Texture beeTexture("graphics/flying_bee.png");
    sf::Sprite beeSprite(beeTexture);

    sf::IntRect beeFrame1({0, 0}, {100, 100});
    sf::IntRect beeFrame2({100, 0}, {100, 100});
    sf::IntRect beeFrame3({200, 0}, {100, 100});
    std::vector<sf::IntRect> beeFrames = {beeFrame1, beeFrame2, beeFrame3};

    beeSprite.setTextureRect(beeFrame1);
    beeSprite.setPosition({0, -2000});

    bool beeActive = false;
    int beeFrame = 0;
    int beeDir = 1; // 1 or -1 -> left or right direction

    sf::Clock beeBuzzClock;
    sf::Clock beeDirClock;
    sf::Clock beeAnimClock;
    int beeFrameDir = 1; // 1 or -1, used to reverse direction of the loop

    // clouds & fog
    sf::Texture cloudTexture("graphics/cloud.png");
    sf::Sprite cloudSprite1(cloudTexture);
    cloudSprite1.setPosition({0, 0});
    cloudSprite1.setScale({2.0f, 1.0f});
    bool cloud1Active = false;
    float cloud1Speed = 0.0f;

    sf::Sprite cloudSprite2(cloudTexture);
    cloudSprite2.setScale({3.0f, 1.0f});
    cloudSprite2.setPosition({0, 70});
    bool cloud2Active = false;
    float cloud2Speed = 0.0f;

    sf::Sprite fogSprite(cloudTexture);
    fogSprite.setPosition({0, 500});
    fogSprite.setScale({4.0f, 1.0f});
    bool fogActive = false;
    float fogSpeed = 0.0f;

    // Branches
    sf::Texture branchTexture("graphics/branch.png");
    std::vector<sf::Sprite> branches(NUM_BRANCHES, sf::Sprite(branchTexture));

    for (int i = 0; i < NUM_BRANCHES; ++i) {
        branches[i].setScale({.8f, .8f});
        branches[i].setPosition({-2000, -2000});
    }

    const float BRANCH_POSITION_LEFT = TREE_POSITION_X - 100.0f;
    const float BRANCH_POSITION_RIGHT = TREE_POSITION_X + 100.0f;

    // SFML framerate solution - clock object
    sf::Clock clock;

    // Time bar & fake bar - to prevent it growing too big
    sf::RectangleShape timebar;
    float timebarStartWidth = 400.0f;
    float timebarHeight = 40.0f;

    timebar.setSize({timebarStartWidth, timebarHeight});
    timebar.setFillColor(sf::Color::Green);
    timebar.setPosition({(1920 / 2.0f) - (timebarStartWidth / 2.0f), 980});

    sf::RectangleShape fakeBar;

    fakeBar.setSize({timebarStartWidth, timebarHeight});
    fakeBar.setFillColor(sf::Color::Green);
    fakeBar.setPosition({timebar.getPosition()});

    sf::Time gameTimeTotal;

    float timeRemaining = 6.0f;
    float timebarWidthPerSecond = timebarStartWidth / timeRemaining;

    // Track whether the game is running
    bool paused = true;

    // HUD - message & score
    sf::Font font("fonts/troubleside.ttf");
    sf::Text messageText(font, "Press Enter to Start.");

    messageText.setCharacterSize(75);
    messageText.setFillColor(sf::Color::White);

    sf::FloatRect textRect = messageText.getLocalBounds();

    messageText.setOrigin(textRect.position + textRect.size / 2.0f); // vector2
    messageText.setPosition({1920 / 2.0f, 1080 / 2.0f});

    int score = 0;

    std::string scoreMessage = "Score = " + std::to_string(score);
    sf::Text scoreText(font, scoreMessage);

    scoreText.setCharacterSize(60);
    scoreText.setFillColor(sf::Color::White);
    scoreText.setPosition({20, 20});

    // Background frame for score
    sf::Texture frameTexture("graphics/frame.png");
    sf::Sprite frame(frameTexture);
    frame.setPosition({10, 10});
    frame.setScale({1.05f, .75f});

    // Input control
    bool acceptInput = false;


    // SOUND
    sf::SoundBuffer screamBuffer("sound/scream.wav");
    sf::Sound scream(screamBuffer);

    sf::SoundBuffer chopBuffer("sound/chop.wav");
    sf::Sound chop(chopBuffer);

    chop.setVolume(80.0f);

    sf::SoundBuffer wilhelmBuffer("sound/WilhelmScream.wav");
    sf::Sound wilhelm(wilhelmBuffer);

    sf::SoundBuffer backgroundBuffer("sound/nostalgic.wav");
    sf::Sound background(backgroundBuffer);

    background.setVolume(70.0f);

    sf::SoundBuffer buzzBuffer("sound/bee.wav");
    sf::Sound buzz(buzzBuffer);

    sf::SoundBuffer gameoverBuffer("sound/gameover.wav");
    sf::Sound gameover(gameoverBuffer);
    gameover.setVolume(70);

    // Random distributions for the bee
    std::uniform_int_distribution<> beeChanceDist(0, 5);
    std::uniform_real_distribution<> beeSpeedDist(200.0f, 400.0f);
    std::uniform_real_distribution<> beeHeightDist(500.0f, 900.0f);

    float beeSpeed = beeSpeedDist(rng);
    float beeHeight = beeHeightDist(rng);

    // Random distribution to play WilhelmScream
    std::uniform_int_distribution<> wilhelmChanceDist(0, 5);

    // Random for clouds 1 & 2
    std::uniform_real_distribution<> cloud1SpeedDist(0.0f, 100.0f);
    std::uniform_real_distribution<> cloud1HeightDist(0.0f, 30.0f);

    std::uniform_int_distribution<> cloud2SpeedDist(0.0f, 100.0f);
    std::uniform_int_distribution<> cloud2HeightDist(0.0f, 100.0f);

    while(window.isOpen()) {
        /*
         * ****************************************
         * Handle the player input
         * ****************************************
         */

        while (std::optional event = window.pollEvent()) {

            // Control input
            if (event->is<sf::Event::KeyReleased>() && !paused) {
                // Listen for key presses again
                acceptInput = true;

                // Hide the axe
                axeSprite.setPosition({0, -2000});

                // Return the player
                if (playerSide == side::LEFT) {
                    playerSprite.setPosition({PLAYER_POSITION_X_LEFT, PLAYER_POSITION_Y});
                }
                else {
                    playerSprite.setPosition({PLAYER_POSITION_X_RIGHT, PLAYER_POSITION_Y});
                }
            }

            // Quit game if 'x' is clicked
            if (event->is<sf::Event::Closed>()) {
                window.close();
            }
        }

        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Escape))
        {
            window.close();
        }

        // Start game
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Enter)) {
            paused = false;

            // Reset time and score
            score = 0;
            scoreText.setString("Score = 0");
            timeRemaining = 6;

            // Positioning branches at restart (bug, no branches)
            for (int i = 1; i < NUM_BRANCHES; ++i) {
                branchPositions[i] = side::NONE;
            }

            // Hide gravestone
            ripSprite.setPosition({0, -2000});

            // Move the player into position
            playerSprite.setPosition({PLAYER_POSITION_X_LEFT, PLAYER_POSITION_Y});

            acceptInput = true;

            // Just in case "gameover" is playing after last time out
            gameover.stop();

            // Play background music
            background.setLooping(true);
            background.play();

            // Timebar reset to green
            timebar.setFillColor(sf::Color::Green);
        }

        // Wrap player controls to make sure we are accepting input
        if (acceptInput) {

            // Handle the right key input
            if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Right)) {

                // Puts player on the right side
                playerSide = side::RIGHT;

                // Add to score
                score++;
                scoreMessage = "Score = " + std::to_string(score);
                scoreText.setString(scoreMessage);

                // Add to the time timeremaining
                timeRemaining += (2.0f / score) + .15f;

                // Axe position (player sprite hitting the tree)
                axeSprite.setPosition({AXE_POSITION_RIGHT, PLAYER_POSITION_Y});

                // Turning the sprites to the correct position
                axeSprite.setScale(PLAYER_SCALE_RIGHT);
                playerSprite.setScale(PLAYER_SCALE_RIGHT);


                // Hide player
                playerSprite.setPosition({0, -2000});


                // Update branches
                updateBranches(score);

                // Set the log flying to the left
                logSprite.setPosition(LOG_INIT_POSITION);
                LOG_INIT_SPEED.x = -6000.0f;
                logActive = true;

                // Play chop sound
                chop.play();

                acceptInput = false;

            }

            // Handle the left key input
            if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Left)) {

                // Puts the player on the left
                playerSide = side::LEFT;

                // Add to score
                score++;
                scoreMessage = "Score = " + std::to_string(score);
                scoreText.setString(scoreMessage);

                // Add to the time remaining
                timeRemaining += (2.0f / score) + .15f;

                // Puts the axe frame on the left
                axeSprite.setPosition({AXE_POSITION_LEFT, PLAYER_POSITION_Y});

                // Turning the sprites to the correct direction
                axeSprite.setScale(PLAYER_SCALE_LEFT);
                playerSprite.setScale(PLAYER_SCALE_LEFT);


                // Hide player
                playerSprite.setPosition({PLAYER_POSITION_X_LEFT, 2000});

                // Update the branches
                updateBranches(score);

                // Set the log flying
                logSprite.setPosition(LOG_INIT_POSITION);
                LOG_INIT_SPEED.x = 6000;
                logActive = true;

                // Play chop sound
                chop.play();

                acceptInput = false;

            }
        }


        /*
         * ****************************************
         * Update the scene
         * ****************************************
         */

        if (!paused) {
            // SFML framerate solution - measuring time
            sf::Time dt = clock.restart();

            // Reducing the timebar
            timeRemaining -= dt.asSeconds();
            timebar.setSize({timebarWidthPerSecond * timeRemaining,
                timebarHeight});

            if (timeRemaining <= 0.0f) {
                paused = true;
                messageText.setString("OUT OF TIME!");

                // Repositioning the text base on its new size
                sf::FloatRect textRect = messageText.getLocalBounds();
                messageText.setOrigin(textRect.position + textRect.size / 2.0f);
                messageText.setPosition({1920 / 2.0f, 1080 / 2.0f});

                // Stop background music
                background.stop();
                buzz.stop();

                // Play gameover
                gameover.play();
            }

            // Adding visual cues to time remaining
            if (timebar.getSize().x < timebarStartWidth * 0.70f) {
                timebar.setFillColor(sf::Color::Yellow);
            }
            if (timebar.getSize().x < timebarStartWidth * 0.40f) {
                timebar.setFillColor(sf::Color::Red);
            }

            // Setup the Bee
            if (!beeActive) {

                // Bee speed
                beeSpeed = beeSpeedDist(rng);

                // Bee height on screen will vary
                beeHeight = beeHeightDist(rng);
                beeSprite.setPosition({1920, beeHeight});

                // Turn on the Bee
                beeActive = true;
            }
            else {
                // Move the Bee, only in the x direction, x speed vary
                beeSprite.setPosition({
                    beeSprite.getPosition().x - (beeSpeed * dt.asSeconds()) * beeDir,
                    beeSprite.getPosition().y
                });

                // Try to randomly change direction
                if (beeDirClock.getElapsedTime().asSeconds() > 1.0f) {
                    if (beeChanceDist(rng) == 0)
                        beeDir *= -1;

                    beeDirClock.restart();
                }

                // Keeps the bee on screen
                if (beeSprite.getPosition().x < 0) {
                    beeSprite.setPosition({1920, beeSprite.getPosition().y});                   
                }
                if (beeSprite.getPosition().x > 1920) {
                    beeSprite.setPosition({0, beeSprite.getPosition().y});                    
                }
                // Change bee sprites direction accordingly
                beeSprite.setScale({beeDir < 0 ? -1.0f : 1.0f, 1.0f});

                // Animating the bee
                if (beeAnimClock.getElapsedTime().asSeconds() > 0.03f) {
                    beeFrame += beeFrameDir;

                    //reversing direction
                    if (beeFrame == beeFrames.size() - 1 || beeFrame == 0) {
                        beeFrameDir *= -1;
                    }

                    beeSprite.setTextureRect(beeFrames[beeFrame]);
                    beeAnimClock.restart();
                }

                // Buzz sound random
                if (beeBuzzClock.getElapsedTime().asSeconds() > 3.0f) {
                    if (beeChanceDist(rng) == 0)
                        buzz.play();

                    beeBuzzClock.restart();
                }
            }

            // Setup cloud 1
            if (!cloud1Active) {
                // cloud speed
                cloud1Speed = cloud1SpeedDist(rng);

                // Height of cloud 1
                float height = cloud1HeightDist(rng);
                cloudSprite1.setPosition({-1500, height});
                cloud1Active = true;
            }
            else {
                cloudSprite1.setPosition({
                    cloudSprite1.getPosition().x + (cloud1Speed * dt.asSeconds()),
                    cloudSprite1.getPosition().y
                });
                // Out of screen -> deactivate cloud
                if (cloudSprite1.getPosition().x > 1920) {
                    cloud1Active = false;
                }
            }

            // Setup cloud 2
            if (!cloud2Active) {
                cloud2Speed = cloud2SpeedDist(rng);
                float height = cloud2HeightDist(rng);
                cloudSprite2.setPosition({-1500, height});
                cloud2Active = true;
            }
            else {
                cloudSprite2.setPosition({
                    cloudSprite2.getPosition().x + (cloud2Speed * dt.asSeconds()),
                    cloudSprite2.getPosition().y
                });
                if (cloudSprite2.getPosition().x > 1920){
                    cloud2Active = false;
                }
            }

            // Setup fog
            if (!fogActive) {
                // No fancy random, this one is on ground level and slow
                fogSpeed = 50;
                float height = 500;
                fogSprite.setPosition({-3000, height});
                fogActive = true;
            }
            else {
                fogSprite.setPosition({
                    fogSprite.getPosition().x + (fogSpeed * dt.asSeconds()),
                    fogSprite.getPosition().y
                });
                if (fogSprite.getPosition().x > 1920) {
                    fogActive = false;
                }
            }

            // Update branches
            for (int i = 0; i < NUM_BRANCHES; ++i) {
                float height = i * 250;

                if (branchPositions[i] == side::LEFT) {
                    branches[i].setPosition({BRANCH_POSITION_LEFT, height});
                    branches[i].setScale({-1.0f, 1.0f});
                }
                else if (branchPositions[i] == side::RIGHT) {
                    branches[i].setPosition({BRANCH_POSITION_RIGHT, height});
                    branches[i].setScale({1.0f, 1.0f});
                }
                else {
                branches[i].setPosition({TREE_POSITION_X, 2000});
                }
            }

            // Handle log
            if (logActive) {

                logDeltaT += dt.asSeconds();

                LOG_POSITION.x = LOG_INIT_POSITION.x + logDeltaT *
                    LOG_INIT_SPEED.x;

                LOG_POSITION.y = LOG_INIT_POSITION.y - logDeltaT *
                    LOG_INIT_SPEED.y + 30000.0f * logDeltaT * logDeltaT;

                // Send log flying
                logSprite.setPosition({LOG_POSITION.x, LOG_POSITION.y});

                // If the log is out of screen...
                if (logSprite.getPosition().x < 0 ||
                    logSprite.getPosition().x > 1920 || logSprite.getPosition().y < 0 ||
                    logSprite.getPosition().y > 1080)
                {
                    logActive = false;
                    logSprite.setPosition(LOG_INIT_POSITION);
                    logDeltaT = 0;
                }
            }

            // Collision between log and player - Death
            if (branchPositions[NUM_BRANCHES - 1] == playerSide) {

                // death
                paused = true;
                acceptInput = false;

                // Draw gravestone
                if (playerSide == side::LEFT) {
                    ripSprite.setPosition({PLAYER_POSITION_X_LEFT - 230,
                        PLAYER_POSITION_Y + 50});
                }
                else if (playerSide == side::RIGHT) {
                    ripSprite.setPosition({PLAYER_POSITION_X_RIGHT -200,
                        PLAYER_POSITION_Y + 50});
                }

                // hide the player
                playerSprite.setPosition({-2000, PLAYER_POSITION_Y});
                axeSprite.setPosition({-2000, PLAYER_POSITION_Y});

                // Change the message text
                messageText.setString("Game Over!");
                sf::FloatRect textRect = messageText.getLocalBounds();

                messageText.setOrigin({textRect.position.x + textRect.size.x /
                    2.0f, textRect.position.y + textRect.size.y / 2.0f});

                messageText.setPosition({1920 / 2.0f, 1080 / 2.0f});

                // Play scream sound
                if (wilhelmChanceDist(rng) == 0) {
                    wilhelm.play();
                }
                else {
                    scream.play();
                }

                // Stop background music
                background.stop();
                buzz.stop();

                if (wilhelm.getStatus() == sf::Sound::Status::Stopped ||
                    scream.getStatus() == sf::Sound::Status::Stopped) {
                        gameover.play();
                    }
            }

        }

        /*
         * ****************************************
         * Draw the scene
         * ****************************************
         */

        // Clear everything from the last frame
        window.clear();

        // Draw new scene
        window.draw(backgroundSprite);
        window.draw(cloudSprite1);
        window.draw(cloudSprite2);
        for (int i {0}; i < NUM_TREES; ++i) {
            window.draw(trees[i]);
            window.draw(grass[i]);
        }

        for (int i = 0; i < NUM_BRANCHES; ++i) {
            window.draw(branches[i]);
        }

        window.draw(logSprite);
        window.draw(playerSprite);
        window.draw(axeSprite);
        window.draw(ripSprite);
        window.draw(beeSprite);
        window.draw(fogSprite);
        window.draw(frame);
        window.draw(scoreText);
        if (paused) {
            window.draw(messageText);
        }

        // Draw timebar or fakebar
        if (timebar.getSize().x > timebarStartWidth) {
            window.draw(fakeBar);
        }
        else {
            window.draw(timebar);
        }


        // Show everything we just drew
        window.display();
    }

    return 0;
}

void updateBranches(int seed) {

    std::uniform_int_distribution<> positionDist(0, 4);

    // move all branches down 1 place
    for (int j = NUM_BRANCHES - 1; j > 0; --j) {
        branchPositions[j] = branchPositions[j - 1];
    }

    // Spawn a new branch, LEFT, RIGHT or NONE
    int r = positionDist(rng);

    switch (r) {
        case 0:
            branchPositions[0] = side::LEFT;
            break;
        case 1:
            branchPositions[0] = side::RIGHT;
            break;
        default:
            branchPositions[0] = side::NONE;
    }
}
