#pragma once
#include <vector>
#include <mutex>
#include <string>
#include <memory>
#include "protofiles/common.pb.h"
#include "protofiles/player.pb.h"

enum class Tile { EMPTY, WALL, COIN, EXIT };

class GameManager {
public:
    GameManager(uint32_t width, uint32_t height);

    // Ensure 'const' is at the end of these getters
    uint32_t getWidth() const;
    uint32_t getHeight() const;
    uint32_t getScore() const;
    uint32_t getHealth() const;
    
    common::Position getPlayerPosition();
    Tile getTileAt(uint32_t x, uint32_t y);
    player::MoveResult movePlayer(const std::string& direction);
    void destroyTile(uint32_t x, uint32_t y);

private:
    uint32_t width_, height_;
    std::vector<std::vector<Tile>> grid_;
    uint32_t player_x_, player_y_;
    uint32_t health_ = 100;
    uint32_t score_ = 0;
    mutable std::mutex mutex_; // 'mutable' allows locking inside const functions
    void initializeMap();
};