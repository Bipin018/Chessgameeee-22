#include "ChessGame.h"
#include <iostream>
#include <cmath>
#include <algorithm>

ChessGame::ChessGame() : window(sf::VideoMode(800, 800), "SFML Chess") {
    // Initialize board with nullptrs
    board.resize(8, std::vector<ChessPiece*>(8, nullptr));

    initializeBoard();
    loadTextures();
    loadSounds();

    // Try to load a font - with fallback options
    if (!font.loadFromFile("arial.ttf")) {
        if (!font.loadFromFile("C:/Windows/Fonts/arial.ttf")) {
            if (!font.loadFromFile("/System/Library/Fonts/Arial.ttf")) {
                if (!font.loadFromFile("/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf")) {
                    std::cout << "Warning: Could not load any font. Text may not display properly." << std::endl;
                }
            }
        }
    }

    window.setFramerateLimit(60);
}

ChessGame::~ChessGame() {
    // Clean up dynamically allocated pieces
    for (int row = 0; row < 8; row++) {
        for (int col = 0; col < 8; col++) {
            delete board[row][col];
        }
    }
}

void ChessGame::run() {
    while (window.isOpen()) {
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed) {
                window.close();
            }
            else if (event.type == sf::Event::KeyPressed) {
                handleKeyPress(event.key.code);
            }
            else if (event.type == sf::Event::MouseButtonPressed) {
                if (event.mouseButton.button == sf::Mouse::Left) {
                    handleMouseClick(sf::Vector2i(event.mouseButton.x, event.mouseButton.y));
                }
            }
        }

        window.clear();

        if (menuState == MenuState::MainMenu) {
            drawMenu();
        }
        else {
            drawBoard();
            drawSelection();
            drawPieces();
        }

        window.display();
    }
}

ChessPiece* ChessGame::createPiece(PieceType type, Color color) {
    switch (type) {
    case PieceType::Pawn: return new Pawn(color);
    case PieceType::Rook: return new Rook(color);
    case PieceType::Knight: return new Knight(color);
    case PieceType::Bishop: return new Bishop(color);
    case PieceType::Queen: return new Queen(color);
    case PieceType::King: return new King(color);
    default: return nullptr;
    }
}

void ChessGame::initializeBoard() {
    // Clear existing pieces
    for (int row = 0; row < 8; row++) {
        for (int col = 0; col < 8; col++) {
            delete board[row][col];
            board[row][col] = nullptr;
        }
    }

    // White pieces (bottom rows)
    board[0][0] = createPiece(PieceType::Rook, Color::White);
    board[0][1] = createPiece(PieceType::Knight, Color::White);
    board[0][2] = createPiece(PieceType::Bishop, Color::White);
    board[0][3] = createPiece(PieceType::Queen, Color::White);
    board[0][4] = createPiece(PieceType::King, Color::White);
    board[0][5] = createPiece(PieceType::Bishop, Color::White);
    board[0][6] = createPiece(PieceType::Knight, Color::White);
    board[0][7] = createPiece(PieceType::Rook, Color::White);

    for (int i = 0; i < 8; i++) {
        board[1][i] = createPiece(PieceType::Pawn, Color::White);
    }

    // Black pieces (top rows)
    board[7][0] = createPiece(PieceType::Rook, Color::Black);
    board[7][1] = createPiece(PieceType::Knight, Color::Black);
    board[7][2] = createPiece(PieceType::Bishop, Color::Black);
    board[7][3] = createPiece(PieceType::Queen, Color::Black);
    board[7][4] = createPiece(PieceType::King, Color::Black);
    board[7][5] = createPiece(PieceType::Bishop, Color::Black);
    board[7][6] = createPiece(PieceType::Knight, Color::Black);
    board[7][7] = createPiece(PieceType::Rook, Color::Black);

    for (int i = 0; i < 8; i++) {
        board[6][i] = createPiece(PieceType::Pawn, Color::Black);
    }
}

void ChessGame::loadTextures() {
    if (!piecesTexture.loadFromFile("chess_pieces.png")) {
        std::cerr << "Error: Failed to load chess_pieces.png\n";
        sf::Image debugImg;
        debugImg.create(200, 200, sf::Color::Magenta);
        piecesTexture.loadFromImage(debugImg);
        std::cout << "Using debug texture instead\n";
        return;
    }

    std::cout << "Successfully loaded chess pieces texture\n";
    sf::Vector2u textureSize = piecesTexture.getSize();
    int pieceWidth = textureSize.x / 6;
    int pieceHeight = textureSize.y / 2;

    for (int row = 0; row < 8; row++) {
        for (int col = 0; col < 8; col++) {
            if (board[row][col] != nullptr) {
                int spriteX = 0, spriteY = 0;

                switch (board[row][col]->getType()) {
                case PieceType::Rook:    spriteX = 0 * pieceWidth; break;
                case PieceType::Knight:  spriteX = 1 * pieceWidth; break;
                case PieceType::Bishop:  spriteX = 2 * pieceWidth; break;
                case PieceType::Queen:   spriteX = 3 * pieceWidth; break;
                case PieceType::King:    spriteX = 4 * pieceWidth; break;
                case PieceType::Pawn:    spriteX = 5 * pieceWidth; break;
                default: break;
                }

                spriteY = (board[row][col]->getColor() == Color::Black) ? 0 : pieceHeight;
                board[row][col]->setTexture(piecesTexture, spriteX, spriteY, pieceWidth, pieceHeight);

                // Set initial position
                board[row][col]->getSprite().setPosition(col * 100 + 50, row * 100 + 50);
            }
        }
    }
}

void ChessGame::loadSounds() {
    if (!moveBuffer.loadFromFile("move.mp3")) {
        std::cerr << "Failed to load move.mp3" << std::endl;
    }
    if (!captureBuffer.loadFromFile("capture.mp3")) {
        std::cerr << "Failed to load capture.mp3" << std::endl;
    }

    moveSound.setBuffer(moveBuffer);
    captureSound.setBuffer(captureBuffer);
}

bool ChessGame::shouldRotateBoard() const {
    if (!autoRotateBoard) {
        return manualRotateBoard;
    }
    // Auto-rotate: White sees board normally, Black sees it rotated
    return (currentTurn == Color::Black);
}

void ChessGame::drawBoard() {
    sf::RectangleShape square(sf::Vector2f(100, 100));
    bool rotateBoard = shouldRotateBoard();

    for (int row = 0; row < 8; row++) {
        for (int col = 0; col < 8; col++) {
            int drawX = col;  // X position stays the same
            int drawY = rotateBoard ? row : 7 - row;  // FIXED: Corrected Y mapping

            square.setPosition(drawX * 100, drawY * 100);
            bool isLightSquare = (col + row) % 2 == 0;
            square.setFillColor(isLightSquare ? sf::Color(240, 217, 181) : sf::Color(181, 136, 99));
            window.draw(square);
        }
    }
}

void ChessGame::drawMenu() {
    window.clear(sf::Color(50, 50, 50));

    // Check if font is loaded
    if (font.getInfo().family.empty()) {
        // Fallback: Draw simple rectangles for menu items
        std::cout << "Drawing fallback menu (no font loaded)" << std::endl;

        // Title area
        sf::RectangleShape titleRect(sf::Vector2f(400, 80));
        titleRect.setPosition(200, 150);
        titleRect.setFillColor(sf::Color(100, 100, 100));
        titleRect.setOutlineThickness(2);
        titleRect.setOutlineColor(sf::Color::White);
        window.draw(titleRect);

        // Menu items as rectangles
        for (size_t i = 0; i < menuItems.size(); i++) {
            sf::RectangleShape menuRect(sf::Vector2f(300, 60));
            menuRect.setPosition(250, 300 + i * 80);

            if (i == selectedMenuItem) {
                menuRect.setFillColor(sf::Color(150, 150, 0)); // Yellow-ish for selected
            }
            else {
                menuRect.setFillColor(sf::Color(80, 80, 80));
            }

            menuRect.setOutlineThickness(2);
            menuRect.setOutlineColor(sf::Color::White);
            window.draw(menuRect);
        }

        // Instructions rectangle
        sf::RectangleShape instructRect(sf::Vector2f(600, 40));
        instructRect.setPosition(100, 650);
        instructRect.setFillColor(sf::Color(60, 60, 60));
        instructRect.setOutlineThickness(1);
        instructRect.setOutlineColor(sf::Color(200, 200, 200));
        window.draw(instructRect);

        return;
    }

    // Normal text-based menu (when font is loaded)
    // Title
    sf::Text title;
    title.setFont(font);
    title.setString("SFML Chess");
    title.setCharacterSize(72);
    title.setFillColor(sf::Color::White);
    title.setPosition(400 - title.getGlobalBounds().width / 2, 150);
    window.draw(title);

    // Menu items
    for (size_t i = 0; i < menuItems.size(); i++) {
        sf::Text menuText;
        menuText.setFont(font);
        menuText.setString(menuItems[i]);
        menuText.setCharacterSize(36);

        if (i == selectedMenuItem) {
            menuText.setFillColor(sf::Color::Yellow);
        }
        else {
            menuText.setFillColor(sf::Color::White);
        }

        menuText.setPosition(400 - menuText.getGlobalBounds().width / 2, 300 + i * 80);
        window.draw(menuText);
    }

    // Instructions
    sf::Text instructions;
    instructions.setFont(font);
    instructions.setString("Use UP/DOWN arrows to navigate, ENTER to select, or click with mouse");
    instructions.setCharacterSize(20);
    instructions.setFillColor(sf::Color(200, 200, 200));
    instructions.setPosition(400 - instructions.getGlobalBounds().width / 2, 650);
    window.draw(instructions);
}

void ChessGame::handleMenuClick(sf::Vector2i mousePos) {
    // Check if font is loaded for proper text bounds, otherwise use rectangle bounds
    if (font.getInfo().family.empty()) {
        // Fallback: Check rectangle bounds
        for (size_t i = 0; i < menuItems.size(); i++) {
            sf::FloatRect bounds(250, 300 + i * 80, 300, 60);
            if (bounds.contains(mousePos.x, mousePos.y)) {
                selectedMenuItem = i;
                handleKeyPress(sf::Keyboard::Enter);
                return;
            }
        }
        return;
    }

    // Normal text-based click detection
    for (size_t i = 0; i < menuItems.size(); i++) {
        sf::Text menuText;
        menuText.setFont(font);
        menuText.setString(menuItems[i]);
        menuText.setCharacterSize(36);
        menuText.setPosition(400 - menuText.getGlobalBounds().width / 2, 300 + i * 80);

        sf::FloatRect bounds = menuText.getGlobalBounds();
        if (bounds.contains(mousePos.x, mousePos.y)) {
            selectedMenuItem = i;
            handleKeyPress(sf::Keyboard::Enter);
            return;
        }
    }
}

void ChessGame::handleKeyPress(sf::Keyboard::Key key) {
    // Toggle manual board rotation (R key)
    if (key == sf::Keyboard::R && menuState == MenuState::InGame) {
        if (autoRotateBoard) {
            // Switch to manual mode
            autoRotateBoard = false;
            manualRotateBoard = shouldRotateBoard(); // Keep current rotation state
            std::cout << "Manual board rotation mode: " << (manualRotateBoard ? "MIRRORED" : "NORMAL") << std::endl;
        }
        else {
            // Toggle manual rotation
            manualRotateBoard = !manualRotateBoard;
            std::cout << "Manual board rotation: " << (manualRotateBoard ? "MIRRORED" : "NORMAL") << std::endl;
        }
    }

    // Toggle auto-rotation mode (A key)
    if (key == sf::Keyboard::A && menuState == MenuState::InGame) {
        autoRotateBoard = !autoRotateBoard;
        if (autoRotateBoard) {
            std::cout << "Auto board rotation: ENABLED (mirrors with each turn)" << std::endl;
        }
        else {
            std::cout << "Auto board rotation: DISABLED (manual control with R key)" << std::endl;
        }
    }

    if (menuState == MenuState::MainMenu) {
        switch (key) {
        case sf::Keyboard::Up:
            selectedMenuItem = (selectedMenuItem - 1 + menuItems.size()) % menuItems.size();
            std::cout << "Selected menu item: " << selectedMenuItem << " (" << menuItems[selectedMenuItem] << ")" << std::endl;
            break;
        case sf::Keyboard::Down:
            selectedMenuItem = (selectedMenuItem + 1) % menuItems.size();
            std::cout << "Selected menu item: " << selectedMenuItem << " (" << menuItems[selectedMenuItem] << ")" << std::endl;
            break;
        case sf::Keyboard::Enter:
            std::cout << "Activating menu item: " << menuItems[selectedMenuItem] << std::endl;
            switch (selectedMenuItem) {
            case 0: // Play Game
                std::cout << "\n=== Starting Game ===\n";
                menuState = MenuState::InGame;
                resetGame();
                break;
            case 1: // Quit
                std::cout << "Quitting game...\n";
                window.close();
                break;
            }
            break;
        case sf::Keyboard::Escape:
            window.close();
            break;
        default:
            break;
        }
    }
    else if (menuState == MenuState::InGame) {
        switch (key) {
        case sf::Keyboard::Escape:
            std::cout << "\nReturning to main menu...\n";
            menuState = MenuState::MainMenu;
            selectedMenuItem = 0;
            break;
        default:
            break;
        }
    }
}

void ChessGame::resetGame() {
    // Reset game state
    isPieceSelected = false;
    currentTurn = Color::White;
    gameState = GameState::Playing;
    whiteKingMoved = false;
    blackKingMoved = false;
    whiteRookKingsideMoved = false;
    whiteRookQueensideMoved = false;
    blackRookKingsideMoved = false;
    blackRookQueensideMoved = false;

    // Reset rotation settings
    autoRotateBoard = true;
    manualRotateBoard = false;

    moveRecorder.reset();

    // Reinitialize board
    initializeBoard();
    loadTextures();

    std::cout << "White to move first." << std::endl;
    std::cout << "Features:" << std::endl;
    std::cout << "- All piece movements" << std::endl;
    std::cout << "- Castling (king and rook must not have moved)" << std::endl;
    std::cout << "- Check detection and prevention" << std::endl;
    std::cout << "- Checkmate and stalemate detection" << std::endl;
    std::cout << "- Pawn promotion to Queen" << std::endl;
    std::cout << "- Auto board mirroring (press A to toggle, R for manual control)" << std::endl;
    std::cout << "Click on a piece to select it, then click on a destination square to move." << std::endl;
    std::cout << "Press ESC to return to main menu." << std::endl << std::endl;
}

bool ChessGame::isValidMove(sf::Vector2i from, sf::Vector2i to) const {
    if (!isInBounds(from) || !isInBounds(to) || from == to) return false;

    ChessPiece* movingPiece = board[from.y][from.x];
    ChessPiece* targetPiece = board[to.y][to.x];

    if (movingPiece == nullptr) return false;
    if (targetPiece != nullptr && targetPiece->getColor() == movingPiece->getColor()) return false;

    // Check if move would leave king in check
    if (wouldBeInCheck(from, to, movingPiece->getColor())) return false;

    return movingPiece->isValidMove(from, to, board);
}

bool ChessGame::isPathClear(sf::Vector2i from, sf::Vector2i to) const {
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

bool ChessGame::canCastle(Color color, bool kingside) const {
    int row = (color == Color::White) ? 0 : 7;
    int kingCol = 4;
    int rookCol = kingside ? 7 : 0;
    ChessPiece* king = board[row][kingCol];
    ChessPiece* rook = board[row][rookCol];

    // Check if king has moved
    if (king == nullptr || king->getHasMoved()) {
        std::cout << (color == Color::White ? "White" : "Black") << " king has already moved - cannot castle" << std::endl;
        return false;
    }

    // Check if rook has moved
    if (rook == nullptr || rook->getType() != PieceType::Rook || rook->getHasMoved()) {
        std::cout << (color == Color::White ? "White" : "Black") << " " << (kingside ? "kingside" : "queenside") << " rook has moved - cannot castle" << std::endl;
        return false;
    }

    // Check if king is in check
    if (isInCheck(color)) {
        std::cout << "Cannot castle while in check" << std::endl;
        return false;
    }

    // Check if path is clear and king doesn't pass through check
    int step = kingside ? 1 : -1;
    for (int col = kingCol + step; col != rookCol; col += step) {
        if (board[row][col] != nullptr) {
            std::cout << "Path not clear for castling" << std::endl;
            return false;
        }
        if (isSquareAttacked({ col, row }, oppositeColor(color))) {
            std::cout << "King would pass through check - cannot castle" << std::endl;
            return false;
        }
    }

    // Check if destination square is attacked
    sf::Vector2i kingDestination = { kingCol + 2 * step, row };
    if (isSquareAttacked(kingDestination, oppositeColor(color))) {
        std::cout << "King would be in check after castling" << std::endl;
        return false;
    }

    return true;
}

bool ChessGame::isInCheck(Color color) const {
    sf::Vector2i kingPos = findKing(color);
    if (kingPos.x == -1) return false; // King not found
    return isSquareAttacked(kingPos, oppositeColor(color));
}

bool ChessGame::isSquareAttacked(sf::Vector2i square, Color byColor) const {
    for (int row = 0; row < 8; row++) {
        for (int col = 0; col < 8; col++) {
            ChessPiece* piece = board[row][col];
            if (piece != nullptr && piece->getColor() == byColor) {
                sf::Vector2i from = { col, row };

                // Special case for pawns (they attack diagonally)
                if (piece->getType() == PieceType::Pawn) {
                    int direction = (piece->getColor() == Color::White) ? 1 : -1;
                    if (square.y == row + direction && abs(square.x - col) == 1) {
                        return true;
                    }
                }
                // For other pieces, use their validation method
                else if (piece->isValidMove(from, square, board)) {
                    return true;
                }
            }
        }
    }
    return false;
}

sf::Vector2i ChessGame::findKing(Color color) const {
    for (int row = 0; row < 8; row++) {
        for (int col = 0; col < 8; col++) {
            ChessPiece* piece = board[row][col];
            if (piece != nullptr && piece->getType() == PieceType::King && piece->getColor() == color) {
                return { col, row };
            }
        }
    }
    return { -1, -1 };
}

bool ChessGame::wouldBeInCheck(sf::Vector2i from, sf::Vector2i to, Color color) const {
    // Make temporary move
    ChessPiece* originalTarget = board[to.y][to.x];
    ChessPiece* movingPiece = board[from.y][from.x];

    // Simulate move
    const_cast<ChessGame*>(this)->board[to.y][to.x] = movingPiece;
    const_cast<ChessGame*>(this)->board[from.y][from.x] = nullptr;

    bool inCheck = isInCheck(color);

    // Restore board
    const_cast<ChessGame*>(this)->board[from.y][from.x] = movingPiece;
    const_cast<ChessGame*>(this)->board[to.y][to.x] = originalTarget;

    return inCheck;
}

std::vector<sf::Vector2i> ChessGame::getValidMoves(sf::Vector2i position) const {
    std::vector<sf::Vector2i> moves;
    for (int y = 0; y < 8; y++) {
        for (int x = 0; x < 8; x++) {
            if (isValidMove(position, { x, y })) {
                moves.emplace_back(x, y);
            }
        }
    }
    return moves;
}

std::vector<sf::Vector2i> ChessGame::getAllValidMoves(Color color) const {
    std::vector<sf::Vector2i> allMoves;
    for (int row = 0; row < 8; row++) {
        for (int col = 0; col < 8; col++) {
            if (board[row][col] != nullptr && board[row][col]->getColor() == color) {
                auto pieceMoves = getValidMoves({ col, row });
                allMoves.insert(allMoves.end(), pieceMoves.begin(), pieceMoves.end());
            }
        }
    }
    return allMoves;
}

void ChessGame::updateGameState() {
    bool inCheck = isInCheck(currentTurn);
    auto validMoves = getAllValidMoves(currentTurn);

    if (validMoves.empty()) {
        gameState = inCheck ? GameState::Checkmate : GameState::Stalemate;

        if (gameState == GameState::Checkmate) {
            std::cout << "\n*** CHECKMATE! " << (currentTurn == Color::White ? "Black" : "White") << " wins! ***\n";
        }
        else {
            std::cout << "\n*** STALEMATE! The game is a draw. ***\n";
        }
    }
    else {
        GameState previousState = gameState;
        gameState = inCheck ? GameState::Check : GameState::Playing;

        if (gameState == GameState::Check && previousState != GameState::Check) {
            std::cout << "\n*** CHECK! " << (currentTurn == Color::White ? "White" : "Black") << " king is in check! ***\n";
        }
    }
}

void ChessGame::performCastling(sf::Vector2i kingFrom, sf::Vector2i kingTo) {
    bool kingside = (kingTo.x > kingFrom.x);
    int row = kingFrom.y;
    int rookFromCol = kingside ? 7 : 0;
    int rookToCol = kingside ? 5 : 3;

    // Move rook
    board[row][rookToCol] = board[row][rookFromCol];
    board[row][rookFromCol] = nullptr;
    board[row][rookToCol]->setHasMoved(true);
    board[row][rookToCol]->getSprite().setPosition(rookToCol * 100 + 50, row * 100 + 50);

    std::cout << "Castling performed: " << (kingside ? "Kingside" : "Queenside") << std::endl;
}

void ChessGame::movePiece(sf::Vector2i from, sf::Vector2i to) {
    std::cout << "Moving from (" << from.x << "," << from.y << ") to (" << to.x << "," << to.y << ")\n";
    ChessPiece* movingPiece = board[from.y][from.x];

    bool isCapture = (board[to.y][to.x] != nullptr);
    char movingPieceChar = moveRecorder.pieceTypeToChar(movingPiece->getType());
    moveRecorder.logMove(movingPieceChar, from, to, isCapture);

    // Handle special moves
    bool isCastling = (movingPiece->getType() == PieceType::King && abs(to.x - from.x) == 2);

    // Print move to console
    std::cout << "Move: " << (movingPiece->getColor() == Color::White ? "White " : "Black ");
    switch (movingPiece->getType()) {
    case PieceType::King: std::cout << "King"; break;
    case PieceType::Queen: std::cout << "Queen"; break;
    case PieceType::Rook: std::cout << "Rook"; break;
    case PieceType::Bishop: std::cout << "Bishop"; break;
    case PieceType::Knight: std::cout << "Knight"; break;
    case PieceType::Pawn: std::cout << "Pawn"; break;
    default: break;
    }

    if (isCapture) {
        captureSound.play();
    }
    else {
        moveSound.play();
    }

    std::cout << " from (" << from.x << "," << from.y << ") to (" << to.x << "," << to.y << ")";
    if (board[to.y][to.x] != nullptr) {
        std::cout << " (captures)";
    }
    if (isCastling) {
        std::cout << " (castling)";
    }
    std::cout << std::endl;

    // Setting hasMoved flag BEFORE executing the move
    movingPiece->setHasMoved(true);

    // Delete captured piece
    delete board[to.y][to.x];

    // Execute move
    board[to.y][to.x] = movingPiece;
    board[from.y][from.x] = nullptr;
    board[to.y][to.x]->getSprite().setPosition(to.x * 100 + 50, to.y * 100 + 50);

    // Handle special moves
    if (isCastling) {
        performCastling(from, to);
    }

    // Handle pawn promotion (simplified - always promote to queen)
    ChessPiece* movedPiece = board[to.y][to.x];

    if (movedPiece->getType() == PieceType::Pawn) {
        if ((movedPiece->getColor() == Color::White && to.y == 7) ||
            (movedPiece->getColor() == Color::Black && to.y == 0)) {

            Color pieceColor = movedPiece->getColor();
            delete movedPiece;
            board[to.y][to.x] = createPiece(PieceType::Queen, pieceColor);

            // Update sprite for promoted piece
            sf::Vector2u textureSize = piecesTexture.getSize();
            int pieceWidth = textureSize.x / 6;
            int pieceHeight = textureSize.y / 2;
            int spriteX = 3 * pieceWidth; // Queen sprite
            int spriteY = (pieceColor == Color::Black) ? 0 : pieceHeight;

            board[to.y][to.x]->setTexture(piecesTexture, spriteX, spriteY, pieceWidth, pieceHeight);
            board[to.y][to.x]->getSprite().setPosition(to.x * 100 + 50, to.y * 100 + 50);

            std::cout << "*** PAWN PROMOTION! Promoted to Queen ***" << std::endl;
        }
    }
}

void ChessGame::switchTurn() {
    currentTurn = (currentTurn == Color::White) ? Color::Black : Color::White;

    // Print turn information with rotation status
    std::cout << "Turn: " << (currentTurn == Color::White ? "White" : "Black");
    if (autoRotateBoard) {
        std::cout << " (Board auto-mirrored for " << (currentTurn == Color::White ? "White" : "Black") << ")";
    }
    std::cout << std::endl;
}

void ChessGame::handleMouseClick(sf::Vector2i mousePos) {
    int x = mousePos.x / 100;
    int y = mousePos.y / 100;

    bool rotateBoard = shouldRotateBoard();
    if (rotateBoard) {
        // When board is rotated, screen coordinates match board coordinates
        // No transformation needed
    }
    else {
        // When board is normal, invert Y coordinate
        y = 7 - y;
    }

    sf::Vector2i boardPos(x, y);

    if (menuState == MenuState::MainMenu) {
        handleMenuClick(mousePos);
        return;
    }

    if (!isInBounds(boardPos)) {
        isPieceSelected = false;
        return;
    }

    if (!isPieceSelected) {
        if (board[boardPos.y][boardPos.x] != nullptr &&
            board[boardPos.y][boardPos.x]->getColor() == currentTurn) {
            selectedPosition = boardPos;
            isPieceSelected = true;

            std::cout << "Selected " << (currentTurn == Color::White ? "White " : "Black ");
            switch (board[boardPos.y][boardPos.x]->getType()) {
            case PieceType::King: std::cout << "King"; break;
            case PieceType::Queen: std::cout << "Queen"; break;
            case PieceType::Rook: std::cout << "Rook"; break;
            case PieceType::Bishop: std::cout << "Bishop"; break;
            case PieceType::Knight: std::cout << "Knight"; break;
            case PieceType::Pawn: std::cout << "Pawn"; break;
            default: break;
            }
            std::cout << " at (" << boardPos.x << "," << boardPos.y << ")";
            if (board[boardPos.y][boardPos.x]->getHasMoved()) {
                std::cout << " (has moved)";
            }
            else {
                std::cout << " (hasn't moved)";
            }
            std::cout << std::endl;
        }
    }
    else {
        if (isValidMove(selectedPosition, boardPos)) {
            movePiece(selectedPosition, boardPos);
            switchTurn();
            updateGameState();
        }
        isPieceSelected = false;
    }
}

void ChessGame::drawPieces() {
    bool rotateBoard = shouldRotateBoard();

    for (int y = 0; y < 8; y++) {
        for (int x = 0; x < 8; x++) {
            if (board[y][x] != nullptr) {
                int drawX = x;  // X position stays the same
                int drawY = rotateBoard ? y : 7 - y;  // FIXED: Corrected Y mapping
                board[y][x]->getSprite().setPosition(drawX * 100 + 50, drawY * 100 + 50);
                window.draw(board[y][x]->getSprite());
            }
        }
    }
}

void ChessGame::drawSelection() {
    bool rotateBoard = shouldRotateBoard();

    if (isPieceSelected) {
        // FIXED: Corrected Y coordinate mapping
        int drawX = selectedPosition.x;  // X stays the same
        int drawY = rotateBoard ? selectedPosition.y : 7 - selectedPosition.y;  // Corrected Y mapping

        // Draw green dot highlight for selected square
        sf::CircleShape dotHighlight(10);
        dotHighlight.setFillColor(sf::Color::Green);
        dotHighlight.setPosition(drawX * 100 + 40, drawY * 100 + 40);
        window.draw(dotHighlight);

        // Draw yellow rectangle highlight for selected piece
        sf::RectangleShape rectHighlight(sf::Vector2f(100, 100));
        rectHighlight.setFillColor(sf::Color(255, 255, 0, 128));
        rectHighlight.setPosition(drawX * 100, drawY * 100);
        window.draw(rectHighlight);

        // Highlight valid moves with circles
        auto validMoves = getValidMoves(selectedPosition);
        for (const auto& move : validMoves) {
            int moveX = move.x;  // X stays the same
            int moveY = rotateBoard ? move.y : 7 - move.y;  // FIXED: Corrected Y mapping

            sf::CircleShape moveCircle(20);
            moveCircle.setFillColor(sf::Color(0, 255, 0, 128));
            moveCircle.setPosition(moveX * 100 + 30, moveY * 100 + 30);
            window.draw(moveCircle);
        }
    }

    // Highlight king if in check
    if (gameState == GameState::Check || gameState == GameState::Checkmate) {
        sf::Vector2i kingPos = findKing(currentTurn);
        if (kingPos.x != -1) {
            int kingDrawX = kingPos.x;  // X stays the same
            int kingDrawY = rotateBoard ? kingPos.y : 7 - kingPos.y;  // FIXED: Corrected Y mapping

            sf::RectangleShape checkHighlight(sf::Vector2f(100, 100));
            checkHighlight.setPosition(kingDrawX * 100, kingDrawY * 100);
            checkHighlight.setFillColor(sf::Color(255, 0, 0, 128));
            window.draw(checkHighlight);
        }
    }
}

bool ChessGame::isInBounds(sf::Vector2i pos) const {
    return pos.x >= 0 && pos.x < 8 && pos.y >= 0 && pos.y < 8;
}

Color ChessGame::oppositeColor(Color color) const {
    return (color == Color::White) ? Color::Black : Color::White;
}