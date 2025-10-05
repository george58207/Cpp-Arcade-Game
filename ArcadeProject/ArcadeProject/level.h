#pragma once                   //note: oi exthroi einai meros tou level epeidh mazi me.. 
#include "gameobject.h"        //..neo level exoume kai neous exthrous
#include <sgg/graphics.h>
#include <list>
#include "box.h"
#include "projectile.h"

class Level : public GameObject
{
	
	graphics::Brush m_brush_background;
	graphics::Brush m_text_brush;
	graphics::Brush m_brush_block_debug;

	graphics::Brush m_win_condition_text;
	graphics::Brush m_death_text;
	graphics::Brush m_lvl_name_text;
	graphics::Brush m_stage_clear_text;



	float m_center_x = 5.0f;
	float m_center_y = 5.0f;

	std::vector<Box> m_blocks;
	
	std::vector<GameObject*> m_static_objects;
	
	std::list<GameObject*> m_dynamic_objects; //lista me dynamic antikeimena, edw tha mpoyn oi enemies

	std::string m_name;
	std::string sprite_text;


	bool m_victorySoundPlayed = false; // Flag gia to an epaikse to win condition sound

	void checkCollisions();

	bool checkAllEnemiesDead();

public:
	void update(float dt) override;
	void init() override;
	void draw() override;
	
	std::string getName() const { return m_name; }

	Level(const std::string& name = "Level0") : m_name(name) {} // arxikopoihsh m_name
	~Level();

	bool m_allEnemiesDead = false;

	

protected:
	void debugDrawBlock();


};
