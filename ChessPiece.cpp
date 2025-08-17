#include "ChessPiece.h"
#include <cmath>

// Base ChessPiece implementation
ChessPiece::ChessPiece(PieceType pieceType, Color pieceColor)
    : type(pieceType), color(pieceColor), hasMoved(false) {
}

void ChessPiece::setTexture(sf::Texture& texture, int spriteX, int spriteY, int pieceWidth, int pieceHeight) {
    sprite.setTexture(texture);
    sprite.setTextureRect(sf::IntRect(spriteX, spriteY, pieceWidth, pieceHeight));

    float scaleX = 80.0f / pieceWidth;
    float scaleY = 80.0f / pieceHeight;
    sprite.setScale(scaleX, scaleY);

    sprite.setOrigin(pieceWidth / 2.0f, pieceHeight / 2.0f);
}

bool ChessPiece::isPathClear(sf::Vector2i from, sf::Vector2i to, const std::vector<std::vector<ChessPiece*>>& board) const {
    int dx = (to.x > from.x) ? 1 : (to.x < from.x) ? -1 : 0;
    int dy = (to.y > from.y) ? 1 : (to.y < from.y) ? -1 : 0;

    sf::Vector2i current = from;
    current.x += dx;
    current.y += dy;

    while (current != to) {
        if (board[current.y][current.x] != nullptr) return false;
        current.x += dx;
        current.y += dy;
    }

    return true;
}

bool ChessPiece::isInBounds(sf::Vector2i pos) const {
    return pos.x >= 0 && pos.x < 8 && pos.y >= 0 && pos.y < 8;
}

// Pawn implementation
Pawn::Pawn(Color pieceColor) : ChessPiece(PieceType::Pawn, pieceColor) {}

bool Pawn::isValidMove(sf::Vector2i from, sf::Vector2i to, const std::vector<std::vector<ChessPiece*>>& board) const {
    int direction = (color == Color::White) ? 1 : -1;
    int startRow = (color == Color::White) ? 1 : 6;

    // Forward move
    if (from.x == to.x) {
        if (board[to.y][to.x] != nullptr) return false;

        // Single step
        if (to.y == from.y + direction) return true;

        // Double step from starting position
        if (from.y == startRow && to.y == from.y + 2 * direction) {
            // Check if the square directly in front is also empty
            if (board[from.y + direction][from.x] == nullptr) {
                return true;
            }
        }
    }
    // Diagonal capture
    else if (abs(to.x - from.x) == 1 && to.y == from.y + direction) {
        // Regular capture
        if (board[to.y][to.x] != nullptr && board[to.y][to.x]->getColor() != color) return true;
    }

    return false;
}

// Rook implementation
Rook::Rook(Color pieceColor) : ChessPiece(PieceType::Rook, pieceColor) {}

bool Rook::isValidMove(sf::Vector2i from, sf::Vector2i to, const std::vector<std::vector<ChessPiece*>>& board) const {
    if (from.x != to.x && from.y != to.y) return false;
    return isPathClear(from, to, board);
}

// Bishop implementation
Bishop::Bishop(Color pieceColor) : ChessPiece(PieceType::Bishop, pieceColor) {}

bool Bishop::isValidMove(sf::Vector2i from, sf::Vector2i to, const std::vector<std::vector<ChessPiece*>>& board) const {
    if (abs(to.x - from.x) != abs(to.y - from.y)) return false;
    return isPathClear(from, to, board);
}

// Queen implementation
Queen::Queen(Color pieceColor) : ChessPiece(PieceType::Queen, pieceColor) {}

bool Queen::isValidMove(sf::Vector2i from, sf::Vector2i to, const std::vector<std::vector<ChessPiece*>>& board) const {
    // Queen moves like rook or bishop
    bool rookMove = (from.x == to.x || from.y == to.y);
    bool bishopMove = (abs(to.x - from.x) == abs(to.y - from.y));

    if (!rookMove && !bishopMove) return false;
    return isPathClear(from, to, board);
}

// Knight implementation
Knight::Knight(Color pieceColor) : ChessPiece(PieceType::Knight, pieceColor) {}

bool Knight::isValidMove(sf::Vector2i from, sf::Vector2i to, const std::vector<std::vector<ChessPiece*>>& board) const {
    int dx = abs(to.x - from.x);
    int dy = abs(to.y - from.y);
    return (dx == 2 && dy == 1) || (dx == 1 && dy == 2);
}

// King implementation
King::King(Color pieceColor) : ChessPiece(PieceType::King, pieceColor) {}

bool King::isValidMove(sf::Vector2i from, sf::Vector2i to, const std::vector<std::vector<ChessPiece*>>& board) const {
    int dx = abs(to.x - from.x);
    int dy = abs(to.y - from.y);

    // Regular king move (one square in any direction)
    if (dx <= 1 && dy <= 1) return true;

    // Castling (handled separately in game logic)
    if (dy == 0 && dx == 2) {
        return true; // Castling validation will be done in ChessGame
    }

    return false;
}