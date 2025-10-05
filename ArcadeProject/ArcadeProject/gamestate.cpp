#include "gamestate.h"
#include "level.h"
#include "player.h"
#include <thread>
#include <chrono>
#include "gameobject.h"

GameState::GameState()
{
    m_asset_path = "C:\\Users\\georg\\source\\repos\\ArcadeProject\\bin\\assets\\";// directory path (!!DIAFORETIKO GIA KATHE PC!!)
}


void GameState::init()
{	
	// dhmioyrgia twn 2 level
	m_level_1 = new Level("Level1"); 
	m_level_2 = new Level("Level2");
	

	m_current_level = m_level_1;
	m_current_level->init();

	// dhmioyrgia toy player
	m_player = new Player("Player1");
	m_player->init();

	graphics::preloadBitmaps(getAssetDir());



}	

void GameState::draw()
{
	if (!m_current_level)
		return;

	m_current_level->draw();
}

void GameState::update(float dt)
{
	if (dt > 500)// an o xronos einai pano apo 500ms mhn kaneis tipota
		return;

	float sleep_time = std::max(0.0f, 17.0f - dt);

	std::this_thread::sleep_for(std::chrono::duration<float, std::milli>(sleep_time));

	// reset player hp kai player position otan allaksei to level
	if (m_current_level->m_allEnemiesDead) {
		lvl_change_timer += dt;
		if (lvl_change_timer > 3000.f) { //3000.f dt = 3 seconds
			if (m_current_level == m_level_1) {
				m_current_level = m_level_2;
				m_current_level->init();
				Player* player_obj = dynamic_cast<Player*>(getPlayer());
				player_obj->m_health = 5.f;
				player_obj->m_pos_x = 8.4f;
				player_obj->m_pos_y = 8.0f;
			}
		}
	}


	if (!m_current_level)
		return;

	m_current_level->update(dt);

	m_debugging = graphics::getKeyState(graphics::SCANCODE_0); // otan menei krathmeto to '0' show debugMode
}

GameState* GameState::getInstance()
{		
	if (m_unique_instance == nullptr)
		m_unique_instance = new GameState();

	return m_unique_instance;
}



GameState::~GameState()
{
	if (m_player)
		delete m_player;
	if (m_current_level)
		delete m_current_level;
}

std::string GameState::getAssetDir()
{
	return m_asset_path;
}

std::string GameState::getFullAssetPath(const std::string& asset)
{
	return m_asset_path + asset;
}


GameState* GameState::m_unique_instance = nullptr;

