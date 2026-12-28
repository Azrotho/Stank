//
// Created by azrotho on 09/10/2026.
//
#include <cinttypes>
#include <gf/Event.h>
#include <gf/Font.h>
#include <gf/RenderWindow.h>
#include <gf/Sprite.h>
#include <gf/Text.h>
#include <gf/Texture.h>
#include <gf/Window.h>
#include <gf/Action.h>
#include <gf/ViewContainer.h>
#include <gf/Views.h>
#include <gf/Tmx.h>
#include <gf/Paths.h>
#include <iostream>
#include <random>
#include <gf/Random.h>
#include <cmath>

#include "common/Constants.h"

#include "client/ClientNetwork.h"
#include "client/ClientTankShell.h"
#include "client/Player.h"
#include "common/LayersMaker.h"

int main() {

    gf::ViewContainer views;

    gf::TmxLayers tmxLayers;

    gf::ExtendView view;
    view.setCenter(gf::Vector2f(0, 0));
    view.setSize(gf::Vector2f(1280, 720));

    views.addView(view);


    //set les touches :
    gf::Action rotateLeft("RotateLeft");
    rotateLeft.setContinuous();
    rotateLeft.addScancodeKeyControl(gf::Scancode::A);
    rotateLeft.addKeycodeKeyControl(gf::Keycode::Left);

    gf::Action rotateRight("RotateRight");
    rotateRight.setContinuous();
    rotateRight.addScancodeKeyControl(gf::Scancode::D);
    rotateRight.addKeycodeKeyControl(gf::Keycode::Right);

    gf::Action moveForward("moveForward");
    moveForward.setContinuous();
    moveForward.addScancodeKeyControl(gf::Scancode::W);
    moveForward.addKeycodeKeyControl(gf::Keycode::Up);

    gf::Action moveBackward("moveBackward");
    moveBackward.setContinuous();
    moveBackward.addScancodeKeyControl(gf::Scancode::S);
    moveBackward.addKeycodeKeyControl(gf::Keycode::Down);

    gf::Action shoot("shoot");
    shoot.setContinuous();
    shoot.addScancodeKeyControl(gf::Scancode::Space);


    gf::ActionContainer actions;
    actions.addAction(rotateLeft);
    actions.addAction(rotateRight);
    actions.addAction(moveForward);
    actions.addAction(moveBackward);
    actions.addAction(shoot);


    float tickTimeAccumulator = 0.0f;

    std::cout << "Hello, World Client!" << std::endl;

    ClientNetwork networking;
    networking.start();

    gf::Window window("Stank", { 1280, 720 });

    views.setInitialFramebufferSize(window.getFramebufferSize());

    gf::RenderWindow renderer(window);
    renderer.clear(gf::Color::White);


    gf::Font font("DroidSans.ttf");
    gf::Texture tankTexture("sprite/PNG/default/tank_red.png");
    gf::Texture shellTexture("sprite/PNG/Retina/shotThin.png");

    if (!tmxLayers.loadFromFile("map/map.tmx")) {
        return EXIT_FAILURE;
    }

    LayersMaker orthogonalMaker;
    orthogonalMaker.resources.addSearchDir(gf::Paths::getBasePath());
    orthogonalMaker.resources.addSearchDir(gf::Paths::getCurrentPath());
    tmxLayers.visitLayers(orthogonalMaker);

    std::map<gf::Id, Player> players;
    std::map<gf::Id, ClientTankShell> shells;

    gf::Id myID = 0;

    gf::Text text("Hello gf!", font, 50);
    text.setColor(gf::Color4f(0.0f,0.0f,0.0f,1.0f));
    text.setPosition({ 100, 100 });

    gf::Clock clock;

    while (window.isOpen()) {
        // Process events
        float dt = clock.restart().asSeconds();

        // Envoyer packet ClientMove tout les 30tps (1 / 30)
        tickTimeAccumulator += dt;

        gf::Event event;
        while (window.pollEvent(event)) {
            actions.processEvent(event);
            switch (event.type) {
                case gf::EventType::Closed:
                    window.close();
                    networking.stop();
                    break; // TODO: Séparer input & update
                default:
                    break;
            }
        }

        if (networking.m_isConnected.load()) {
            text.setString("Connexion OK");
        } else {
            text.setString("Connexion KO");
        }

        //if (tickTimeAccumulator >= TICK_TIME) {
            if (networking.m_isConnected.load()) {
                gf::Packet packet;
                while (networking.queue.poll(packet)) {
                    switch (packet.getType()) {
                        case ServerHello::type: {
                            ServerHello serverHello;
                            serverHello = packet.as<ServerHello>();
                            //gf::Log::info("Received ServerHello packet from server %s", serverHello.name.c_str());
                            myID = serverHello.id;
                            break;
                        }
                        case ServerTankUpdate::type: {
                            ServerTankUpdate serverTankUpdate;
                            serverTankUpdate = packet.as<ServerTankUpdate>();
                            if (players.find(serverTankUpdate.id) != players.end()) {
                                Player *player = &players.find(serverTankUpdate.id)->second;
                                player->setX(serverTankUpdate.x);
                                player->setY(serverTankUpdate.y);
                                player->setOrientation(serverTankUpdate.rot);
                                //gf::Log::info("%f %f %f \n", player->getX(), player->getY(), player->getOrientation());
                            } else {
                                Player player(serverTankUpdate.x,serverTankUpdate.y,serverTankUpdate.rot, tankTexture);
                                players.insert({serverTankUpdate.id, std::move(player)});
                                //gf::Log::info("Salut");
                            }
                            break;
                        }
                        case ServerPlayerDisconnect::type: {
                            ServerPlayerDisconnect serverPlayerDisconnect;
                            serverPlayerDisconnect = packet.as<ServerPlayerDisconnect>();
                            players.erase(serverPlayerDisconnect.id);
                            break;
                        }
                        case ServerShellUpdate::type: {
                            ServerShellUpdate serverShellUpdate;
                            serverShellUpdate = packet.as<ServerShellUpdate>();
                            if (shells.find(serverShellUpdate.id) != shells.end()) {
                                ClientTankShell *clientTankShell = &shells.find(serverShellUpdate.id)->second;
                                clientTankShell->setX(serverShellUpdate.x);
                                clientTankShell->setY(serverShellUpdate.y);
                                clientTankShell->setOrientation(serverShellUpdate.rot);
                            } else {
                                ClientTankShell clientTankShell = ClientTankShell(serverShellUpdate.id, serverShellUpdate.x, serverShellUpdate.y, serverShellUpdate.rot, shellTexture);
                                shells.insert({serverShellUpdate.id, std::move(clientTankShell)});
                            }
                            break;
                        }
                        case ServerShellDestroy::type: {
                            ServerShellDestroy serverShellDestroy;
                            serverShellDestroy = packet.as<ServerShellDestroy>();
                            shells.erase(serverShellDestroy.id);
                            break;
                        }
                        default:
                            gf::Log::info("Received packet of unknown type from server\n");
                            break;
                    }
                }

            if (tickTimeAccumulator >= TICK_TIME) {
                TankControls controls;
                controls.forward = moveForward.isActive();
                controls.backward = moveBackward.isActive();
                controls.left = rotateLeft.isActive();
                controls.right = rotateRight.isActive();
                controls.action = shoot.isActive() ? Action::Shoot : Action::Neutral; 
                networking.send(ClientMove{controls});
                tickTimeAccumulator = 0.0f;
            }
        }

        actions.reset();

        // Draw the entities
        renderer.clear();

        for (auto& layer : orthogonalMaker.layers) {
            layer.setScale(4.0f);
            renderer.draw(layer);
        }

        renderer.setView(view);

        for (auto& [id, player] : players) {
            float spriteRot = (player.getOrientation()-90.0f)* (M_PI/180.0f);
            player.setSprite(player.getX(),player.getY(),spriteRot,2.0f);
            if (id == myID) {
                view.setCenter(gf::Vector2f(player.getX(),player.getY()));
            }
            renderer.draw(player.getSprite());
        }
        for (auto& [id, shell] : shells) {
            float spriteRot = (shell.getOrientation()+90.0f)* (M_PI/180.0f);
            shell.setSprite(1.0f, spriteRot);
            renderer.draw(shell.getSprite());
        }
        renderer.draw(text);
        renderer.display();

    }
    return 0;
}
