#ifndef STANK_SERVER_TANK_SHELL_H
#define STANK_SERVER_TANK_SHELL_H
#include <cmath>
#include <gf/Sprite.h>
#include <gf/Texture.h>
#include <gf/Id.h>

class ServerTankShell {
	public:
		ServerTankShell(gf::Id id, float x, float y, float rotation,float tankDamages, gf::Id newIdOwner);

		void move(float dt);

		float getX() const;
		float getY() const;
		float getRotation() const;
		float getSpeed() const;
        float getDamages() const;

        void setRotation(float newRotation);
        void setX(float newX);
        void setY(float newY);
        void setDamages(float tankDamages);

		void toDestroy();
		bool isDestructible() const;

		gf::Id getId() const;
		gf::Id getOwner() const;

		void setId(gf::Id newId);
		void setOwner(gf::Id newOwner);

	private :
		float x = 200;
		float y = 200;
		float rot = 0;

		gf::Id id;
		gf::Id idOwner;

		float speed = 0.2f;
        
    float damages=0.0f;
		float distanceToMake=300.0f;
		float distanceMade=0.0f;

		bool destroyMePlease = false;
};


#endif //STANK_SERVER_TANK_SHELL_H
