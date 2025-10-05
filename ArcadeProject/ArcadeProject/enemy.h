#pragma once
#include "projectile.h"
#include "gameobject.h"
#include "box.h"
#include <sgg/graphics.h>
#include <list>

class Enemy : public GameObject, public Box
{

	graphics::Brush m_brush_enemy;
	graphics::Brush m_brush_enemy_debug;
	graphics::Brush m_brush_enemy_attack_debug;
	
	//normal enemies
	std::vector<std::string> m_sprites_left;
	std::vector<std::string> m_sprites_right;

	std::vector<std::string> m_sprites_idle_left;
	std::vector<std::string> m_sprites_idle_right;

	std::vector<std::string> m_sprites_attack_left;
	std::vector<std::string> m_sprites_attack_right;

	std::vector<std::string> m_sprites_gethit_left;
	std::vector<std::string> m_sprites_gethit_right;

	std::vector<std::string> m_sprites_death_left;
	std::vector<std::string> m_sprites_death_right;

	//red enemies
	std::vector<std::string> m_sprites_red_left;
	std::vector<std::string> m_sprites_red_right;
									  
	std::vector<std::string> m_sprites_red_idle_left;
	std::vector<std::string> m_sprites_red_idle_right;
									  
	std::vector<std::string> m_sprites_red_attack_left;
	std::vector<std::string> m_sprites_red_attack_right;
									  
	std::vector<std::string> m_sprites_red_gethit_left;
	std::vector<std::string> m_sprites_red_gethit_right;
									  
	std::vector<std::string> m_sprites_red_death_left;
	std::vector<std::string> m_sprites_red_death_right;

	bool m_is_attacking = false;
	
	// attack variables
	float m_attack_timer = 0.0f;   // attack animation timer
	float m_attack_cooldown = 2.0f; // Cooldown duration se seconds
	int m_attack_frame = 0;         // current frame tou attack animation
	float m_attack_frame_duration = 0.1f; // diarkeia tou kathe frame
	
	// gethit variables
	int m_gethit_frame = 0;
	float m_gethit_timer = 0.0f;
	float m_gethit_frame_duration = 0.1f;

	//death variables
	int m_death_frame = 0;              
	float m_death_timer = 0.0f;         
	float m_death_frame_duration = 0.15f;
	bool m_death_animation_finished = false; 

public:
	Enemy(std::string name) : GameObject(name) {}

	float m_idle_time = 0.0f;
	float velocity = 5.f;
	int m_idle_frame = 0;

	void update(float dt) override;
	void init() override;
	void draw() override;

	//attacking and hp
	bool m_isAlive = true;
	float m_health = 10.f;
	bool m_hit_registered = false; // flag poy ginetai true and o player kanei attack ton enemy

	static std::list<Projectile*> m_projectile_objects; //lista me arrows

	static void removeProjectile(Projectile* projectile);

	enum Direction { LEFT, RIGHT };
	Direction m_direction = RIGHT;

protected:
	void debugDraw();

private:
	bool flag = true;
	float m_attack_interval_timer = 0.0f; 

	

};
