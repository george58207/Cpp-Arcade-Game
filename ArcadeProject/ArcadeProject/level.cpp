#include "level.h"
#include "gamestate.h"
#include "player.h"
#include "box.h"
#include "util.h"
#include <iostream>
#include "enemy.h"
#include "projectile.h"

void Level::update(float dt)
{
	if (m_state->getPlayer()->isActive())
		m_state->getPlayer()->update(dt);

	checkAllEnemiesDead();

	checkCollisions();
	

	GameObject::update(dt);
	
	for (auto p_gob : m_static_objects)
		if (p_gob) p_gob->update(dt);

	for (auto p_gob : m_dynamic_objects)
		if (p_gob) p_gob->update(dt);


	// logikh twn projectiles
	for (auto it = Enemy::m_projectile_objects.begin(); it != Enemy::m_projectile_objects.end(); ) {
		Projectile* proj = *it;

		// elegxos an to projectile vgei ektos othonis
		if (proj && ((proj->isOutOfBounds() || proj->m_hit_registered))) {
			// an true, diagrafi proj
			delete proj;

			// erase proj apo tin lista
			it = Enemy::m_projectile_objects.erase(it);
		}
		else {
			// else, update projectiles
			if (proj) {
				proj->update(dt);
			}
			++it;
		}
	}
	

}


// START twn methods gia projectile deletion

bool Projectile::isOutOfBounds() const {
	GameState* gameState = GameState::getInstance(); // Get instance
	return m_pos_x < 0 || m_pos_x > gameState->getCanvasWidth() ||
		m_pos_y < 0 || m_pos_y > gameState->getCanvasHeight();
}

void Enemy::removeProjectile(Projectile* projectile) {
	Enemy::m_projectile_objects.remove(projectile); // Remove apo thn lista
}

void Projectile::deleteProjectile() {
	Enemy::removeProjectile(this); // Remove apo thn static lista sto Enemy
	delete this; // Delete to object 
}

// END twn methods gia projectile deletion





void Level::init()
{
	// background, music, enemies, level name an eimaste sto Level 1
	if (GameState::getInstance()->getCurrentLevelName() == "Level1") {
		graphics::playMusic(m_state->getFullAssetPath("Sounds\\ForsakenBlightSoundtrack.mp3"), 0.02f, true, 0);

		m_dynamic_objects.push_back(new Enemy("EnemyLeft"));
		m_dynamic_objects.push_back(new Enemy("EnemyRight"));

		m_brush_background.outline_opacity = 0.0f;
		m_brush_background.texture = m_state->getFullAssetPath("background\\forest.png");

		m_text_brush.outline_opacity = 0.0f;
		m_text_brush.texture = m_state->getFullAssetPath("background\\controls.png");
		m_lvl_name_text.outline_opacity = 0.0f;
		m_lvl_name_text.texture = m_state->getFullAssetPath("background\\level_1.png");
	}// antistoixa gia to level 2
	else if (GameState::getInstance()->getCurrentLevelName() == "Level2") {
		graphics::playMusic(m_state->getFullAssetPath("Sounds\\ForsakenBlightSoundtrack_lvl2.ogg"), 0.02f, true, 0);

		m_dynamic_objects.push_back(new Enemy("RedEnemyLeft_lvl2"));
		m_dynamic_objects.push_back(new Enemy("EnemyLeft1_lvl2"));
		m_dynamic_objects.push_back(new Enemy("EnemyLeft2_lvl2"));
		
		m_dynamic_objects.push_back(new Enemy("RedEnemyRight_lvl2"));
		m_dynamic_objects.push_back(new Enemy("EnemyRight1_lvl2"));
		m_dynamic_objects.push_back(new Enemy("EnemyRight2_lvl2"));

		m_brush_background.outline_opacity = 0.0f;
		m_brush_background.texture = m_state->getFullAssetPath("background\\forest_lvl2.png");

		m_lvl_name_text.outline_opacity = 0.0f;
		m_lvl_name_text.texture = m_state->getFullAssetPath("background\\level_2.png");
	}



	for (auto p_gob : m_static_objects)
		if (p_gob) p_gob->init();

	for (auto p_gob : m_dynamic_objects)
		if (p_gob) p_gob->init();


	//dynamic cast gia klhsh ths init toy projectile
	for (auto& enemy : m_dynamic_objects) {
		Enemy* enemy_obj = dynamic_cast<Enemy*>(enemy);
		if (enemy_obj) {
			for (Projectile* proj : enemy_obj->m_projectile_objects) {
				if (proj) proj->init();
			}
		}
	}


	if (GameState::getInstance()->getCurrentLevelName() == "Level1") {
		m_blocks.push_back(Box(3.2f, 6.9f, 7, 4.3f));//katw aristera box
		m_blocks.push_back(Box(13.8f, 6.9f, 7, 4.2f));//katw deksia box
		m_blocks.push_back(Box(3.2f, -0.2f, 7, 4.2f));//panw aristera box
		m_blocks.push_back(Box(13.8f, -0.2f, 7, 4.2f));//panw deksia box

		m_blocks.push_back(Box(0, 3.4f, 0.3f, 3.3f));//aristera border
		m_blocks.push_back(Box(16, 3.4f, 0.3f, 3.5f));//deksia border
		m_blocks.push_back(Box(8.5f, 0, 3.8f, 0.3f));//panw border
		m_blocks.push_back(Box(8.5f, 9, 3.8f, 0.3f));//katw border	
	}
	else if (GameState::getInstance()->getCurrentLevelName() == "Level2") {
		m_blocks.push_back(Box(3.2f, 6.9f, 7, 4.3f));//katw aristera box
		m_blocks.push_back(Box(13.8f, 6.9f, 7, 4.2f));//katw deksia box

		m_blocks.push_back(Box(0, 4.5f, 0.3f, 9));//aristera border
		m_blocks.push_back(Box(16, 4.5f, 0.3f, 9));//deksia border
		m_blocks.push_back(Box(8.5f, 0, 17, 0.3f));//panw border
		m_blocks.push_back(Box(8.5f, 9, 3.8f, 0.3f));//katw border
	}

	//victory text
	m_win_condition_text.outline_opacity = 0.0f;
	m_win_condition_text.texture = m_state->getFullAssetPath("background\\you_win_and_credits.png");

	//stage clear text
	m_stage_clear_text.outline_opacity = 0.0f;
	m_stage_clear_text.texture = m_state->getFullAssetPath("background\\stage_clear.png");

	//death text
	m_death_text.outline_opacity = 0.0f;
	m_death_text.texture = m_state->getFullAssetPath("background\\you_died.png");

}

void Level::draw() // to prwto poy grafetai, einai to pio piso
{
	float w = m_state->getCanvasWidth();
	float h = m_state->getCanvasHeight();

	// Background 
	graphics::drawRect(0.5f * w, 0.5f * h, 1.0f * w, 1.0f * h, m_brush_background);

	// Controls drawing mono sto lvl1
	if (GameState::getInstance()->getCurrentLevelName() == "Level1") {
		graphics::drawRect(13.5f, 0.8f, 3.4f, 1.2f, m_text_brush);
	}

	// level name panw apo to hp bar
	graphics::drawRect(0.65f, 0.18f, 1.3f, 0.5f, m_lvl_name_text);
	


	// Draw static objects
	for (auto p_gob : m_static_objects)
		if (p_gob) p_gob->draw();

	// Draw dynamic objects
	for (auto p_gob : m_dynamic_objects)
		if (p_gob) p_gob->draw();

	// Draw the player an einai active
	if (m_state->getPlayer()->isActive())
		m_state->getPlayer()->draw();

	// Draw projectiles gia kathe enemy
	for (auto& enemy : m_dynamic_objects) {
		Enemy* enemy_obj = dynamic_cast<Enemy*>(enemy);
		if (enemy_obj) {
			for (Projectile* proj : enemy_obj->m_projectile_objects) {
				if (proj) proj->draw();
			}
		}
	}

	// Debugging visuals
	if (m_state->m_debugging) {
		debugDrawBlock();
		for (auto& enemy : m_dynamic_objects) {
			Enemy* enemy_obj = dynamic_cast<Enemy*>(enemy);
			if (enemy_obj) {
				for (Projectile* proj : enemy_obj->m_projectile_objects) {
					if (proj) proj->debugDraw();
				}
			}
		}
	}

	// An oloi oi enemies einai dead (allEnemiesDead == true), draw victory text kai paikse victory sound mono mia fora(me xrhsh flag)
	if (m_allEnemiesDead) {
		if (GameState::getInstance()->getCurrentLevelName() == "Level1") {
			m_state->getFullAssetPath("background\\stage_clear.png");        
			graphics::drawRect(8.5f, 3.5f, 6.f, 3.5f, m_stage_clear_text);
		}
		else {
			m_state->getFullAssetPath("background\\you_win_and_creadits.png");
			graphics::drawRect(8.5f, 4.f, 6.f, 7.f, m_win_condition_text);
		}
		
				
		if (!m_victorySoundPlayed) { // condition me xrhsh flag gia na paiksei to stage clear sound mono mia fora
			if (GameState::getInstance()->getCurrentLevelName() == "Level1") {
				graphics::playSound(m_state->getFullAssetPath("Sounds\\SFX\\stage_clear.ogg"), 0.5f, false); 
				m_victorySoundPlayed = true;
			}// omoiws gia victory sound
			else if (GameState::getInstance()->getCurrentLevelName() == "Level2") {
				graphics::playSound(m_state->getFullAssetPath("Sounds\\SFX\\victory.ogg"), 0.2f, false); 
				m_victorySoundPlayed = true;
			}
		}
	}

	Player* pl = dynamic_cast<Player*>(m_state->getPlayer());
	if (!pl->m_isAlive) {
		graphics::drawRect(8.f, 3.5f, 7.f, 1.5f, m_death_text);
	}

}





Level::~Level()
{
	for (auto p_gob : m_static_objects)
		if (p_gob) delete p_gob;

	for (auto p_gob : m_dynamic_objects)
		if (p_gob) delete p_gob;
}

void Level::checkCollisions() {
	
	//player me borders kai boxes
	for (auto& box : m_blocks) {
		Player* player = dynamic_cast<Player*>(m_state->getPlayer());//dynamic cast se Player apo GameObject
		if (player) {
			std::pair<float, float> offsets = player->intersectAll(box);

			float offset_x = offsets.first;
			float offset_y = offsets.second;

			if (offset_x != 0.0f) {
				player->m_pos_x += offset_x;
				player->velocity = 0.0f;
				continue;
			}

			if (offset_y != 0.0f) {
				player->m_pos_y += offset_y;
				player->velocity = 0.0f;
				continue;
			}
		}
	}
	//arrows ston player
	for (auto& projectile : Enemy::m_projectile_objects) {
		Player* player = dynamic_cast<Player*>(m_state->getPlayer());
		if (player) {
			if (player->intersect(projectile->m_arrow_hitbox) && !projectile->m_hit_registered) {
				projectile->m_hit_registered = true; // Mark as hit gia to arrow
				player->m_hit_registered = true; // Mark as hit gia ton player
				player->m_health -= 1.0f;
				//std::cout << player->m_health; // debugging gia na doume an meiwnetai to hp tou player
				if (player->m_isAlive) {
					graphics::playSound(m_state->getFullAssetPath("Sounds\\SFX\\player_get_hit.ogg"), 0.1f, false);
					graphics::playSound(m_state->getFullAssetPath("Sounds\\SFX\\arrow_land.ogg"), 0.1f, false);
				}
			}
		}
	}

	//player sword panw stous enemies
	for (auto& enemy : m_dynamic_objects) {
		Player* player = dynamic_cast<Player*>(m_state->getPlayer());
		Enemy* enemy_obj = dynamic_cast<Enemy*>(enemy);
		if (player && player->m_hitbox_active && enemy_obj) {
			Box* enemyBox = dynamic_cast<Box*>(enemy); // pairnei to box part tou enemy
			if (enemyBox && player->m_attack_hitbox.intersect(*enemyBox) && !enemy_obj->m_hit_registered) {
				enemy_obj->m_hit_registered = true; // Mark as hit gia ton enemy
				enemy_obj->m_health -= 2.0f;
				//std::cout << enemy_obj->m_health; // debugging gia na doume an meiwnetai to hp tou enemy
				graphics::playSound(m_state->getFullAssetPath("Sounds\\SFX\\enemy_get_hit.ogg"), 0.25f, false);
				graphics::playSound(m_state->getFullAssetPath("Sounds\\SFX\\sword_slice.mp3"), 0.1f, false);
				
			}
		}
	}

	// Reset hit registration otan teleiwnei to attack
	Player* player = dynamic_cast<Player*>(m_state->getPlayer());
	if (player && !player->m_hitbox_active) {
		for (auto& enemy : m_dynamic_objects) {
			Enemy* enemy_obj = dynamic_cast<Enemy*>(enemy);
			if (enemy_obj) {
				enemy_obj->m_hit_registered = false;
			}
		}
	}
}

bool Level::checkAllEnemiesDead()
{
	// Check an oloi oi enemies einai dead gia na kanoyme update to flag
	for (auto& enemy : m_dynamic_objects) {
		Enemy* enemy_obj = dynamic_cast<Enemy*>(enemy);
		if (enemy_obj && enemy_obj->m_isAlive) {
			return false;
		}
	}
	m_allEnemiesDead = true;
	return true;
}




void Level::debugDrawBlock()
{
	m_brush_block_debug.fill_opacity = 0.1f;
	SETCOLOR(m_brush_block_debug.fill_color, 0.0f, 0.0f, 0.1f);
	SETCOLOR(m_brush_block_debug.outline_color, 0.3f, 0.2f, 1.0f);

	for (size_t i = 0; i < m_blocks.size(); ++i) {
		graphics::drawRect(m_blocks[i].m_pos_x, m_blocks[i].m_pos_y, m_blocks[i].m_width, m_blocks[i].m_height, m_brush_block_debug);
	}

}