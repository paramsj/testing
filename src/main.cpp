#include <iostream>
#include <memory>
#include <vector>
#include <csignal>
#include <condition_variable>

#include "config/config.hpp"
#include "server/server.hpp"
#include "game/game_manager.hpp"
#include "service/labyrinth_service.hpp"
#include "service/player_service.hpp"

// Global pointer for graceful shutdown via signals
std::unique_ptr<Server> g_server = nullptr;
bool shutdown_requested = false;
std::mutex shutdown_mutex;
std::condition_variable shutdown_cv;

void handle_signal(int signal) {
    std::cout << "\nSignal received: " << strsignal(signal) << std::endl;
    shutdown_requested = true;
    shutdown_cv.notify_one();   
}

int main() {
    try {
        // 1. Setup signal handling (SIGINT for Ctrl+C)
        std::signal(SIGINT, handle_signal);
        std::signal(SIGTERM, handle_signal);

        // 2. Load Configuration (Host and Port)
        Config config = Config::New();
        std::string server_address = config.host + ":" + config.port;

        // 3. Initialize the shared Game Engine (e.g., a 10x10 labyrinth)
        auto game_engine = std::make_shared<GameManager>(10, 10);

        // 4. Initialize Services and give them the shared engine
        auto lab_service = std::make_shared<LabyrinthService>(game_engine);
        auto play_service = std::make_shared<PlayerService>(game_engine);

        // 5. Group services into a vector for the Server class
        std::vector<std::shared_ptr<grpc::Service>> services = {
            std::static_pointer_cast<grpc::Service>(lab_service),
            std::static_pointer_cast<grpc::Service>(play_service)
        };

        // 6. Create and Start the Server
        g_server = std::make_unique<Server>(server_address, services, "LabyrinthGameServer");

        // 7. Background thread for graceful shutdown
        std::thread shutdown_thread([&]() {
            std::unique_lock<std::mutex> lock(shutdown_mutex);
            shutdown_cv.wait(lock, [&]() { return shutdown_requested; });
            g_server->Stop();
        });

        g_server->Start();
        g_server->Wait(); // Blocks here until shutdown

        if (shutdown_thread.joinable()) {
            shutdown_thread.join();
        }

    } catch (const std::exception &e) {
        std::cerr << "Server Error: " << e.what() << std::endl;
        return 1;
    } 
    return 0;
}