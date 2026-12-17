//
// Created by shirocku on 01/11/2026.
//

#include "ServerPlayer.h"
#include "../common/Constants.h"
#include <gf/Image.h>

//branchez vous liste d'initialisation, ça sauve des vies à ce qu'il parait
//https://www.reddit.com/r/Cplusplus/comments/10z8e5e/what_is_the_difference_between_the_member/?tl=fr
ServerPlayer::ServerPlayer(float cx,float cy, float crot, b2WorldId wId) : x(cx), y(cy), rot(crot) {
    x=cx;
    y=cy;
    rot=crot;

    //init de la box
    b2BodyDef bdef = b2DefaultBodyDef();
    bdef.type = b2_staticBody;
    bdef.position = b2Vec2{x, y};
    bdef.rotation = b2MakeRot(rot);
    bodyId = b2CreateBody(wId, &bdef);

    
    gf::Path path("sprite/PNG/default/tank_red.png");
    gf::Image image(path);
    gf::Vector2i size = image.getSize();
    //SCALE est la scale du sprite, 2.0f car makeBox prend la moitié des size
    float sx = size.x*SCALE/2.0f;
    float sy = size.y*SCALE/2.0f;
    box = b2MakeBox(sx,sy);

    b2ShapeDef sdef = b2DefaultShapeDef();
    sdef.enableContactEvents = true;
    shapeId = b2CreatePolygonShape(bodyId, &sdef, &box);
}

void ServerPlayer::deceleration(float dt) {
    if (speed>-10.0f && speed<10.0f){
        speed=0;
    }
    if (speed>0) speed-=(accel*dt)*5;
    if (speed<0) speed+=(accel*dt)*5;
}

//return true si le tank avance
//return false si le tank recule
bool ServerPlayer::whatDir(){
    if(speed>=0)return true;
    return false;
}

void ServerPlayer::move(bool forward,bool backward,bool right,bool left,float dt){
    bool previousDir=whatDir();
    //j'ai trouvé ceci
    //https://www.reddit.com/r/gamedev/comments/6j8ovg/acceleration_why_pos_vel_dt_vel_acc_dt/
    if(forward && !backward){
        if(speed>0){
            speed+=accel*dt;
        }else if(speed==0){
            speed=1.0f;
        }else{
            deceleration(dt);
        }
    }else if(backward && !forward){
        if(speed<0){
            speed-=accel*dt;
        }else if(speed==0){
            speed=-1.0f;
        }else{
            deceleration(dt);
        }
    }else{
        deceleration(dt);
    }
    bool currentDir=whatDir();

    //previousDir et currentDir permettent de pas juste de passer de turn=100 à turn=-100 net et c'est vachement plus sympa à jouer
    if(currentDir != previousDir) turn=0;

    if(right && !left){
        turn+=turnAccel*dt;
    }else if(left && !right) {
        turn-=turnAccel*dt;
    }else{
        turn=0;
    }

    //remise de speed à maxspeed si ça dépasse
    if (speed>maxSpeed) speed=maxSpeed;
    if (speed<-maxSpeed) speed=-maxSpeed;

    //remise de turn à maxTurn si ça dépasse
    if (turn>maxTurn) turn=maxTurn;
    if (turn<-maxTurn) turn=-maxTurn;

    //affectation de la position du tank
    float realTurn=turn;
    if(speed<0) realTurn=-realTurn;
    rot+=realTurn*dt;
    double rad = rot * (M_PI/180.0f);
    x += (float) (cos(rad)*(speed*dt));
    y += (float) (sin(rad)*(speed*dt));
    float spriteRot = (rot-90)* (M_PI/180.0f);

    reduceCooldown(dt);

    b2Body_SetTransform(bodyId, b2Vec2{x, y}, b2MakeRot(spriteRot));    
}

void ServerPlayer::reduceCooldown(float dt){
    if(cooldown>0.0f)cooldown-=dt;
    if(cooldown<0.0f)cooldown=0.0f;
}

/******************************
/
/ GETTERS ET SETTERS
/
******************************/


float ServerPlayer::getX() const{
    return x;
}

float ServerPlayer::getY() const{
    return y;
}

float ServerPlayer::getRotation() const{
    return rot;
}

void ServerPlayer::setX(float newX){
    x=newX;
}

void ServerPlayer::setY(float newY){
    y=newY;
}

void ServerPlayer::setRotation(float newRotation){
    rot=newRotation;
}

void ServerPlayer::setCooldown(){
    if(cooldown==0.0f)cooldown=reloadTime;
}

float ServerPlayer::getSpeed() const{
    return speed;
}

b2BodyId ServerPlayer::getBodyId() const{
    return bodyId;
}

b2ShapeId ServerPlayer::getShapeId() const{
    return shapeId;
}

float ServerPlayer::getCooldown() const{
    return cooldown;
}


