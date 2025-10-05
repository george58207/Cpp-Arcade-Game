#include "projectile.h"
#include "gamestate.h"
#include "util.h"
#include <sgg/graphics.h>

void Projectile::update(float dt)
{
	float delta_time = dt / 1000.0f;
	
	// diaforopoihsh logikhs gia lvl1(kanonika) arrows, kai lvl2(red spinning arrows) poy exoyn animations
	if (!m_redArrows) {
		if (m_direction == LEFT) {
			m_pos_x -= delta_time * m_velocity;
			m_arrow_hitbox = { m_pos_x - 0.35f, m_pos_y, m_width - 0.7f, m_height };
		}
		else if (m_direction == RIGHT) {
			m_pos_x += delta_time * m_velocity;
			m_arrow_hitbox = { m_pos_x + 0.35f, m_pos_y, m_width - 0.7f, m_height };
		}
	}
	else {
		if (m_direction == LEFT) {
			m_pos_x -= delta_time * m_velocity;
			m_arrow_hitbox = { m_pos_x - 0.5f, m_pos_y, m_width - 0.7f, m_height};
		}
		else if (m_direction == RIGHT) {
			m_pos_x += delta_time * m_velocity;
			m_arrow_hitbox = { m_pos_x + 0.5f, m_pos_y, m_width - 0.7f, m_height};
		}
	}

}

void Projectile::init()
{
	m_hit_registered = false;

	m_brush_arrow.fill_opacity = 1.0f;
	m_brush_arrow.outline_opacity = 0.0f;

	sprite_left = m_state->getFullAssetPath("Archer\\arrow_left.png");
	sprite_right = m_state->getFullAssetPath("Archer\\arrow_right.png");
	
	// diastaseis twn arrows
	m_width = 0.9;
	m_height = 0.1;

	
	// left sprites gia red arrows
	m_red_arrow_left.push_back(m_state->getFullAssetPath("spinningarrow\\left\\arrleft1.png"));
	m_red_arrow_left.push_back(m_state->getFullAssetPath("spinningarrow\\left\\arrleft2.png"));
	m_red_arrow_left.push_back(m_state->getFullAssetPath("spinningarrow\\left\\arrleft3.png"));
	m_red_arrow_left.push_back(m_state->getFullAssetPath("spinningarrow\\left\\arrleft4.png"));

	//right sprites gia red arrows
	m_red_arrow_right.push_back(m_state->getFullAssetPath("spinningarrow\\right\\arrright1.png"));
	m_red_arrow_right.push_back(m_state->getFullAssetPath("spinningarrow\\right\\arrright2.png"));
	m_red_arrow_right.push_back(m_state->getFullAssetPath("spinningarrow\\right\\arrright3.png"));
	m_red_arrow_right.push_back(m_state->getFullAssetPath("spinningarrow\\right\\arrright4.png"));

}

void Projectile::draw()
{
	int s_move = 0;

	// diaforopoihsh tou draw analogws ton typo arrow (red || !red) kai thn kateythinsi
	if (!m_redArrows) {
		if (m_direction == LEFT) {
			m_brush_arrow.texture = sprite_left;
		}
		else if (m_direction == RIGHT) {
			m_brush_arrow.texture = sprite_right;
		}
		graphics::drawRect(m_pos_x, m_pos_y, m_width, m_height, m_brush_arrow); 
	}
	else {
		s_move = static_cast<int>(fmodf(m_pos_x * 5.f, m_red_arrow_left.size()));
		if (m_direction == LEFT) {
			m_brush_arrow.texture = m_red_arrow_left[s_move];
		}
		else if (m_direction == RIGHT) {
			m_brush_arrow.texture = m_red_arrow_right[s_move];
		}
		graphics::drawRect(m_pos_x, m_pos_y, m_width * 1.5f, m_height * 3.f, m_brush_arrow); 
	}

	
}




void Projectile::debugDraw() {

	m_brush_arrow_debug.fill_opacity = 0.1f;
	SETCOLOR(m_brush_arrow_debug.fill_color, 1.f, 0.2f, 0.2f);
	SETCOLOR(m_brush_arrow_debug.outline_color, 1.f, 0.2f, 0.2f);
	
	graphics::drawRect(m_arrow_hitbox.m_pos_x, m_arrow_hitbox.m_pos_y, m_arrow_hitbox.m_width, m_arrow_hitbox.m_height, m_brush_arrow_debug);
	
}


