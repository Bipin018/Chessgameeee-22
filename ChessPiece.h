#pragma once
#include <SFML/Graphics.hpp>
#include <vector>

enum class PieceType {
    None, King, Queen, Rook, Bishop, Knight, Pawn
};

enum class Color {
    White, Black
};

// Base ChessPiece class
class ChessPiece {
protected:
    PieceType type;
    Color color;
    sf::Sprite sprite;
    bool hasMoved;

public:
    ChessPiece(PieceType pieceType = PieceType::None, Color pieceColor = Color::White);
    virtual ~ChessPiece() = default;

    // Getters
    PieceType getType() const { return type; }
    Color getColor() const { return color; }
    sf::Sprite& getSprite() { return sprite; }
    const sf::Sprite& getSprite() const { return sprite; }
    bool getHasMoved() const { return hasMoved; }

    // Setters
    void setHasMoved(bool moved) { hasMoved = moved; }
    void setTexture(sf::Texture& texture, int spriteX, int spriteY, int pieceWidth, int pieceHeight);

    // Pure virtual function for move validation
    virtual bool isValidMove(sf::Vector2i from, sf::Vector2i to, const std::vector<std::vector<ChessPiece*>>& board) const = 0;

    // Helper functions
    bool isPathClear(sf::Vector2i from, sf::Vector2i to, const std::vector<std::vector<ChessPiece*>>& board) const;
    bool isInBounds(sf::Vector2i pos) const;
};

// Derived classes for each piece type
class Pawn : public ChessPiece {
public:
    Pawn(Color pieceColor);
    bool isValidMove(sf::Vector2i from, sf::Vector2i to, const std::vector<std::vector<ChessPiece*>>& board) const override;
};

class Rook : public ChessPiece {
public:
    Rook(Color pieceColor);
    bool isValidMove(sf::Vector2i from, sf::Vector2i to, const std::vector<std::vector<ChessPiece*>>& board) const override;
};

class Bishop : public ChessPiece {
public:
    Bishop(Color pieceColor);
    bool isValidMove(sf::Vector2i from, sf::Vector2i to, const std::vector<std::vector<ChessPiece*>>& board) const override;
};

class Queen : public ChessPiece {
public:
    Queen(Color pieceColor);
    bool isValidMove(sf::Vector2i from, sf::Vector2i to, const std::vector<std::vector<ChessPiece*>>& board) const override;
};

class Knight : public ChessPiece {
public:
    Knight(Color pieceColor);
    bool isValidMove(sf::Vector2i from, sf::Vector2i to, const std::vector<std::vector<ChessPiece*>>& board) const override;
};

class King : public ChessPiece {
public:
    King(Color pieceColor);
    bool isValidMove(sf::Vector2i from, sf::Vector2i to, const std::vector<std::vector<ChessPiece*>>& board) const override;
};