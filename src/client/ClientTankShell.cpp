//
// Created by artaxe on 14/11/2026.
//

#include "ClientTankShell.h"
#include "../common/Constants.h"

#include <gf/Transform.h>
//branchez vous liste d'initialisation, ça sauve des vies à ce qu'il parait
//https://www.reddit.com/r/Cplusplus/comments/10z8e5e/what_is_the_difference_between_the_member/?tl=fr
ServerTankShell::ServerTankShell(float cx,float cy, float crot): texture("sprite/PNG/Retina/shotThin.png"), sprite(texture){
    setX(cx);
    setY(cy);
    setRotation(crot);
}

/******************************
/
/ GETTERS ET SETTERS
/
******************************/

void ServerTankShell::setX(float newX){x=newX;}
void ServerTankShell::setY(float newY){y=newY;}
void ServerTankShell::setRotation(float newRotation){rot=newRotation;}

void ServerTankShell::setSprite(float posX,float posY, float rad, float scale){
    sprite.setPosition({posX,posY});
    sprite.setScale(scale);
    sprite.setRotation(rad);
    sprite.setAnchor(gf::Anchor::Center);
}

float ServerTankShell::getX() const{ return x;}
float ServerTankShell::getY() const {return y;};
float ServerTankShell::getRotation() const{return rot;};
