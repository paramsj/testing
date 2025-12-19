#include "service/labyrinth_service.hpp"

LabyrinthService::LabyrinthService(std::shared_ptr<GameManager> game) : game_(game) {}

Status LabyrinthService::GetLabyrinthInfo(ServerContext* context, const cm::EmptyMessage* request, ls::LabyrinthInfoResponse* response) {
    response->set_width(game_->getWidth());
    response->set_height(game_->getHeight());
    return Status::OK;
}

// Server Streaming: Revelio reveals all tiles of a certain type in a 3x3 area
Status LabyrinthService::Revelio(ServerContext* context, const ls::RevelioRequest* request, ServerWriter<cm::Position>* writer) {
    uint32_t tx = request->target_position().position_x();
    uint32_t ty = request->target_position().position_y();
    std::string type_str = request->tile_type(); // 'C' or 'W'

    Tile target_type = (type_str == "W") ? Tile::WALL : Tile::COIN;

    for (int dy = -1; dy <= 1; ++dy) {
        for (int dx = -1; dx <= 1; ++dx) {
            int cur_x = tx + dx;
            int cur_y = ty + dy;
            if (cur_x >= 0 && cur_y >= 0 && game_->getTileAt(cur_x, cur_y) == target_type) {
                cm::Position pos;
                pos.set_position_x(cur_x);
                pos.set_position_y(cur_y);
                writer->Write(pos); // Stream the found position back to client
            }
        }
    }
    return Status::OK;
}

// Client Streaming: Bombarda receives multiple targets and destroys them
Status LabyrinthService::Bombarda(ServerContext* context, ServerReader<ls::BombardaRequest>* reader, cm::EmptyMessage* response) {
    ls::BombardaRequest req;
    while (reader->Read(&req)) {
        game_->destroyTile(req.target_position().position_x(), req.target_position().position_y());
    }
    return Status::OK;
}