#include <iostream>
#include <memory>
#include <string>
#include <vector>
#include <sstream>

#include <grpcpp/grpcpp.h>
#include "protofiles/labyrinth.grpc.pb.h"
#include "protofiles/player.grpc.pb.h"
#include "protofiles/common.pb.h"

using namespace std;

class LabyrinthClient {
public:
    LabyrinthClient(shared_ptr<grpc::Channel> channel)
        : lab_stub_(labyrinth::LabyrinthService::NewStub(channel)),
          play_stub_(player::PlayerService::NewStub(channel)) {}

    // 1. Labyrinth Info
    void GetInfo() {
        common::EmptyMessage request;
        labyrinth::LabyrinthInfoResponse response;
        grpc::ClientContext context;

        grpc::Status status = lab_stub_->GetLabyrinthInfo(&context, request, &response);
        if (status.ok()) {
            cout << "Labyrinth Dimensions: " << response.width() << "x" << response.height() << endl;
        } else {
            cout << "RPC failed: " << status.error_message() << endl;
        }
    }

    // 2. Player Status
    void GetStatus() {
        common::EmptyMessage request;
        player::PlayerStatusResponse response;
        grpc::ClientContext context;

        grpc::Status status = play_stub_->GetPlayerStatus(&context, request, &response);
        if (status.ok()) {
            cout << "Score: " << response.score() 
                 << " | Health: " << response.health_points() 
                 << " | Position: (" << response.position().position_x() 
                 << "," << response.position().position_y() << ")" << endl;
        }
    }

    // 3. Move
    void Move(string dir) {
        player::MoveRequest request;
        request.set_direction(dir);
        player::MoveResponse response;
        grpc::ClientContext context;

        grpc::Status status = play_stub_->RegisterMove(&context, request, &response);
        if (status.ok()) {
            if (response.result() == player::MoveResult::VICTORY) cout << "YOU WON!" << endl;
            else if (response.result() == player::MoveResult::FAILURE) cout << "Move failed (Wall or Border)!" << endl;
            else if (response.result() == player::MoveResult::PLAYER_DEAD) cout << "GAME OVER!" << endl;
            else cout << "Moved successfully." << endl;
        }
    }

    // 4. Revelio (Server Streaming)
    void Revelio(uint32_t x, uint32_t y, string type) {
        labyrinth::RevelioRequest request;
        request.mutable_target_position()->set_position_x(x);
        request.mutable_target_position()->set_position_y(y);
        request.set_tile_type(type);
        
        grpc::ClientContext context;
        common::Position pos;
        unique_ptr<grpc::ClientReader<common::Position>> reader(lab_stub_->Revelio(&context, request));

        cout << "Revelio found tiles at: ";
        while (reader->Read(&pos)) {
            cout << "(" << pos.position_x() << "," << pos.position_y() << ") ";
        }
        cout << endl;
    }

    // 5. Bombarda (Client Streaming)
    void Bombarda(vector<pair<uint32_t, uint32_t>> targets) {
        grpc::ClientContext context;
        common::EmptyMessage response;
        unique_ptr<grpc::ClientWriter<labyrinth::BombardaRequest>> writer(lab_stub_->Bombarda(&context, &response));

        for (auto& t : targets) {
            labyrinth::BombardaRequest req;
            req.mutable_target_position()->set_position_x(t.first);
            req.mutable_target_position()->set_position_y(t.second);
            if (!writer->Write(req)) break;
        }
        writer->WritesDone();
        grpc::Status status = writer->Finish();
        if (status.ok()) cout << "Bombarda cast successfully!" << endl;
    }

private:
    unique_ptr<labyrinth::LabyrinthService::Stub> lab_stub_;
    unique_ptr<player::PlayerService::Stub> play_stub_;
};

int main() {
    LabyrinthClient client(grpc::CreateChannel("0.0.0.0:50055", grpc::InsecureChannelCredentials()));
    string line, cmd;

    while (true) {
        cout << "\nAvailable commands:\n1. labyrinth_info\n2. player_status\n3. move [U|D|L|R]\n4. revelio [X] [Y] [TileType]\n5. bombarda [X1] [Y1] [X2] [Y2] [X3] [Y3]\n6. exit\n> ";
        getline(cin, line);
        stringstream ss(line);
        ss >> cmd;

        if (cmd == "exit") break;
        if (cmd == "labyrinth_info") client.GetInfo();
        else if (cmd == "player_status") client.GetStatus();
        else if (cmd == "move") { string d; ss >> d; client.Move(d); }
        else if (cmd == "revelio") { uint32_t x, y; string t; ss >> x >> y >> t; client.Revelio(x, y, t); }
        else if (cmd == "bombarda") {
            vector<pair<uint32_t, uint32_t>> targets;
            uint32_t x, y;
            while (ss >> x >> y) targets.push_back({x, y});
            client.Bombarda(targets);
        }
    }
    return 0;
}