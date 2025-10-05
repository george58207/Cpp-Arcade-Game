#pragma once

#include "gameobject.h"
#include "box.h"
#include <sgg/graphics.h>

class Player : public GameObject, public Box
{
	// kanonika brushes
	graphics::Brush m_brush_player;
	graphics::Brush m_brush_hpbar1;
	graphics::Brush m_brush_hpbar2;
	graphics::Brush m_death_text;

	//debug brushes
	graphics::Brush m_brush_player_debug;
	graphics::Brush m_brush_attack_debug;
	
	//vectors gia ta .pngs twn animations
	std::vector<std::string> m_sprites_right;
	std::vector<std::string> m_sprites_left;

	std::vector<std::string> m_sprites_idle_right;
	std::vector<std::string> m_sprites_idle_left;

	std::vector<std::string> m_sprites_attack_left;
	std::vector<std::string> m_sprites_attack_right;

	std::vector<std::string> m_sprites_hurt_left;
	std::vector<std::string> m_sprites_hurt_right;

	std::vector<std::string> m_sprites_death_left;
	std::vector<std::string> m_sprites_death_right;



	//attack animation variables
	bool m_is_attacking = false;   
	float m_attack_timer = 0.0f;   
	float m_attack_cooldown = 1.5f; // cooldown se seconds
	int m_attack_frame = 0;         
	float m_attack_frame_duration = 0.1f; 
	float k_timer = 0.f;
	bool m_hitbox_triggered = false;

	// gethit animation variables
	int m_gethit_frame = 0;
	float m_gethit_timer = 0.0f;
	float m_gethit_frame_duration = 0.1f;

	
	//xeirismos death
	bool death_flag = true;
	int m_death_frame = 0;              
	float m_death_timer = 0.0f;         
	float m_death_frame_duration = 0.15f;
	bool m_death_animation_finished = false; 

	
public:
	Player(std::string name) : GameObject(name) {}

	float m_idle_time = 0.0f;
	float velocity = 5.f;
	int m_idle_frame = 0;

	void update(float dt) override;
	void init() override;
	void draw() override;

	bool m_isAlive = true;
	float m_health = 5.f;
	bool m_hit_registered = false;

	enum Direction { LEFT, RIGHT };
	Direction m_lastDirection = RIGHT; //arxikopoihsh tou direction poy koitaei o player

	//hitbox kai attack
	Box getAttackHitbox() const { return m_attack_hitbox; }
	bool isHitboxActive() const { return m_hitbox_active; }

	Box m_attack_hitbox; 
	bool m_hitbox_active = false; 
	const float max_health = 5.f;
	

protected:
	void debugDraw();
};