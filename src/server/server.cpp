#include "server/server.hpp"
#include <iostream>

// Update the constructor to initialize the vector of services
Server::Server(std::string server_address, std::vector<std::shared_ptr<grpc::Service>> services, std::string service_name)
    : server_address_(server_address), services_(services), service_name_(service_name)
{
    this->interceptor_creators_.emplace_back(std::make_unique<LoggerInterceptorFactory>());
}

void Server::Start() {
    grpc::ServerBuilder builder;
    
    builder.AddListeningPort(this->server_address_, grpc::InsecureServerCredentials());

    if (!this->interceptor_creators_.empty()) {
        builder.experimental().SetInterceptorCreators(std::move(this->interceptor_creators_));
    }

    // New Logic: Register all services in the vector
    for (auto& service : this->services_) {
        builder.RegisterService(service.get());
    }

    this->server_ = builder.BuildAndStart();
    
    if (this->server_) {
        std::cout << this->service_name_ << " started and listening on " << this->server_address_ << std::endl;
    } else {
        std::cerr << "Failed to start " << this->service_name_ << "!" << std::endl;
    }
}

void Server::Wait() {
    if (this->server_) {
        this->server_->Wait();
    }
}

void Server::Stop() {
    if (this->server_) {
        std::cout << this->service_name_ << " shutting down..." << std::endl;
        this->server_->Shutdown();
        std::cout << this->service_name_ << " shutdown complete!" << std::endl;
    }
}