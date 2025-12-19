#pragma once
#include <grpcpp/grpcpp.h>
#include <grpcpp/support/status.h>
#include <grpcpp/server_context.h>

#include "protofiles/player.grpc.pb.h"
#include "protofiles/player.pb.h"

#include "google/protobuf/map.h"
#include<unordered_map>
#include<vector>
#include<string>
#include<mutex>
#include<chrono>
#include<time.h>
#include<thread>

#include "protofiles/player.pb.h"
#include "protofiles/common.pb.h"
#include "game/game_manager.hpp"

namespace ps = player;
namespace cm = common;

using grpc::ServerContext;
using grpc::Status;

class PlayerService final : public ps::PlayerService::Service 
{
public:
    explicit PlayerService(std::shared_ptr<GameManager> game);

    Status GetPlayerStatus(ServerContext* context, const cm::EmptyMessage* request, ps::PlayerStatusResponse* response) override;
    
    Status RegisterMove(ServerContext* context, const ps::MoveRequest* request, ps::MoveResponse* response) override;

private:
    std::shared_ptr<GameManager> game_;
};