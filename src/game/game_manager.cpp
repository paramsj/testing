#include "game/game_manager.hpp"
#include <algorithm>

GameManager::GameManager(uint32_t width, uint32_t height) 
    : width_(width), height_(height), player_x_(0), player_y_(0), health_(100), score_(0) {
    initializeMap();
}

void GameManager::initializeMap() {
    grid_.assign(height_, std::vector<Tile>(width_, Tile::EMPTY));
    // Simple logic: add some walls and coins
    for (uint32_t i = 0; i < height_; ++i) {
        for (uint32_t j = 0; j < width_; ++j) {
            if ((i + j) % 5 == 0) grid_[i][j] = Tile::WALL;
            else if ((i + j) % 7 == 0) grid_[i][j] = Tile::COIN;
        }
    }
    grid_[height_-1][width_-1] = Tile::EXIT; // Win condition
    grid_[0][0] = Tile::EMPTY; // Starting position
}

common::Position GameManager::getPlayerPosition() {
    std::lock_guard<std::mutex> lock(mutex_);
    common::Position pos;
    pos.set_position_x(player_x_);
    pos.set_position_y(player_y_);
    return pos;
}

player::MoveResult GameManager::movePlayer(const std::string& direction) {
    std::lock_guard<std::mutex> lock(mutex_);
    if (health_ == 0) return player::MoveResult::PLAYER_DEAD;

    int next_x = player_x_, next_y = player_y_;
    if (direction == "U") next_y--;
    else if (direction == "D") next_y++;
    else if (direction == "L") next_x--;
    else if (direction == "R") next_x++;

    // Boundary check
    if (next_x < 0 || next_x >= (int)width_ || next_y < 0 || next_y >= (int)height_) {
        return player::MoveResult::FAILURE;
    }

    Tile target = grid_[next_y][next_x];
    if (target == Tile::WALL) {
        health_ = (health_ > 10) ? health_ - 10 : 0;
        return (health_ == 0) ? player::MoveResult::PLAYER_DEAD : player::MoveResult::FAILURE;
    }

    player_x_ = next_x;
    player_y_ = next_y;

    if (target == Tile::COIN) {
        score_ += 10;
        grid_[next_y][next_x] = Tile::EMPTY;
    } else if (target == Tile::EXIT) {
        return player::MoveResult::VICTORY;
    }

    return player::MoveResult::SUCCESS;
}

Tile GameManager::getTileAt(uint32_t x, uint32_t y) {
    std::lock_guard<std::mutex> lock(mutex_);
    if (x >= width_ || y >= height_) return Tile::WALL;
    return grid_[y][x];
}

void GameManager::destroyTile(uint32_t x, uint32_t y) {
    std::lock_guard<std::mutex> lock(mutex_);
    if (x < width_ && y < height_ && grid_[y][x] == Tile::WALL) {
        grid_[y][x] = Tile::EMPTY;
    }
}

uint32_t GameManager::getWidth() const { 
    return width_; 
}

uint32_t GameManager::getHeight() const { 
    return height_; 
}

uint32_t GameManager::getScore() const { 
    std::lock_guard<std::mutex> lock(mutex_);
    return score_; 
}

uint32_t GameManager::getHealth() const { 
    std::lock_guard<std::mutex> lock(mutex_);
    return health_; 
}