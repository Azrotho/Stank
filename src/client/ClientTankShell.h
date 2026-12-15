#ifndef STANK_PLAYER_H
#define STANK_PLAYER_H
#include <cmath>
#include <gf/Sprite.h>
#include <gf/Texture.h>

class ClientTankShell {
	public:
		ClientTankShell(float x, float y, float rotation);

		void move(float dt);

		float getX() const;
		float getY() const;
		float getRotation() const;
    void setRotation(float newRotation);
		void setX(float newX);
		void setY(float newY);

	private :
		void setSprite(float posX, float posY, float rad,float scale);

		float x = 200;
		float y = 200;
		float rot = 0;

		gf::Texture texture;
		gf::Sprite sprite;

};


#endif //STANK_PLAYER_H
