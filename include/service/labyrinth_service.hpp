#pragma once
#include <grpcpp/grpcpp.h>
#include <grpcpp/support/status.h>
#include <grpcpp/server_context.h>

#include "protofiles/labyrinth.grpc.pb.h"
#include "protofiles/labyrinth.pb.h"


#include "google/protobuf/map.h"
#include<unordered_map>
#include<vector>
#include<string>
#include<mutex>
#include<chrono>
#include<time.h>
#include<thread>


#include "protofiles/common.pb.h"
#include "game/game_manager.hpp"

namespace ls = labyrinth;
namespace cm = common;

using grpc::ServerContext;
using grpc::ServerWriter;
using grpc::ServerReader;
using grpc::Status;

class LabyrinthService final : public ls::LabyrinthService::Service 
{
public:
    explicit LabyrinthService(std::shared_ptr<GameManager> game);

    // Matches your boilerplate style with 'override'
    Status GetLabyrinthInfo(ServerContext* context, const cm::EmptyMessage* request, ls::LabyrinthInfoResponse* response) override;
    
    // Server-side streaming (Returns a stream of positions)
    Status Revelio(ServerContext* context, const ls::RevelioRequest* request, ServerWriter<cm::Position>* writer) override;
    
    // Client-side streaming (Receives a stream of bombarda targets)
    Status Bombarda(ServerContext* context, ServerReader<ls::BombardaRequest>* reader, cm::EmptyMessage* response) override;

private:
    std::shared_ptr<GameManager> game_;
};
