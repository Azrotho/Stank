#ifndef STANK_CLIENT_TANK_SHELL_H
#define STANK_CLIENT_TANK_SHELL_H
#include <cmath>
#include <gf/Id.h>
#include <gf/Sprite.h>
#include <gf/Texture.h>

class ClientTankShell {
	public:
		ClientTankShell(gf::Id, float x, float y, float rotation, const gf::Texture& texture);

		void move(float dt);

		float getX() const;
		gf::Id getId() const;
		float getY() const;
		float getOrientation() const;
		gf::Sprite& getSprite();
    void setOrientation(float newOrientation);
		void setX(float newX);
		void setY(float newY);
		void setId(gf::Id newId);
		void setSprite(float scale, float rotation);

	private :
		float x = 200;
		float y = 200;
		float rot = 0;
		gf::Id id;

		gf::Sprite sprite;

};


#endif //STANK_CLIENT_TANK_SHELL_H
