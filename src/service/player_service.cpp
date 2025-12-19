#include "service/player_service.hpp"

PlayerService::PlayerService(std::shared_ptr<GameManager> game) : game_(game) {}

Status PlayerService::GetPlayerStatus(ServerContext* context, const cm::EmptyMessage* request, ps::PlayerStatusResponse* response) {
    response->set_score(game_->getScore());
    response->set_health_points(game_->getHealth());
    *(response->mutable_position()) = game_->getPlayerPosition();
    return Status::OK;
}

Status PlayerService::RegisterMove(ServerContext* context, const ps::MoveRequest* request, ps::MoveResponse* response) {
    player::MoveResult result = game_->movePlayer(request->direction());
    response->set_result(result);
    return Status::OK;
}