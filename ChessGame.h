#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include <SFML/Audio.hpp>
#include <string>
#include <fstream>
#include "ChessPiece.h"
#include "MoveRecorder.h"

enum class GameState {
    Playing, Check, Checkmate, Stalemate
};

enum class MenuState {
    MainMenu, InGame
};

class ChessGame {
private:
    sf::RenderWindow window;
    std::vector<std::vector<ChessPiece*>> board;
    sf::Texture piecesTexture;
    sf::Font font;
    bool isPieceSelected = false;
    sf::Vector2i selectedPosition;
    Color currentTurn = Color::White;
    GameState gameState = GameState::Playing;
    MenuState menuState = MenuState::MainMenu;

    // Last move tracking
    sf::Vector2i lastMoveFrom = { -1, -1 };
    sf::Vector2i lastMoveTo = { -1, -1 };
    PieceType lastMovePieceType = PieceType::None;

    // Sound 
    sf::SoundBuffer moveBuffer;
    sf::SoundBuffer captureBuffer;
    sf::Sound moveSound;
    sf::Sound captureSound;

    // Move recorder
    MoveRecorder moveRecorder;

    // Special move tracking
    bool whiteKingMoved = false;
    bool blackKingMoved = false;
    bool whiteRookKingsideMoved = false;
    bool whiteRookQueensideMoved = false;
    bool blackRookKingsideMoved = false;
    bool blackRookQueensideMoved = false;

    // Board rotation - UPDATED: Auto-rotate based on current turn (Y-axis only)
    bool autoRotateBoard = true;  // New: Enable/disable auto-rotation
    bool manualRotateBoard = false;  // Manual rotation override

    // Menu variables
    int selectedMenuItem = 0;
    std::vector<std::string> menuItems = { "Play Game", "Quit" };

public:
    ChessGame();
    ~ChessGame();
    void run();

private:
    void initializeBoard();
    void loadSounds();
    void loadTextures();
    void drawBoard();
    void drawPieces();
    void drawSelection();
    void drawMenu();
    void resetGame();
    void handleMouseClick(sf::Vector2i mousePos);
    void handleMenuClick(sf::Vector2i mousePos);
    void handleKeyPress(sf::Keyboard::Key key);
    void switchTurn();

    // Movement validation
    bool isValidMove(sf::Vector2i from, sf::Vector2i to) const;

    // Path checking
    bool isPathClear(sf::Vector2i from, sf::Vector2i to) const;

    // Special moves
    bool canCastle(Color color, bool kingside) const;
    void performCastling(sf::Vector2i kingFrom, sf::Vector2i kingTo);

    // Check detection
    bool isInCheck(Color color) const;
    bool isSquareAttacked(sf::Vector2i square, Color byColor) const;
    sf::Vector2i findKing(Color color) const;

    // Game state
    std::vector<sf::Vector2i> getValidMoves(sf::Vector2i position) const;
    std::vector<sf::Vector2i> getAllValidMoves(Color color) const;
    void updateGameState();
    bool wouldBeInCheck(sf::Vector2i from, sf::Vector2i to, Color color) const;

    // Move execution
    void movePiece(sf::Vector2i from, sf::Vector2i to);

    // Utility
    bool isInBounds(sf::Vector2i pos) const;
    Color oppositeColor(Color color) const;
    bool shouldRotateBoard() const;  // New: Determine if board should be rotated

    // Helper function to create pieces
    ChessPiece* createPiece(PieceType type, Color color);
};