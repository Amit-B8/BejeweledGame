///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// Programmer: Amit Boodhoo
// Date: 10/28/2024
// Name: hw5
// Description: This is a game called bejeweled that is a game where players have to match as many pieces of the same jewel as they can
// Input: This program takes in user input through their mouse clicks and chooses the pieces to swap takes in the images as well such as the background image and pieces. User clicks pieces to swap, and it takes in information about whihc jewels are cliked if there is a match of three of the same piece
// Output: The output shows three blocks if they match disappearing and shows where game pieces are displayed on the screen as well ass new falling pieces and the background for the game
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// This includes the SFML graphics library for it to get rendered
#include <SFML/Graphics.hpp>
// Allows input and output services to the program
#include <iostream>
// This includes the SFML audio library for it to get rendered
#include <SFML/Audio.hpp>
// This is here to include the time library for convenience
#include <time.h>
// This will help include the string header file
#include <string>
// This is here to simplify access to SFML classes and functions
using namespace sf;

// Constants
int ts = 54; // This is the size of the title
Vector2i offset(48, 24); // Offset for positioning

// Class representing a game piece
class Piece {
public:
    // This is the constructor that initializes member variables
    Piece() {
        x = 0;
        y = 0;
        col = 0;
        row = 0;
        kind = 0;
        match = 0;
        alpha = 255;
    }

    ///////////////////////////////////////////
    //
    // Description: This function is used to set the X coordinate value
    // Inputs: Takes in the new X coordinate to be assigned to a piece
    // Outputs: There is no output the function updates the new x value
    //
    ///////////////////////////////////////////

    void setX(const int X) {
        x = X;
    }

    ///////////////////////////////////////////
    //
    // Description: This function is used to set the Y coordinate value
    // Inputs: Takes in the new Y coordinate to be assigned to a piece
    // Outputs: There is no output the function updates the new y value
    //
    ///////////////////////////////////////////

    void setY(const int Y) {
        y = Y;
    }

    ///////////////////////////////////////////
    //
    // Description: This function will set the column index of the game piece
    // Inputs: Take in the new column index to assign to the piece.
    // Outputs: There is no output rather the function updates the column index
    //
    ///////////////////////////////////////////

    void setCol(const int Col) {
        col = Col;
    }

    ///////////////////////////////////////////
    //
    // Description: This function will set the row index of the game piece
    // Inputs: Take in the new row index to assign to the piece.
    // Outputs: There is no output rather the function updates the row index
    //
    ///////////////////////////////////////////

    void setRow(const int Row) {
        row = Row;
    }

    ///////////////////////////////////////////
    //
    // Description: This function will set the type of game piece
    // Inputs: This takes in the new kind of piece to be assigned
    // Outputs: There is no output rather the function updates the pieces
    //
    ///////////////////////////////////////////

    void setKind(const int Kind) {
        kind = Kind;
    }

    ///////////////////////////////////////////
    //
    // Description: This function will set the match count
    // Inputs: This takes in the new match count to assign to pieces
    // Outputs: There is no output rather the function updates the pieces
    //
    ///////////////////////////////////////////

    void setMatch(const int Match) {
        match = Match;
    }

    ///////////////////////////////////////////
    //
    // Description: This function will set alpha of game piece
    // Inputs: This takes in the new alpha value
    // Outputs: There is no output rather the function updates the pieces
    //
    ///////////////////////////////////////////

    void setAlpha(const int Alpha) {
        alpha = Alpha;
    }

    // These are the getters used to acces the private member values throughout code
    int getX() const {
        return x;
    }
    int getY() const {
        return y;
    }
    int getCol() const {
        return col;
    }
    int getRow() const {
        return row;
    }
    int getKind() const {
        return kind;
    }
    int getMatch() const {
        return match;
    }
    int getAlpha() const {
        return alpha;
    }

private:
    int x, y, col, row, kind, match, alpha; // These are the member variables
};

// 2D array to hold game pieces
Piece grid[10][10];

///////////////////////////////////////////
//
// Description: This function will allow two different pieces to switch places in the gird
// Inputs: It will take in the user in place where the pieces are located in what column and row to then see what two pieces need to be swapped
// Outputs: It will then swap the pieces places after taking in their input of where they are specifically located
//
///////////////////////////////////////////

void swap(Piece p1, Piece p2) {
    int tmp = p1.getCol();
    p1.setCol(p2.getCol());
    p2.setCol(tmp);
    tmp = p1.getRow();
    p1.setRow(p2.getRow());
    p2.setRow(tmp);
    grid[p1.getRow()][p1.getCol()] = p1;
    grid[p2.getRow()][p2.getCol()] = p2;
}


// This is for my personal implimentations adding my own feature of a menu with instructions. Game starts ones user types "S"

///////////////////////////////////////////
//
// Description: This function will set up the wlecome scree text and instructions for the user. It initializes many variables for each welcome and instructions, font, size, color, and position.
// Inputs: The inputs are Text& welcomeText, sf::Text& instructionsText, sf::Font& font which are references to object that displays the welcome message and insructions as well as a reference to use the font object for text.
// Outputs: The function will later be used to output the welcome screen of the game as well as the instructions and how they need to click s to start the game. It will display all of this on a screen before the game.
//
///////////////////////////////////////////

void setupWelcomeScreen(sf::Text& welcomeText, sf::Text& instructionsText, sf::Font& font) {
    welcomeText.setFont(font);
    welcomeText.setCharacterSize(40);
    welcomeText.setFillColor(sf::Color::Red);
    welcomeText.setString("Welcome to Bejewel a Match-3 Game!");
    welcomeText.setPosition(25, 75);

    instructionsText.setFont(font);
    instructionsText.setCharacterSize(30);
    instructionsText.setFillColor(sf::Color::White);
    instructionsText.setString("Instructions:\n1. Match three or more gems to score.\n2. Click to swap adjacent gems.\n3. Get a high score before timer hits 0.\n4. Click R to restart the game and play again \n\nPress 'S' to start!");
    instructionsText.setPosition(75, 175);
}

int main() {
    srand(time(0)); // Seed random number generator

    RenderWindow app(VideoMode(740, 480), "Match-3 Game!");
    app.setFramerateLimit(60); // This sets fram rate to 60 frames per second

    // This will load textures
    Texture t1, t2;
    // This checks if it is unable to load the backgorund image
    if (!t1.loadFromFile("images/background.png")) {
        return EXIT_FAILURE; // Exit if loading fails
    }
    // This checks if it is unable to load the gems image
    if (!t2.loadFromFile("images/gems.png")) {
        return EXIT_FAILURE; // Exit if loading fails
    }

    // Sound Section
    // Sound Citation: Bright beep, clink by Zapsplat, https://www.zapsplat.com/music/bright-beep-clink/, Licencse: Free for peronal use.
    // This checks if it is unable to load the gem matching sound
    sf::SoundBuffer buffer;
    if (!buffer.loadFromFile("MatchingSound.ogg")) {
        return EXIT_FAILURE; // Exit if loading fails
    }
    // load the sound
    sf::Sound sound;
    sound.setBuffer(buffer);

    // Font section
    // Font Citation: Prototype Font by Justin Callaghan, https://www.1001freefonts.com/, License: Free for personal use.
    // common way of loading a font is from a file on disk, which is done with the loadFromFile function.
    sf::Font font;
    if (!font.loadFromFile("Prototype.ttf"))
    {
        return EXIT_FAILURE; // Exit if loading fails
    }

    // This is part of my personal additions where I use the font and use my welcome screen with instructions and initalize boolean for when the welcome screen can pop up
    sf::Text welcomeText, instructionsText;
    setupWelcomeScreen(welcomeText, instructionsText, font);
    bool showWelcomeScreen = true;

    sf::Text text;
    // select the font
    text.setFont(font); // font is a sf::Font

    // set the character size
    text.setCharacterSize(30); // in pixels, not points!

    // This will move the font more to the right of the screen and down
    text.setPosition(500,300);

    // set the color
    text.setFillColor(sf::Color::Red);

    // set the text style
    text.setStyle(sf::Text::Bold | sf::Text::Underlined);

    Sprite background(t1), gems(t2); // Create sprites

    // This will initialize grid with random pieces and it loops through each column and row of the grid
    for (int i = 1; i <= 8; i++) {
        for (int j = 1; j <= 8; j++) {
            // This will randomly assign a type to each piece
            grid[i][j].setKind(rand() % 3);
            // This will set the column index
            grid[i][j].setCol(j);
            // This will set the row index
            grid[i][j].setRow(i);
            // This sets the x poisiton that is based on the column index
            grid[i][j].setX(j * ts);
            // This sets the y poisiton that is based on the column index
            grid[i][j].setY(i * ts);
        }
    }

    // This initializes variables that are for user interaction and logic of the game
    // This is for the coordinates for clicked pieces
    int x0, y0, x, y;
    // This is for a click counter
    int click = 0;
    // This will help get the positon of the mouse
    Vector2i pos;
    // boolean statements for swapiing and moving pieces
    bool isSwap = false, isMoving = false;

    // Score for the user
    int playerScore = 0;

    // This is for the countdown timer
    // initializes the time
    int seconds = 1500;
    int timer = seconds;
    bool gameOver = false;

    // This is a while loop for the main game
    while (app.isOpen()) {
        Event e;
        while (app.pollEvent(e)) {
            if (e.type == Event::Closed) // This will check that if the user chooses to close the app then it will close the app
            {
                app.close();  // This allows the app to be closed
            }
            // This is part of my personal addition that checks if the user clicks the letter s to start the game after the menu setup shows
            if (showWelcomeScreen && e.type == Event::KeyPressed) {
                if (e.key.code == Keyboard::S) {
                    showWelcomeScreen = false; // Start the game
                }
            }
            // This checks if the mouse button was pressed
            if (e.type == Event::MouseButtonPressed) {
                if (!gameOver) {
                    // Checks if the left mouse button was clicked
                    if (e.key.code == Mouse::Left) {
                        // Checks if it has not already swapped or moved and increments click counter
                        if (!isSwap && !isMoving) click++;
                        // This will get the mouse position that is relative to the grid
                        pos = Mouse::getPosition(app) - offset;
                    }
                }
            }

            // This will add a countdown timer and a restart button
            if (e.type == Event::KeyPressed) {
                if (e.key.code == Keyboard::R) {
                    // Reset game
                    timer = seconds;
                    gameOver = false;
                    playerScore = 0;
                    for (int i = 1; i <= 8; i++) {
                        for (int j = 1; j <= 8; j++) {
                            grid[i][j].setKind(rand() % 3);
                            grid[i][j].setCol(j);
                            grid[i][j].setRow(i);
                            grid[i][j].setX(j * ts);
                            grid[i][j].setY(i * ts);
                            grid[i][j].setAlpha(255);
                            grid[i][j].setMatch(0);
                        }
                    }
                }
            }
        }
        app.clear();
        // This is a part of my personal implimentation that allows a check to show menu if s has not been clicked yet and when it does get clicked it goes to the actual game
        if (showWelcomeScreen) {
            // Draw welcome screen
            app.draw(welcomeText);
            app.draw(instructionsText);
        }
        // This is a part of my personal additions where this else statement contains all the previous game logic and is used once the menu and instructions are read and the user clicks s
        else {
            // mouse click
            if (click == 1) {
                // For the first click it will calculate the column from the position of the mouse
                x0 = pos.x / ts + 1;
                // For the first click it will calculate the row from the position of the mouse
                y0 = pos.y / ts + 1;
            }
            if (click == 2) {
                // For the second click it will calculate the column from the position of the mouse
                x = pos.x / ts + 1;
                // For the second click it will calculate the row from the position of the mouse
                y = pos.y / ts + 1;
                // This will check if the first and second click are adjacent and is allowed to swap pieces
                if (abs(x - x0) + abs(y - y0) == 1) {
                    swap(grid[y0][x0], grid[y][x]);
                    isSwap = true;
                    // This will reset the click counter to zero
                    click = 0;
                } else {
                    // Reset to the first click
                    click = 1;
                }
            }

            // Match finding
            // Loops through each column and row of the grid
            for (int i = 1; i <= 8; i++) {
                for (int j = 1; j <= 8; j++) {
                    // Check for vertical matches and then incriments match count
                    if (grid[i][j].getKind() == grid[i + 1][j].getKind() &&
                        grid[i][j].getKind() == grid[i - 1][j].getKind()) {
                        // This will increment match count for matched pieces
                        for (int n = -1; n <= 1; n++) {
                            grid[i + n][j].setMatch(grid[i + n][j].getMatch() + 1);
                        }
                        }
                    // Check for horizontal matches and then increments match count
                    if (grid[i][j].getKind() == grid[i][j + 1].getKind() &&
                        grid[i][j].getKind() == grid[i][j - 1].getKind()) {
                        // This will increment match count for matched pieces
                        for (int n = -1; n <= 1; n++) {
                            grid[i][j + n].setMatch(grid[i][j + n].getMatch() + 1);
                        }
                        }
                }
            }

            // Moving animation
            // This resets moving flag
            isMoving = false;
            // Loops through each column and row of the grid
            for (int i = 1; i <= 8; i++) {
                for (int j = 1; j <= 8; j++) {
                    // This will be a reference to the current speed
                    Piece &p = grid[i][j];
                    // initializes variable for calculating differences
                    int dx, dy;
                    // This is for speed control
                    for (int n = 0; n < 4; n++) {
                        // Calculates difference in X and Y
                        dx = p.getX() - p.getCol() * ts;
                        dy = p.getY() - p.getRow() * ts;
                        // Moves piece to its correct position that it needs to be adjusting the X and Y position
                        if (dx) p.setX(p.getX() - dx / abs(dx));
                        if (dy) p.setY(p.getY() - dy / abs(dy));
                    }
                    // Sets a moving flag if any pieces are still moving around
                    if (dx || dy) isMoving = true;
                }
            }

            // Deleting animation
            if (!isMoving) {
                // Loops through each column and row of the grid
                for (int i = 1; i <= 8; i++) {
                    for (int j = 1; j <= 8; j++) {
                        // This wil check if the piece has a match and is not transparent
                        if (grid[i][j].getMatch() && grid[i][j].getAlpha() > 10) {
                            // This will have the alpha decreased to allow for the fade look or effect
                            grid[i][j].setAlpha(grid[i][j].getAlpha() - 10);
                            // This sets moving flag
                            isMoving = true;
                        }
                    }
                }
            }
            // This intializes the score
            int score = 0;
            // Get score
            // Loops through each column and row of the grid
            for (int i = 1; i <= 8; i++) {
                for (int j = 1; j <= 8; j++) {
                    // This will sum the match count for score
                    score += grid[i][j].getMatch();
                }
            }

            // Second swap if no match
            if (isSwap && !isMoving) {
                // If the swap of pieces does not match with the other pieces then it swaps back
                if (!score) swap(grid[y0][x0], grid[y][x]);
                isSwap = false;
            }

            // Update grid
            if (!isMoving) {
                // This will update the gird by filling empty spaces and loops through each column and row of the grid
                for (int i = 8; i > 0; i--) {
                    for (int j = 1; j <= 8; j++) {
                        // This will check if the piece has a match and should be removed
                        if (grid[i][j].getMatch()) {
                            // This will apply the sound
                            sound.play();
                            for (int n = i; n > 0; n--) {
                                // This will look for the first piece that does not have a match
                                if (!grid[n][j].getMatch()) {
                                    // This will swap empty space and then exit the loop after swapping
                                    swap(grid[n][j], grid[i][j]);
                                    break;
                                }
                            }
                        }
                    }
                }
                // This is here to add new pieces to the grid
                for (int j = 1; j <= 8; j++) {
                    for (int i = 8, n = 0; i > 0; i--) {
                        // Check if the piece has a match and should be removed
                        if (grid[i][j].getMatch()) {
                            // This will get a random piece or jewel to be added to grid
                            grid[i][j].setKind(rand() % 7);
                            // This wil set the initial y position above the grid
                            grid[i][j].setY(-ts * n++);
                            // This resets the match count
                            grid[i][j].setMatch(0);
                            // This resets alpha and gets new pieces
                            grid[i][j].setAlpha(255);
                            // If there is a match, then the players score will increase by 1
                            playerScore += 1;
                        }
                    }
                }
            }

            // Draw
            // This will draw the background image
            app.draw(background);
            // Loops through each column and row of the grid
            for (int i = 1; i <= 8; i++) {
                for (int j = 1; j <= 8; j++) {
                    // This will get the current piece
                    Piece p = grid[i][j];
                    // This sets the texture based on the pieces kind
                    gems.setTextureRect(IntRect(p.getKind() * 49, 0, 49, 49));
                    // This sets the transparency
                    gems.setColor(Color(255, 255, 255, p.getAlpha()));
                    // This sets the position of the gem sprite
                    gems.setPosition(p.getX(), p.getY());
                    // This will adjust the posion with the use of offset
                    gems.move(offset.x - ts, offset.y - ts);
                    // This will draw the gem sprite
                    app.draw(gems);
                }
            }
            // set the string to display timer and score
            text.setString( "Timer: \n" + std::to_string(timer) + "\n" + "Score: \n" + std::to_string(playerScore));
            // While timer does not equal 0 it will countdown
            if (gameOver == false) {
                // Decrease the timer by one
                timer -= 1;
                if (timer == 0) {
                    // Sets timer to 0 again
                    timer = 0;
                    // Sets player score back to 0
                    playerScore = 0;
                    // Set game over when timer runs out
                    gameOver = true;
                }
            }
        }
        //Adds Game Over Text if timer hits 0 and will only restart if if R is clicked
        if (gameOver)
        {
            // Sets the Game Over Text
            text.setString( "Game Over! \n Click R \n to restart game! ");
        }
        app.draw(text);
        // This displays drawn frame
        app.display();
    }
    // End program
    return 0;
}