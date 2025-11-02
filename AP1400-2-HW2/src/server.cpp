#include "server.h"
#include "client.h"
#include "crypto.h"
#include <iostream>
#include <random>
#include <stdexcept>

std::vector<std::string> pending_trxs;

Server::Server() : clients {}{}

std::string get_four_random_digit() {
    static std::random_device rd;
    static std::mt19937 gen(rd());
    std::uniform_int_distribution<int> dist(0, 9);
    std::string digits{};
    for (int i = 0; i < 4; i++) {
        digits += std::to_string(dist(gen));
    }
    return digits;
}

std::shared_ptr<Client> Server::add_client(std::string id) {
    static std::random_device rd;
    static std::mt19937 gen(rd());
    std::uniform_int_distribution<int> dist(0, 9);

    for (const auto& client : clients) {
        if (client.first->get_id() == id) {
            id += get_four_random_digit();
        }
    }

    std::shared_ptr<Client> client = std::make_shared<Client>(id, *this);
    clients.insert({client, 5.0});
    return client;
}

std::shared_ptr<Client> Server::get_client(std::string id) const {
    for (const auto& client : clients) {
        if (client.first->get_id() == id) {
            return client.first;
        }
    }
    return nullptr;
}

double Server::get_wallet(std::string id) const {
    for (const auto& client : clients) {
        if (client.first->get_id() == id) {
            return client.second;
        }
    }
    throw std::logic_error("Invalid id");
}

bool Server::parse_trx(std::string trx, std::string& sender, std::string& receiver, double& value) {
    std::vector<std::string> tokens;
    size_t start = 0, end = trx.find('-');
    
    while (end != std::string::npos) {
        tokens.push_back(trx.substr(start, end - start));
        start = end + 1;
        end = trx.find('-', start);
    }
    tokens.push_back(trx.substr(start));
    if (tokens.size() != 3) {
        throw std::runtime_error("Invalid trx");
    }

    sender = tokens[0];
    receiver = tokens[1];
    value = std::stod(tokens[2]);
    return true;
}

bool Server::add_pending_trx(std::string trx, std::string signature) const{
    std::string sender{}, receiver{};
    double value{};
    if (!parse_trx(trx, sender, receiver, value)) {
        return false;
    }
    
    for (auto& client : clients) {
        if (client.first->get_id() == sender) {
            if (client.second < value || !crypto::verifySignature(client.first->get_publickey(), trx, signature)) {
                return false;
            }
            pending_trxs.push_back(trx);
            return true;
        }
    }
    return false;
}

bool three_zeros_row(std::string topTenSubstring) {
    int dp[10] = {0};
    for (int i = 0; i < 10; i++) {
        if (i == 0) {
            dp[i] = topTenSubstring[i] == '0' ? 1 : 0;
            continue;
        }
        dp[i] = topTenSubstring[i] == '0' ? dp[i - 1] + 1 : 0;
        if (dp[i] == 3) {
            return true;;
        }
    }
    return false;
}

size_t Server::mine() {
    std::string mempool{};
    for (const auto& pending_trx : pending_trxs) {
        mempool += pending_trx;
    }

    bool find_nonce = false;
    size_t success_nounse;
    while (!find_nonce) {
        for (auto& client : clients) {
            std::string mempool_back = mempool;
            success_nounse = client.first->generate_nonce();
            mempool_back += std::to_string(success_nounse);
            std::string hash{crypto::sha256(mempool_back)};
            if (three_zeros_row(hash.substr(0, 10))) {
                find_nonce = true;
                client.second += 6.25;
                std::cout << "success id of miner is: " << client.first->get_id() << std::endl;
                break;
            }
        }
    }

    for (const auto& pending_trx : pending_trxs) {
        std::string sender{}, receiver{};
        double value{};
        if (parse_trx(pending_trx, sender, receiver, value)) {
            clients.at(get_client(sender)) -= value;
            clients.at(get_client(receiver)) += value;
        }
    }

    pending_trxs.clear();
    return success_nounse;
}