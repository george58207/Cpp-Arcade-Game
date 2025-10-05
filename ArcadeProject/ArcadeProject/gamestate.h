#pragma once 
#include <string>
#include <sgg/graphics.h>
#include "level.h"

class GameState {
private:
	std::string m_asset_path = "assets\\";

	// diastaseis window
	float m_canvas_width = 16.f; 
	float m_canvas_height = 9.f;

	static GameState* m_unique_instance;
	GameState();

	class GameObject* m_player = nullptr;   //arxikopoihsh m_player ws gameobject pointer gia polymorphikh klhsh
	class Level* m_current_level = nullptr;
	class Level* m_level_1 = nullptr;
	class Level* m_level_2 = nullptr;

	float lvl_change_timer = 0.0f;

public:

	bool m_debugging = false;

	virtual void init();
	virtual void draw();
	virtual void update(float dt);
	static GameState* getInstance();
	~GameState();

	const float getCanvasWidth() { return m_canvas_width; } 
	const float getCanvasHeight() { return m_canvas_height; }



	std::string getAssetDir();
	std::string getFullAssetPath(const std::string& asset);
	
	class Level* getCurrentLevel() { return m_current_level; }
	
	std::string getCurrentLevelName() {
		return m_current_level ? m_current_level->getName() : "No Level";
	}


	class GameObject* getPlayer() { return m_player; }//get player obj
};