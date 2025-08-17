#include "MoveRecorder.h"
#include "ChessPiece.h"
#include <fstream>
#include <iostream>

MoveRecorder::MoveRecorder() : moveNumber(1), whiteToMove(true) {
}

void MoveRecorder::reset() {
    moveLog.clear();
    moveHistory.clear();
    moveNumber = 1;
    whiteToMove = true;
}

char MoveRecorder::pieceTypeToChar(PieceType type) {
    switch (type) {
    case PieceType::King: return 'K';
    case PieceType::Queen: return 'Q';
    case PieceType::Rook: return 'R';
    case PieceType::Bishop: return 'B';
    case PieceType::Knight: return 'N';
    case PieceType::Pawn: return 'P';
    default: return ' ';
    }
}

void MoveRecorder::logMove(char piece, sf::Vector2i from, sf::Vector2i to, bool isCapture) {
    std::string notation = createMoveNotation(piece, from, to, isCapture);

    if (whiteToMove) {
        // White starts a new turn
        std::string turnLine = std::to_string(moveNumber) + ". " + notation;
        moveLog.push_back(turnLine);
    }
    else {
        // Append black's move to last turn
        if (!moveLog.empty()) {
            moveLog.back() += " " + notation;
        }
        moveNumber++;
    }

    // Save to file (overwrite full log each time to keep formatting)
    std::ofstream logFile("moves.txt");
    if (logFile.is_open()) {
        for (const auto& line : moveLog) {
            logFile << line << "\n";
        }
        logFile.close();
    }

    // Switch turns
    whiteToMove = !whiteToMove;
}

std::string MoveRecorder::squareToNotation(sf::Vector2i pos) {
    char file = 'a' + pos.x;        // column
    char rank = '8' - pos.y;        // row
    return std::string(1, file) + std::string(1, rank);
}

std::string MoveRecorder::createMoveNotation(char piece, sf::Vector2i from, sf::Vector2i to, bool isCapture) {
    std::string notation;

    // Piece letter (uppercase except pawn which is empty)
    if (piece != 'P' && piece != 'p') {
        notation += toupper(piece);
    }

    if (isCapture) {
        if (piece == 'P' || piece == 'p') {
            // For pawns, show file when capturing
            notation += ('a' + from.x);
        }
        notation += 'x';
    }

    // Destination square
    notation += squareToNotation(to);

    return notation;
}

void MoveRecorder::savePGN() {
    std::ofstream file("game.pgn");
    if (!file.is_open()) return;

    // Write all moves
    for (const auto& line : moveLog) {
        file << line << " ";
    }
    file << "*\n";

    file.close();
}

void MoveRecorder::addMoveToHistory(const Move& move) {
    moveHistory.push_back(move);
}

void MoveRecorder::clearHistory() {
    moveHistory.clear();
    moveLog.clear();
    moveNumber = 1;
    whiteToMove = true;
}