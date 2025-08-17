#pragma once
#include <vector>
#include <string>
#include <SFML/Graphics.hpp>

enum class PieceType;

struct Move {
    sf::Vector2i from;
    sf::Vector2i to;
    PieceType capturedPiece;
    bool isCastling = false;
    bool isEnPassant = false;
    bool isPromotion = false;
    PieceType promotionPiece;
};

class MoveRecorder {
private:
    std::vector<std::string> moveLog;
    std::vector<Move> moveHistory;
    int moveNumber;
    bool whiteToMove;

public:
    MoveRecorder();

    // Move logging functions
    void logMove(char piece, sf::Vector2i from, sf::Vector2i to, bool isCapture);
    std::string squareToNotation(sf::Vector2i pos);
    std::string createMoveNotation(char piece, sf::Vector2i from, sf::Vector2i to, bool isCapture);
    void savePGN();

    // Move history functions
    void addMoveToHistory(const Move& move);
    const std::vector<Move>& getMoveHistory() const { return moveHistory; }
    void clearHistory();

    // Utility functions
    char pieceTypeToChar(PieceType type);
    void reset();
};