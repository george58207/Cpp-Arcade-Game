#pragma once
#include "box.h"
#include "gameobject.h"
#include <sgg/graphics.h>



class Projectile : public GameObject, public Box 
{

protected:
	
	graphics::Brush m_brush_arrow;
	graphics::Brush m_brush_arrow_debug;

	std::string sprite_left;
	std::string sprite_right;

	std::vector<std::string> m_red_arrow_left;
	std::vector<std::string> m_red_arrow_right;

	float m_velocity = 10.f;
	float m_pos_x = 0.f;
	float m_pos_y = 0.f;

	bool m_redArrows = false;

public:

	Box m_arrow_hitbox;

	enum Direction { LEFT, RIGHT };
	Direction m_direction = RIGHT; //arxikopoihsh tou arrow direction

	bool m_hit_registered = false; // flag an to arrow xtyphsei ton player

	Projectile(Direction direction, float velocity, float pos_x, float pos_y, bool redArrows = false) : m_direction(direction), m_velocity(velocity), m_pos_x(pos_x), m_pos_y(pos_y), m_redArrows(redArrows) {}
	
	
	void update(float dt) override;
	void init() override;
	void draw() override;

	bool isOutOfBounds() const;
	void deleteProjectile();

	void debugDraw();


	virtual ~Projectile() {};


};