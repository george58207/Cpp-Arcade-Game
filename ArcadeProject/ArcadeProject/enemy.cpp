#include "enemy.h"
#include <sgg/graphics.h>
#include "gamestate.h"
#include "util.h"
#include "gameobject.h"
#include <iostream>
#include "projectile.h"

std::list<Projectile*> Enemy::m_projectile_objects;


void Enemy::update(float dt)
{
    float delta_time = dt / 1000.0f;
    


    // logikh death
    if (m_health <= 0.0f && !m_death_animation_finished) {
        if (flag) { // gia na paizoun ta sfx mono mia fora
            graphics::playSound(m_state->getFullAssetPath("Sounds\\SFX\\death.mp3"), 0.1f, false);
            graphics::playSound(m_state->getFullAssetPath("Sounds\\SFX\\hit_ground_enemy.mp3"), 0.1f, false);
        }
        flag = false;

        m_isAlive = false; // flag gia enemy death
        m_death_timer += delta_time;
        m_width = 0;  
        m_height = 0;

        if (m_death_timer >= m_death_frame_duration) {
            m_death_timer -= m_death_frame_duration;
            m_death_frame++;

            // me to poy paiksoyn ola ta frames toy death animation, stamataei sto teleytaio
            if (m_death_frame >= m_sprites_death_right.size()) {
                m_death_frame = m_sprites_death_right.size() - 1;
                m_death_animation_finished = true;
                
                
            }
        }
        return; // den proxwraei allo h logikh tou an einai dead
    }


    // logikh gethit
    if (m_hit_registered) {
        m_gethit_timer += delta_time;
        if (m_gethit_timer >= m_gethit_frame_duration) {
            m_gethit_timer -= m_gethit_frame_duration;
            m_gethit_frame++;

            // telos gethit animation otan paiksoyn ola ta frames
            if (m_gethit_frame >= m_sprites_gethit_left.size()) {
                m_hit_registered = false;
                m_gethit_frame = 0;
                m_gethit_timer = 0.0f;
            }
        }

        // an gethit, prevent ta alla animations (return early)
        return;
    }

    // update to timer gia to attack
    m_attack_interval_timer += delta_time;

    // kanei attack me to poy teleiwsei to cooldown
    if (!m_is_attacking && m_attack_interval_timer >= m_attack_cooldown) {
        m_is_attacking = true;           // Start attack
        m_attack_frame = 0;              // Reset attack animation frame
        m_attack_interval_timer = 0.0f;  // Reset timer
    }


    // logikh attack
    if (m_is_attacking) {
        m_attack_timer += delta_time;
        

        // move sto epomeno attack frame
        if (m_attack_timer >= m_attack_frame_duration) {
            m_attack_timer -= m_attack_frame_duration;
            m_attack_frame++;

            // logikh gia left/right normal enemies
            if (m_attack_frame == m_sprites_attack_right.size() - 2 && m_isAlive) {
                if (m_name == "EnemyLeft" || m_name == "EnemyLeft1_lvl2" || m_name == "EnemyLeft2_lvl2") {
                    if (m_isAlive) {
                        graphics::playSound(m_state->getFullAssetPath("Sounds\\SFX\\arrow.ogg"), 0.05f, false);
                    }
                    Projectile* my_projectile_left = new Projectile(Projectile::Direction::RIGHT, 5.5f, m_pos_x + 0.43f, m_pos_y - 0.07f);
                    my_projectile_left->init();
                    m_projectile_objects.push_back(my_projectile_left);
                }
                else if (m_name == "EnemyRight" || m_name == "EnemyRight1_lvl2" || m_name == "EnemyRight2_lvl2") {
                    if (m_isAlive) {
                        graphics::playSound(m_state->getFullAssetPath("Sounds\\SFX\\arrow.ogg"), 0.05f, false);
                    }
                    Projectile* my_projectile_right = new Projectile(Projectile::Direction::LEFT, 5.5f, m_pos_x - 0.43f, m_pos_y - 0.07f);
                    my_projectile_right->init();
                    m_projectile_objects.push_back(my_projectile_right);                    
                }// logikh gia left/right red enemies
                else if (m_name == "RedEnemyLeft_lvl2") {
                    if (m_isAlive) {
                        graphics::playSound(m_state->getFullAssetPath("Sounds\\SFX\\arrow.ogg"), 0.05f, false);
                    }
                    Projectile* my_projectile_right = new Projectile(Projectile::Direction::RIGHT, 6.5f, m_pos_x + 0.43f, m_pos_y - 0.07f, true);
                    my_projectile_right->init();
                    m_projectile_objects.push_back(my_projectile_right);
                }
                else if (m_name == "RedEnemyRight_lvl2") {
                    if (m_isAlive) {
                        graphics::playSound(m_state->getFullAssetPath("Sounds\\SFX\\arrow.ogg"), 0.05f, false);
                    }
                    Projectile* my_projectile_right = new Projectile(Projectile::Direction::LEFT, 6.5f, m_pos_x - 0.43f, m_pos_y - 0.07f, true);
                    my_projectile_right->init();
                    m_projectile_objects.push_back(my_projectile_right);
                }
            }

            // otan teleiwsei to attack animation, reset to attack state
            if (m_attack_frame >= m_sprites_attack_right.size()) {
                m_is_attacking = false;
                m_attack_frame = 0;
                m_attack_timer = 0.0f; // Start cooldown
            }
        }
        
        return;
    }
    
    // logikh idle 
    velocity = 5.f;
    bool isMoving = false;

    if (isMoving) {
        m_idle_time = 0.0f;
    }
    else {
        m_idle_time += delta_time;
    }
}




void Enemy::init()
{
    //dhmioyrgia twn enemies

    if (m_name == "EnemyLeft") {
        m_pos_x = 1.f;// -- arxiki thesi enemy
        m_pos_y = 3.f;// -^
        m_width = 0.6f;
        m_height = 0.7f;
        m_direction = LEFT;
        m_health = 8;     //4 hits gia death   
    }
    else if (m_name == "EnemyRight") {
        m_pos_x = 15.f;// -- arxiki thesi enemy
        m_pos_y = 4.f;// -^
        m_width = 0.6f;
        m_height = 0.7f;
        m_direction = RIGHT;
        m_health = 8;     //4 hits gia death

    }
    else if (m_name == "RedEnemyLeft_lvl2") {
        m_pos_x = 1.f;// -- arxiki thesi enemy
        m_pos_y = 2.5f;// -^
        m_width = 0.6f;
        m_height = 0.7f;
        m_direction = LEFT;
        m_health = 16;     //8 hits gia death
        m_attack_cooldown = 1.5f; // oi red exthroi varane pio grhgora

    }
    else if (m_name == "RedEnemyRight_lvl2") {
        m_pos_x = 15.f;// -- arxiki thesi enemy
        m_pos_y = 3.f;// -^
        m_width = 0.6f;
        m_height = 0.7f;
        m_direction = RIGHT;
        m_health = 16;     //8 hits gia death
        m_attack_cooldown = 1.5f; // oi red exthroi varane pio grhgora

    }
    else if (m_name == "EnemyLeft1_lvl2") {
        m_pos_x = 2.f;// -- arxiki thesi enemy
        m_pos_y = 1.5f;// -^
        m_width = 0.6f;
        m_height = 0.7f;
        m_direction = LEFT;
        m_health = 8;     //4 hits gia death

    }
    else if (m_name == "EnemyLeft2_lvl2") {
        m_pos_x = 2.f;// -- arxiki thesi enemy
        m_pos_y = 3.5f;// -^
        m_width = 0.6f;
        m_height = 0.7f;
        m_direction = LEFT;
        m_health = 8;     //4 hits gia death

    }
    else if (m_name == "EnemyRight1_lvl2") {
        m_pos_x = 13.f;// -- arxiki thesi enemy
        m_pos_y = 1.3f;// -^
        m_width = 0.6f;
        m_height = 0.7f;
        m_direction = RIGHT;
        m_health = 8;     //4 hits gia death

    }
    else if (m_name == "EnemyRight2_lvl2") {
        m_pos_x = 14.f;// -- arxiki thesi enemy
        m_pos_y = 4.f;// -^
        m_width = 0.6f;
        m_height = 0.7f;
        m_direction = RIGHT;
        m_health = 8;     //4 hits gia death

    }

    m_idle_time = 0.0f;
    m_idle_frame = 0;
    

    m_brush_enemy.fill_opacity = 1.0f;
    m_brush_enemy.outline_opacity = 0.0f;


    //LEVEL 1 ENEMIES

    //idle animation
    m_sprites_idle_left.push_back(m_state->getFullAssetPath("Archer\\LeftAnim\\idle\\tile000.png"));
    m_sprites_idle_left.push_back(m_state->getFullAssetPath("Archer\\LeftAnim\\idle\\tile001.png"));
    m_sprites_idle_left.push_back(m_state->getFullAssetPath("Archer\\LeftAnim\\idle\\tile002.png"));
    m_sprites_idle_left.push_back(m_state->getFullAssetPath("Archer\\LeftAnim\\idle\\tile003.png"));
    m_sprites_idle_left.push_back(m_state->getFullAssetPath("Archer\\LeftAnim\\idle\\tile004.png"));

    m_sprites_idle_right.push_back(m_state->getFullAssetPath("Archer\\RightAnim\\idle\\tile000.png"));
    m_sprites_idle_right.push_back(m_state->getFullAssetPath("Archer\\RightAnim\\idle\\tile001.png"));
    m_sprites_idle_right.push_back(m_state->getFullAssetPath("Archer\\RightAnim\\idle\\tile002.png"));
    m_sprites_idle_right.push_back(m_state->getFullAssetPath("Archer\\RightAnim\\idle\\tile003.png"));
    m_sprites_idle_right.push_back(m_state->getFullAssetPath("Archer\\RightAnim\\idle\\tile004.png"));

    //gethit animation
    m_sprites_gethit_left.push_back(m_state->getFullAssetPath("Archer\\LeftAnim\\gethit\\tile033.png"));
    m_sprites_gethit_left.push_back(m_state->getFullAssetPath("Archer\\LeftAnim\\gethit\\tile034.png"));
    m_sprites_gethit_left.push_back(m_state->getFullAssetPath("Archer\\LeftAnim\\gethit\\tile035.png"));
    m_sprites_gethit_left.push_back(m_state->getFullAssetPath("Archer\\LeftAnim\\gethit\\tile036.png"));
    m_sprites_gethit_left.push_back(m_state->getFullAssetPath("Archer\\LeftAnim\\gethit\\tile037.png"));
                                                                                
    m_sprites_gethit_right.push_back(m_state->getFullAssetPath("Archer\\RightAnim\\gethit\\tile033.png"));
    m_sprites_gethit_right.push_back(m_state->getFullAssetPath("Archer\\RightAnim\\gethit\\tile034.png"));
    m_sprites_gethit_right.push_back(m_state->getFullAssetPath("Archer\\RightAnim\\gethit\\tile035.png"));
    m_sprites_gethit_right.push_back(m_state->getFullAssetPath("Archer\\RightAnim\\gethit\\tile036.png"));
    m_sprites_gethit_right.push_back(m_state->getFullAssetPath("Archer\\RightAnim\\gethit\\tile037.png"));
    
    //attack animation
    m_sprites_attack_left.push_back(m_state->getFullAssetPath("Archer\\LeftAnim\\attack\\tile011.png"));
    m_sprites_attack_left.push_back(m_state->getFullAssetPath("Archer\\LeftAnim\\attack\\tile012.png"));
    m_sprites_attack_left.push_back(m_state->getFullAssetPath("Archer\\LeftAnim\\attack\\tile013.png"));
    m_sprites_attack_left.push_back(m_state->getFullAssetPath("Archer\\LeftAnim\\attack\\tile014.png"));
    m_sprites_attack_left.push_back(m_state->getFullAssetPath("Archer\\LeftAnim\\attack\\tile015.png"));
    m_sprites_attack_left.push_back(m_state->getFullAssetPath("Archer\\LeftAnim\\attack\\tile016.png"));
    m_sprites_attack_left.push_back(m_state->getFullAssetPath("Archer\\LeftAnim\\attack\\tile017.png"));
    m_sprites_attack_left.push_back(m_state->getFullAssetPath("Archer\\LeftAnim\\attack\\tile018.png"));
    m_sprites_attack_left.push_back(m_state->getFullAssetPath("Archer\\LeftAnim\\attack\\tile019.png"));
    m_sprites_attack_left.push_back(m_state->getFullAssetPath("Archer\\LeftAnim\\attack\\tile020.png"));
    m_sprites_attack_left.push_back(m_state->getFullAssetPath("Archer\\LeftAnim\\attack\\tile021.png"));

    m_sprites_attack_right.push_back(m_state->getFullAssetPath("Archer\\RightAnim\\attack\\tile011.png"));
    m_sprites_attack_right.push_back(m_state->getFullAssetPath("Archer\\RightAnim\\attack\\tile012.png"));
    m_sprites_attack_right.push_back(m_state->getFullAssetPath("Archer\\RightAnim\\attack\\tile013.png"));
    m_sprites_attack_right.push_back(m_state->getFullAssetPath("Archer\\RightAnim\\attack\\tile014.png"));
    m_sprites_attack_right.push_back(m_state->getFullAssetPath("Archer\\RightAnim\\attack\\tile015.png"));
    m_sprites_attack_right.push_back(m_state->getFullAssetPath("Archer\\RightAnim\\attack\\tile016.png"));
    m_sprites_attack_right.push_back(m_state->getFullAssetPath("Archer\\RightAnim\\attack\\tile017.png"));
    m_sprites_attack_right.push_back(m_state->getFullAssetPath("Archer\\RightAnim\\attack\\tile018.png"));
    m_sprites_attack_right.push_back(m_state->getFullAssetPath("Archer\\RightAnim\\attack\\tile019.png"));
    m_sprites_attack_right.push_back(m_state->getFullAssetPath("Archer\\RightAnim\\attack\\tile020.png"));
    m_sprites_attack_right.push_back(m_state->getFullAssetPath("Archer\\RightAnim\\attack\\tile021.png"));

    //death animation
    m_sprites_death_left.push_back(m_state->getFullAssetPath("Archer\\LeftAnim\\death\\tile044.png"));
    m_sprites_death_left.push_back(m_state->getFullAssetPath("Archer\\LeftAnim\\death\\tile045.png"));
    m_sprites_death_left.push_back(m_state->getFullAssetPath("Archer\\LeftAnim\\death\\tile046.png"));
    m_sprites_death_left.push_back(m_state->getFullAssetPath("Archer\\LeftAnim\\death\\tile047.png"));
    m_sprites_death_left.push_back(m_state->getFullAssetPath("Archer\\LeftAnim\\death\\tile048.png"));
    m_sprites_death_left.push_back(m_state->getFullAssetPath("Archer\\LeftAnim\\death\\tile049.png"));
              
    m_sprites_death_right.push_back(m_state->getFullAssetPath("Archer\\RightAnim\\death\\tile044.png"));
    m_sprites_death_right.push_back(m_state->getFullAssetPath("Archer\\RightAnim\\death\\tile045.png"));
    m_sprites_death_right.push_back(m_state->getFullAssetPath("Archer\\RightAnim\\death\\tile046.png"));
    m_sprites_death_right.push_back(m_state->getFullAssetPath("Archer\\RightAnim\\death\\tile047.png"));
    m_sprites_death_right.push_back(m_state->getFullAssetPath("Archer\\RightAnim\\death\\tile048.png"));
    m_sprites_death_right.push_back(m_state->getFullAssetPath("Archer\\RightAnim\\death\\tile049.png"));

    




    //LEVEL 2 ENEMIES
    //idle animation
    m_sprites_red_idle_left.push_back(m_state->getFullAssetPath("RedArcher\\LeftAnim\\idle\\tile000.png"));
    m_sprites_red_idle_left.push_back(m_state->getFullAssetPath("RedArcher\\LeftAnim\\idle\\tile001.png"));
    m_sprites_red_idle_left.push_back(m_state->getFullAssetPath("RedArcher\\LeftAnim\\idle\\tile002.png"));
    m_sprites_red_idle_left.push_back(m_state->getFullAssetPath("RedArcher\\LeftAnim\\idle\\tile003.png"));
    m_sprites_red_idle_left.push_back(m_state->getFullAssetPath("RedArcher\\LeftAnim\\idle\\tile004.png"));
             
    m_sprites_red_idle_right.push_back(m_state->getFullAssetPath("RedArcher\\RightAnim\\idle\\tile000.png"));
    m_sprites_red_idle_right.push_back(m_state->getFullAssetPath("RedArcher\\RightAnim\\idle\\tile001.png"));
    m_sprites_red_idle_right.push_back(m_state->getFullAssetPath("RedArcher\\RightAnim\\idle\\tile002.png"));
    m_sprites_red_idle_right.push_back(m_state->getFullAssetPath("RedArcher\\RightAnim\\idle\\tile003.png"));
    m_sprites_red_idle_right.push_back(m_state->getFullAssetPath("RedArcher\\RightAnim\\idle\\tile004.png"));

    //gethit animation
    m_sprites_red_gethit_left.push_back(m_state->getFullAssetPath("RedArcher\\LeftAnim\\gethit\\tile033.png"));
    m_sprites_red_gethit_left.push_back(m_state->getFullAssetPath("RedArcher\\LeftAnim\\gethit\\tile034.png"));
    m_sprites_red_gethit_left.push_back(m_state->getFullAssetPath("RedArcher\\LeftAnim\\gethit\\tile035.png"));
    m_sprites_red_gethit_left.push_back(m_state->getFullAssetPath("RedArcher\\LeftAnim\\gethit\\tile036.png"));
    m_sprites_red_gethit_left.push_back(m_state->getFullAssetPath("RedArcher\\LeftAnim\\gethit\\tile037.png"));
             
    m_sprites_red_gethit_right.push_back(m_state->getFullAssetPath("RedArcher\\RightAnim\\gethit\\tile033.png"));
    m_sprites_red_gethit_right.push_back(m_state->getFullAssetPath("RedArcher\\RightAnim\\gethit\\tile034.png"));
    m_sprites_red_gethit_right.push_back(m_state->getFullAssetPath("RedArcher\\RightAnim\\gethit\\tile035.png"));
    m_sprites_red_gethit_right.push_back(m_state->getFullAssetPath("RedArcher\\RightAnim\\gethit\\tile036.png"));
    m_sprites_red_gethit_right.push_back(m_state->getFullAssetPath("RedArcher\\RightAnim\\gethit\\tile037.png"));

    //attack animation
    m_sprites_red_attack_left.push_back(m_state->getFullAssetPath("RedArcher\\LeftAnim\\attack\\tile011.png"));
    m_sprites_red_attack_left.push_back(m_state->getFullAssetPath("RedArcher\\LeftAnim\\attack\\tile012.png"));
    m_sprites_red_attack_left.push_back(m_state->getFullAssetPath("RedArcher\\LeftAnim\\attack\\tile013.png"));
    m_sprites_red_attack_left.push_back(m_state->getFullAssetPath("RedArcher\\LeftAnim\\attack\\tile014.png"));
    m_sprites_red_attack_left.push_back(m_state->getFullAssetPath("RedArcher\\LeftAnim\\attack\\tile015.png"));
    m_sprites_red_attack_left.push_back(m_state->getFullAssetPath("RedArcher\\LeftAnim\\attack\\tile016.png"));
    m_sprites_red_attack_left.push_back(m_state->getFullAssetPath("RedArcher\\LeftAnim\\attack\\tile017.png"));
    m_sprites_red_attack_left.push_back(m_state->getFullAssetPath("RedArcher\\LeftAnim\\attack\\tile018.png"));
    m_sprites_red_attack_left.push_back(m_state->getFullAssetPath("RedArcher\\LeftAnim\\attack\\tile019.png"));
    m_sprites_red_attack_left.push_back(m_state->getFullAssetPath("RedArcher\\LeftAnim\\attack\\tile020.png"));
    m_sprites_red_attack_left.push_back(m_state->getFullAssetPath("RedArcher\\LeftAnim\\attack\\tile021.png"));
             
    m_sprites_red_attack_right.push_back(m_state->getFullAssetPath("RedArcher\\RightAnim\\attack\\tile011.png"));
    m_sprites_red_attack_right.push_back(m_state->getFullAssetPath("RedArcher\\RightAnim\\attack\\tile012.png"));
    m_sprites_red_attack_right.push_back(m_state->getFullAssetPath("RedArcher\\RightAnim\\attack\\tile013.png"));
    m_sprites_red_attack_right.push_back(m_state->getFullAssetPath("RedArcher\\RightAnim\\attack\\tile014.png"));
    m_sprites_red_attack_right.push_back(m_state->getFullAssetPath("RedArcher\\RightAnim\\attack\\tile015.png"));
    m_sprites_red_attack_right.push_back(m_state->getFullAssetPath("RedArcher\\RightAnim\\attack\\tile016.png"));
    m_sprites_red_attack_right.push_back(m_state->getFullAssetPath("RedArcher\\RightAnim\\attack\\tile017.png"));
    m_sprites_red_attack_right.push_back(m_state->getFullAssetPath("RedArcher\\RightAnim\\attack\\tile018.png"));
    m_sprites_red_attack_right.push_back(m_state->getFullAssetPath("RedArcher\\RightAnim\\attack\\tile019.png"));
    m_sprites_red_attack_right.push_back(m_state->getFullAssetPath("RedArcher\\RightAnim\\attack\\tile020.png"));
    m_sprites_red_attack_right.push_back(m_state->getFullAssetPath("RedArcher\\RightAnim\\attack\\tile021.png"));

    //death animation
    m_sprites_red_death_left.push_back(m_state->getFullAssetPath("RedArcher\\LeftAnim\\death\\tile044.png"));
    m_sprites_red_death_left.push_back(m_state->getFullAssetPath("RedArcher\\LeftAnim\\death\\tile045.png"));
    m_sprites_red_death_left.push_back(m_state->getFullAssetPath("RedArcher\\LeftAnim\\death\\tile046.png"));
    m_sprites_red_death_left.push_back(m_state->getFullAssetPath("RedArcher\\LeftAnim\\death\\tile047.png"));
    m_sprites_red_death_left.push_back(m_state->getFullAssetPath("RedArcher\\LeftAnim\\death\\tile048.png"));
    m_sprites_red_death_left.push_back(m_state->getFullAssetPath("RedArcher\\LeftAnim\\death\\tile049.png"));
             
    m_sprites_red_death_right.push_back(m_state->getFullAssetPath("RedArcher\\RightAnim\\death\\tile044.png"));
    m_sprites_red_death_right.push_back(m_state->getFullAssetPath("RedArcher\\RightAnim\\death\\tile045.png"));
    m_sprites_red_death_right.push_back(m_state->getFullAssetPath("RedArcher\\RightAnim\\death\\tile046.png"));
    m_sprites_red_death_right.push_back(m_state->getFullAssetPath("RedArcher\\RightAnim\\death\\tile047.png"));
    m_sprites_red_death_right.push_back(m_state->getFullAssetPath("RedArcher\\RightAnim\\death\\tile048.png"));
    m_sprites_red_death_right.push_back(m_state->getFullAssetPath("RedArcher\\RightAnim\\death\\tile049.png"));



}

void Enemy::draw()
{
    if (m_state->m_debugging)
        debugDraw();

    // death animations
    if (!m_isAlive) {
        if (m_name == "EnemyRight" || m_name == "EnemyRight1_lvl2" || m_name == "EnemyRight2_lvl2") {
            m_brush_enemy.texture = m_sprites_death_left[m_death_frame];

        }
        else if (m_name == "EnemyLeft" || m_name == "EnemyLeft1_lvl2" || m_name == "EnemyLeft2_lvl2") {
            m_brush_enemy.texture = m_sprites_death_right[m_death_frame];
        }
        else if (m_name == "RedEnemyRight_lvl2") {
            m_brush_enemy.texture = m_sprites_red_death_left[m_death_frame];
        }
        else if (m_name == "RedEnemyLeft_lvl2") {
            m_brush_enemy.texture = m_sprites_red_death_right[m_death_frame];
        }
    }// gethit animations
    else if (m_hit_registered) {
        if (m_name == "EnemyRight" || m_name == "EnemyRight1_lvl2" || m_name == "EnemyRight2_lvl2") {
            m_brush_enemy.texture = m_sprites_gethit_left[m_gethit_frame];
        }
        else if (m_name == "EnemyLeft" || m_name == "EnemyLeft1_lvl2" || m_name == "EnemyLeft2_lvl2") {
            m_brush_enemy.texture = m_sprites_gethit_right[m_gethit_frame];
        }
        else if (m_name == "RedEnemyRight_lvl2") {
            m_brush_enemy.texture = m_sprites_red_gethit_left[m_gethit_frame];
        }
        else if (m_name == "RedEnemyLeft_lvl2") {
            m_brush_enemy.texture = m_sprites_red_gethit_right[m_gethit_frame];
        }
    }// attack animations
    else if (m_is_attacking) {
        if (m_name == "EnemyRight" || m_name == "EnemyRight1_lvl2" || m_name == "EnemyRight2_lvl2") {
            m_brush_enemy.texture = m_sprites_attack_left[m_attack_frame];
        }
        else if (m_name == "EnemyLeft" || m_name == "EnemyLeft1_lvl2" || m_name == "EnemyLeft2_lvl2") {
            m_brush_enemy.texture = m_sprites_attack_right[m_attack_frame];
        }
        else if (m_name == "RedEnemyRight_lvl2") {
            m_brush_enemy.texture = m_sprites_red_attack_left[m_attack_frame];
        }
        else if (m_name == "RedEnemyLeft_lvl2") {
            m_brush_enemy.texture = m_sprites_red_attack_right[m_attack_frame];
        }
    }
    else {
        // idle animations
        const float idle_frame_duration = 0.1f;
        if (m_idle_time > 0) {
            m_idle_frame = (int)(m_idle_time / idle_frame_duration) % m_sprites_idle_right.size();
        }

        if (m_name == "EnemyRight" || m_name == "EnemyRight1_lvl2" || m_name == "EnemyRight2_lvl2") {
            m_brush_enemy.texture = m_sprites_idle_left[m_idle_frame];
        }
        else if (m_name == "EnemyLeft" || m_name == "EnemyLeft1_lvl2" || m_name == "EnemyLeft2_lvl2") {
            m_brush_enemy.texture = m_sprites_idle_right[m_idle_frame];
        }
        else if (m_name == "RedEnemyRight_lvl2") {
            m_brush_enemy.texture = m_sprites_red_idle_left[m_idle_frame];
        }
        else if (m_name == "RedEnemyLeft_lvl2") {
            m_brush_enemy.texture = m_sprites_red_idle_right[m_idle_frame];
        }
    }
    

    // draw enemies
    if (m_name == "EnemyLeft" || m_name == "EnemyLeft1_lvl2" || m_name == "EnemyLeft2_lvl2" || m_name == "RedEnemyLeft_lvl2") {
        graphics::drawRect(m_pos_x + 0.08f, m_pos_y - 0.15f, 1.25f, 1.f, m_brush_enemy);
    }
    else if (m_name == "EnemyRight" || m_name == "EnemyRight1_lvl2" || m_name == "EnemyRight2_lvl2" || m_name == "RedEnemyRight_lvl2") {
        graphics::drawRect(m_pos_x - 0.08f, m_pos_y - 0.15f, 1.25f, 1.f, m_brush_enemy);
    }

    
}





void Enemy::debugDraw()
{
    m_brush_enemy_debug.fill_opacity = 0.1f;
    SETCOLOR(m_brush_enemy_debug.fill_color, 0.2f, 1.0f, 0.1f);
    SETCOLOR(m_brush_enemy_debug.outline_color, 0.3f, 1.0f, 0.2f);

    //draw enemy hitbox
    graphics::drawRect(m_pos_x, m_pos_y, m_width, m_height, m_brush_enemy_debug);

}