//
// Created by artaxe on 14/11/2026.
//

#include "ClientTankShell.h"
#include "../common/Constants.h"

#include <gf/Transform.h>
//branchez vous liste d'initialisation, ça sauve des vies à ce qu'il parait
//https://www.reddit.com/r/Cplusplus/comments/10z8e5e/what_is_the_difference_between_the_member/?tl=fr
ClientTankShell::ClientTankShell(gf::Id id, float cx,float cy, float crot, const gf::Texture& texture) : sprite(texture){
    setX(cx);
    setY(cy);
    setId(id);
    setOrientation(crot);
}

/******************************
/
/ GETTERS ET SETTERS
/
******************************/

void ClientTankShell::setX(float newX){x=newX;}
void ClientTankShell::setY(float newY){y=newY;}
void ClientTankShell::setOrientation(float newOrientation){rot=newOrientation;}
void ClientTankShell::setId(gf::Id newId){id=newId;}

void ClientTankShell::setSprite(float scale, float rotation){
    sprite.setPosition({x,y});
    sprite.setScale(scale);
    sprite.setRotation(rotation);
    sprite.setAnchor(gf::Anchor::Center);
}

float ClientTankShell::getX() const{ return x;}
float ClientTankShell::getY() const {return y;};
float ClientTankShell::getOrientation() const{return rot;};
gf::Sprite& ClientTankShell::getSprite() {return sprite;}
