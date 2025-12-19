#pragma once

#include <grpcpp/grpcpp.h>
#include <grpcpp/support/interceptor.h>
#include <grpcpp/support/server_interceptor.h>
#include <grpcpp/security/server_credentials.h>
#include <memory>
#include <string>
#include <vector>

#include "interceptors/logger.hpp"

class Server {
public:
    // Change: Accept a vector of services
    explicit Server(std::string server_address, 
                    std::vector<std::shared_ptr<grpc::Service>> services, 
                    std::string service_name = "LabyrinthGameServer");
    
    void Start();
    void Stop();
    void Wait();

private:
    std::unique_ptr<grpc::Server> server_;
    std::vector<std::shared_ptr<grpc::Service>> services_; // Change to vector
    std::string server_address_;
    std::string service_name_;

    std::vector<std::unique_ptr<grpc::experimental::ServerInterceptorFactoryInterface>> interceptor_creators_;
};