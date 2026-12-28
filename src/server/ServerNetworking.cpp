//
// Created by shirocku on 20/10/2026.
//

#include "ServerNetworking.h"

#include <csignal>
#include <stdexcept>
#include <cinttypes>

#include "../common/Protocol.h"
#include <gf/TcpListener.h>
#include <gf/Log.h>

#include "ServerUtility.h"
#include "../common/Constants.h"

ServerNetworking::ServerNetworking(gf::Random& random , b2WorldId worldId)
: m_random(random)
, m_listener(Service)
, m_b2WorldId(worldId)
{
    if (!m_listener) {
        throw std::runtime_error("Can not start listener.");
    }
    m_selector.addSocket(m_listener);
    gf::Log::info("(SERVER) Waiting for connections on port %s...\n", Service);
}

void ServerNetworking::run() {
    static constexpr gf::Time Timeout = gf::seconds(1);
    while (g_running){
        auto status = m_selector.wait(Timeout);

        if (status == gf::SocketSelectorStatus::Timeout) {
            continue;
        }

        if (status == gf::SocketSelectorStatus::Error) {
            gf::Log::error("(SERVER) An error occurred in the selector. Stopping the server...\n");
            break;
        }

        std::vector<gf::Id> purgatory; // Pour stocker les clients à purger
        for (auto& kv :m_players) {
            auto& player = kv.second;

            if (m_selector.isReady(player.socket)) {
                gf::Packet packet;
                switch (player.socket.recvPacket(packet)) {
                    case gf::SocketStatus::Data:
                        switch (packet.getType()) {
                            case ClientDisconnect::type:
                                gf::Log::info("(SERVER) {%" PRIX64 "} Disconnected.\n", player.id);
                                purgatory.push_back(player.id);
                                break;
                            default:
                                queue.push({player.id, std::move(packet)});
                                break;
                        }
                        break;

                    case gf::SocketStatus::Error:
                        gf::Log::error("(SERVER) {%" PRIX64 "} Error receiving data.\n", player.id);
                        break;
                    case gf::SocketStatus::Close:
                        gf::Log::info("(SERVER) {%" PRIX64 "} Socket closed.\n", player.id);
                        purgatory.push_back(player.id);
                        break;
                    case gf::SocketStatus::Block:
                        assert(false);
                        break;
                }
            }
        }

        if (m_selector.isReady(m_listener)) {
            gf::TcpSocket socket = m_listener.accept();
            if (!socket)continue;

            gf::Id id = ServerUtility::generateId();

            int randomX = m_random.get().computeUniformInteger(0, 400);
            int randomY = m_random.get().computeUniformInteger(0, 400);

            ServerPlayer playerInstance(randomX,randomY,0,m_b2WorldId);
            playerInstance.id = id;
            playerInstance.socket = std::move(socket);
            playerInstance.name = ServerUtility::generateRandomName();

            playerInstance.send(ServerHello{playerInstance.id, playerInstance.name});

            for (auto &players : m_players) {
                players.second.send(ServerPlayerConnect{players.second.id, players.second.name});
            }

            auto res = m_players.emplace(id, std::move(playerInstance));
            assert(res.second);
            auto& player = res.first->second;//TODO à comprendre
            m_selector.addSocket(player.socket);
            //TODO ajouter le joueur au ServerLobby

            gf::Log::info("(SERVER) {%" PRIX64 "} Connected.\n", player.id);
        }

        if (!purgatory.empty()) {
            for (auto idPurgatory : purgatory) {
                auto it = m_players.find(idPurgatory);
                assert(it != m_players.end());
                auto& playerPurgatory = it->second;
                m_selector.removeSocket(playerPurgatory.socket);
                //TODO retirer le joueur du ServerLobby
                m_players.erase(it);
                for (auto &player : m_players) {
                    player.second.send(ServerPlayerDisconnect{playerPurgatory.id});
                }
            }
        }
    }
}

void ServerNetworking::signalHandler(int sig) {
    assert(sig == SIGINT);
    g_running = false;
}


std::atomic_bool ServerNetworking::g_running(true);