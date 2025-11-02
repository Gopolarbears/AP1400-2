#include "client.h"
#include "server.h"
#include "crypto.h"
#include <string>
#include <iostream>
#include <random>
#include <limits>

Client::Client(std::string id, const Server& server) : id{id}, server{&server}{
    crypto::generate_key(public_key, private_key);
}

std::string Client::get_id() const {
    return id;
}

std::string Client::get_publickey() const {
    return public_key;
}

double Client::get_wallet() const{
    return server->get_wallet(id);
}

std::string Client::sign(std::string txt) const {
    return crypto::signMessage(private_key, txt);
}

bool Client::transfer_money(std::string receiver, double value) const{
    if (server->get_client(receiver) == nullptr) {
        return false;
    }
    std::string trx{};
    trx = id + "-" + receiver + "-" + std::to_string(value);
    std::string signature = sign(trx);
    if (server->add_pending_trx(trx, signature)) {
        return true;
    }
    return false;
}

size_t Client::generate_nonce() const{
    static std::random_device rd;
    static std::mt19937 gen(rd());
    std::uniform_int_distribution<size_t> dist(0, std::numeric_limits<size_t>::max());
    return dist(gen);
}
