#include "player.h"
#include <sgg/graphics.h>
#include "gamestate.h"
#include "util.h"
#include "gameobject.h"
#include <iostream>

void Player::update(float dt)
{
    float delta_time = dt / 1000.0f;

    
    //logikh death 
    if (!m_isAlive) {
        velocity = 0.f;
    }
    if (m_health <= 0.0f && !m_death_animation_finished) {
        if (death_flag) { // gia na paizoun ta sfx mono mia fora
            graphics::playSound(m_state->getFullAssetPath("Sounds\\SFX\\arrow_land.ogg"), 0.1f, false);
            graphics::playSound(m_state->getFullAssetPath("Sounds\\SFX\\player_get_hit.ogg"), 0.1f, false);
            graphics::playMusic(m_state->getFullAssetPath("Sounds\\SFX\\you_died_ds.mp3"), 0.05f, false);
            graphics::playSound(m_state->getFullAssetPath("Sounds\\SFX\\hit_ground_player.mp3"), 0.06f, false);
        }
        death_flag = false;

        m_isAlive = false; 
        m_death_timer += delta_time;
        m_width = 0;
        m_height = 0;
        

        if (m_death_timer >= m_death_frame_duration) {
            m_death_timer -= m_death_frame_duration;
            m_death_frame++;

            // otan paiksoyn ola ta frames tou death animation, stamataei sto teleytaio
            if (m_death_frame >= m_sprites_death_right.size()) {
                m_death_frame = m_sprites_death_right.size() - 1;
                m_death_animation_finished = true;
            }
        }
        return; //den proxwraei thn logikh an o player einai dead
    }

    // logikh attack
    if (m_hit_registered) {
        m_gethit_timer += delta_time;
        
        if (m_gethit_timer >= m_gethit_frame_duration) {
            m_gethit_timer -= m_gethit_frame_duration;
            m_gethit_frame++;
            if (m_gethit_frame >= m_sprites_hurt_right.size()) {
                m_hit_registered = false; // telos tou attack animation
                m_gethit_frame = 0;
            }
        }
    }

    if (m_is_attacking) {
        m_attack_timer += delta_time;

        // Energopoihsh hitbox me to poy ksekinaei to attack
        if (!m_hitbox_active && m_attack_frame == 0 && !m_hitbox_triggered) {
            m_hitbox_active = true;
            m_hitbox_triggered = true;
            //diastaseis sword hitbox
            m_attack_hitbox.m_width = 0.8f; 
            m_attack_hitbox.m_height = 0.7f;

            // dhmiourgia katalhloy hitbox analogws me to poy koitaei o player
            if (m_lastDirection == RIGHT) {
                m_attack_hitbox = { m_pos_x + m_width / 2.0f + m_attack_hitbox.m_width / 2.0f - 0.4f, m_pos_y - 0.1f, m_attack_hitbox.m_width, m_attack_hitbox.m_height };
            }
            else {
                m_attack_hitbox = { m_pos_x - m_width / 2.0f - m_attack_hitbox.m_width / 2.0f + 0.4f, m_pos_y - 0.1f, m_attack_hitbox.m_width, m_attack_hitbox.m_height };
            }
        }

        // proxwraei sta frames tou attack anim
        if (m_attack_timer >= m_attack_frame_duration) {
            m_attack_timer -= m_attack_frame_duration;
            m_attack_frame++;

            if (m_hitbox_triggered) {
                m_hitbox_active = false;
            }

            // telos you attack animation (gia flag updating)
            if (m_attack_frame >= m_sprites_attack_right.size()) {
                m_is_attacking = false;
                m_attack_frame = 0;
                m_attack_timer = 0.0f;
                m_hitbox_active = false;
                m_hitbox_triggered = false;
            }
        }

        return; // oxi movement/idle oso kanei attack
    }

    if (m_isAlive) {
        velocity = 4.5f;

        bool isMoving = false;

        //movement logic with W-A-S-D keys
        if (graphics::getKeyState(graphics::SCANCODE_A)) {
            m_pos_x -= delta_time * velocity;
            isMoving = true;
            m_lastDirection = LEFT; //an to teleytaio key poy patithike einai to A (gia left movement) tote paramenei na koitaei aristera
        }
        if (graphics::getKeyState(graphics::SCANCODE_D)) {
            m_pos_x += delta_time * velocity;
            isMoving = true;
            m_lastDirection = RIGHT;  //omoiws paramenei na koitaei aristera
        }
        if (graphics::getKeyState(graphics::SCANCODE_W)) {
            m_pos_y -= delta_time * velocity;
            isMoving = true;
        }
        if (graphics::getKeyState(graphics::SCANCODE_S)) {
            m_pos_y += delta_time * velocity;
            isMoving = true;
        }

        // attack me to SPACE key
        if (graphics::getKeyState(graphics::SCANCODE_SPACE) && !m_is_attacking && m_attack_timer <= 0.0f && k_timer > 0.7f) {
            m_is_attacking = true;
            m_attack_timer = 0.0f;
            m_attack_frame = 0;
            k_timer = 0.f;
            velocity = 0.f; // stamataei na perpataei
            return;
        }

        // update tou idle timer (anagkaio gia na paiksoun ta frames tou idle anim)
        if (isMoving) {
            m_idle_time = 0.0f;
        }
        else {
            m_idle_time += delta_time;
        }
    }

    // auksisi tou attack timer gia to cooldown tou attack
    if (m_attack_timer > 0.0f) {
        m_attack_timer += delta_time;
    }

   k_timer += delta_time;
}





void Player::init()
{
    //arxiki thesi player
    m_pos_x = 8.4f;
    m_pos_y = 8.0f;

    //diastaseis player
    m_width = 0.5f;
    m_height = 0.7f;

    m_health = 5.f;

    m_idle_time = 0.0f;
    m_idle_frame = 0;
     

    m_brush_player.fill_opacity = 1.0f;
    m_brush_player.outline_opacity = 0.0f;

    //run animations
    m_sprites_right.push_back(m_state->getFullAssetPath("Animations\\Run W-S-D\\HeroKnight_Run_0.png"));
    m_sprites_right.push_back(m_state->getFullAssetPath("Animations\\Run W-S-D\\HeroKnight_Run_1.png"));
    m_sprites_right.push_back(m_state->getFullAssetPath("Animations\\Run W-S-D\\HeroKnight_Run_2.png"));
    m_sprites_right.push_back(m_state->getFullAssetPath("Animations\\Run W-S-D\\HeroKnight_Run_3.png"));
    m_sprites_right.push_back(m_state->getFullAssetPath("Animations\\Run W-S-D\\HeroKnight_Run_4.png"));
    m_sprites_right.push_back(m_state->getFullAssetPath("Animations\\Run W-S-D\\HeroKnight_Run_5.png"));
    m_sprites_right.push_back(m_state->getFullAssetPath("Animations\\Run W-S-D\\HeroKnight_Run_6.png"));
    m_sprites_right.push_back(m_state->getFullAssetPath("Animations\\Run W-S-D\\HeroKnight_Run_7.png"));
    m_sprites_right.push_back(m_state->getFullAssetPath("Animations\\Run W-S-D\\HeroKnight_Run_8.png"));
    m_sprites_right.push_back(m_state->getFullAssetPath("Animations\\Run W-S-D\\HeroKnight_Run_9.png"));

    m_sprites_left.push_back(m_state->getFullAssetPath("Animations\\Run A\\HeroKnight_Run_9.png"));
    m_sprites_left.push_back(m_state->getFullAssetPath("Animations\\Run A\\HeroKnight_Run_8.png"));
    m_sprites_left.push_back(m_state->getFullAssetPath("Animations\\Run A\\HeroKnight_Run_7.png"));
    m_sprites_left.push_back(m_state->getFullAssetPath("Animations\\Run A\\HeroKnight_Run_6.png"));
    m_sprites_left.push_back(m_state->getFullAssetPath("Animations\\Run A\\HeroKnight_Run_5.png"));
    m_sprites_left.push_back(m_state->getFullAssetPath("Animations\\Run A\\HeroKnight_Run_4.png"));
    m_sprites_left.push_back(m_state->getFullAssetPath("Animations\\Run A\\HeroKnight_Run_3.png"));
    m_sprites_left.push_back(m_state->getFullAssetPath("Animations\\Run A\\HeroKnight_Run_2.png"));
    m_sprites_left.push_back(m_state->getFullAssetPath("Animations\\Run A\\HeroKnight_Run_1.png"));
    m_sprites_left.push_back(m_state->getFullAssetPath("Animations\\Run A\\HeroKnight_Run_0.png"));

    //idle animations
    m_sprites_idle_right.push_back(m_state->getFullAssetPath("Animations\\IdleRight\\HeroKnight_Idle_0.png"));
    m_sprites_idle_right.push_back(m_state->getFullAssetPath("Animations\\IdleRight\\HeroKnight_Idle_1.png"));
    m_sprites_idle_right.push_back(m_state->getFullAssetPath("Animations\\IdleRight\\HeroKnight_Idle_2.png"));
    m_sprites_idle_right.push_back(m_state->getFullAssetPath("Animations\\IdleRight\\HeroKnight_Idle_3.png"));
    m_sprites_idle_right.push_back(m_state->getFullAssetPath("Animations\\IdleRight\\HeroKnight_Idle_4.png"));
    m_sprites_idle_right.push_back(m_state->getFullAssetPath("Animations\\IdleRight\\HeroKnight_Idle_5.png"));
    m_sprites_idle_right.push_back(m_state->getFullAssetPath("Animations\\IdleRight\\HeroKnight_Idle_6.png"));
    m_sprites_idle_right.push_back(m_state->getFullAssetPath("Animations\\IdleRight\\HeroKnight_Idle_7.png"));

    m_sprites_idle_left.push_back(m_state->getFullAssetPath("Animations\\IdleLeft\\HeroKnight_Idle_0.png"));
    m_sprites_idle_left.push_back(m_state->getFullAssetPath("Animations\\IdleLeft\\HeroKnight_Idle_1.png"));
    m_sprites_idle_left.push_back(m_state->getFullAssetPath("Animations\\IdleLeft\\HeroKnight_Idle_2.png"));
    m_sprites_idle_left.push_back(m_state->getFullAssetPath("Animations\\IdleLeft\\HeroKnight_Idle_3.png"));
    m_sprites_idle_left.push_back(m_state->getFullAssetPath("Animations\\IdleLeft\\HeroKnight_Idle_4.png"));
    m_sprites_idle_left.push_back(m_state->getFullAssetPath("Animations\\IdleLeft\\HeroKnight_Idle_5.png"));
    m_sprites_idle_left.push_back(m_state->getFullAssetPath("Animations\\IdleLeft\\HeroKnight_Idle_6.png"));
    m_sprites_idle_left.push_back(m_state->getFullAssetPath("Animations\\IdleLeft\\HeroKnight_Idle_7.png"));

    //attack animations
    m_sprites_attack_left.push_back(m_state->getFullAssetPath("Animations\\AttackLeft\\HeroKnight_Attack1_0.png"));
    m_sprites_attack_left.push_back(m_state->getFullAssetPath("Animations\\AttackLeft\\HeroKnight_Attack1_1.png"));
    m_sprites_attack_left.push_back(m_state->getFullAssetPath("Animations\\AttackLeft\\HeroKnight_Attack1_2.png"));
    m_sprites_attack_left.push_back(m_state->getFullAssetPath("Animations\\AttackLeft\\HeroKnight_Attack1_3.png"));
    m_sprites_attack_left.push_back(m_state->getFullAssetPath("Animations\\AttackLeft\\HeroKnight_Attack1_4.png"));
    m_sprites_attack_left.push_back(m_state->getFullAssetPath("Animations\\AttackLeft\\HeroKnight_Attack1_5.png"));
                                                                                    
    m_sprites_attack_right.push_back(m_state->getFullAssetPath("Animations\\AttackRight\\HeroKnight_Attack1_0.png"));
    m_sprites_attack_right.push_back(m_state->getFullAssetPath("Animations\\AttackRight\\HeroKnight_Attack1_1.png"));
    m_sprites_attack_right.push_back(m_state->getFullAssetPath("Animations\\AttackRight\\HeroKnight_Attack1_2.png"));
    m_sprites_attack_right.push_back(m_state->getFullAssetPath("Animations\\AttackRight\\HeroKnight_Attack1_3.png"));
    m_sprites_attack_right.push_back(m_state->getFullAssetPath("Animations\\AttackRight\\HeroKnight_Attack1_4.png"));
    m_sprites_attack_right.push_back(m_state->getFullAssetPath("Animations\\AttackRight\\HeroKnight_Attack1_5.png"));\

    //gethit/hurt animations
    m_sprites_hurt_left.push_back(m_state->getFullAssetPath("Animations\\HurtLeft\\HeroKnight_Hurt_0.png"));
    m_sprites_hurt_left.push_back(m_state->getFullAssetPath("Animations\\HurtLeft\\HeroKnight_Hurt_2.png"));
    m_sprites_hurt_left.push_back(m_state->getFullAssetPath("Animations\\HurtLeft\\HeroKnight_Hurt_1.png"));
              
    m_sprites_hurt_right.push_back(m_state->getFullAssetPath("Animations\\HurtRight\\HeroKnight_Hurt_0.png"));
    m_sprites_hurt_right.push_back(m_state->getFullAssetPath("Animations\\HurtRight\\HeroKnight_Hurt_1.png"));
    m_sprites_hurt_right.push_back(m_state->getFullAssetPath("Animations\\HurtRight\\HeroKnight_Hurt_2.png"));
    
    //death animations
    m_sprites_death_left.push_back(m_state->getFullAssetPath("Animations\\DeathLeft\\HeroKnight_Death_0.png"));
    m_sprites_death_left.push_back(m_state->getFullAssetPath("Animations\\DeathLeft\\HeroKnight_Death_1.png"));
    m_sprites_death_left.push_back(m_state->getFullAssetPath("Animations\\DeathLeft\\HeroKnight_Death_2.png"));
    m_sprites_death_left.push_back(m_state->getFullAssetPath("Animations\\DeathLeft\\HeroKnight_Death_3.png"));
    m_sprites_death_left.push_back(m_state->getFullAssetPath("Animations\\DeathLeft\\HeroKnight_Death_4.png"));
    m_sprites_death_left.push_back(m_state->getFullAssetPath("Animations\\DeathLeft\\HeroKnight_Death_5.png"));
    m_sprites_death_left.push_back(m_state->getFullAssetPath("Animations\\DeathLeft\\HeroKnight_Death_6.png"));
    m_sprites_death_left.push_back(m_state->getFullAssetPath("Animations\\DeathLeft\\HeroKnight_Death_7.png"));
    m_sprites_death_left.push_back(m_state->getFullAssetPath("Animations\\DeathLeft\\HeroKnight_Death_8.png"));
    m_sprites_death_left.push_back(m_state->getFullAssetPath("Animations\\DeathLeft\\HeroKnight_Death_9.png"));
              
    m_sprites_death_right.push_back(m_state->getFullAssetPath("Animations\\DeathRight\\HeroKnight_Death_0.png"));
    m_sprites_death_right.push_back(m_state->getFullAssetPath("Animations\\DeathRight\\HeroKnight_Death_1.png"));
    m_sprites_death_right.push_back(m_state->getFullAssetPath("Animations\\DeathRight\\HeroKnight_Death_2.png"));
    m_sprites_death_right.push_back(m_state->getFullAssetPath("Animations\\DeathRight\\HeroKnight_Death_3.png"));
    m_sprites_death_right.push_back(m_state->getFullAssetPath("Animations\\DeathRight\\HeroKnight_Death_4.png"));
    m_sprites_death_right.push_back(m_state->getFullAssetPath("Animations\\DeathRight\\HeroKnight_Death_5.png"));
    m_sprites_death_right.push_back(m_state->getFullAssetPath("Animations\\DeathRight\\HeroKnight_Death_6.png"));
    m_sprites_death_right.push_back(m_state->getFullAssetPath("Animations\\DeathRight\\HeroKnight_Death_7.png"));
    m_sprites_death_right.push_back(m_state->getFullAssetPath("Animations\\DeathRight\\HeroKnight_Death_8.png"));
    m_sprites_death_right.push_back(m_state->getFullAssetPath("Animations\\DeathRight\\HeroKnight_Death_9.png"));

    
}

void Player::draw()
{
    if (m_state->m_debugging)
        debugDraw();

    // death animations
    if (!m_isAlive) {
        if (m_lastDirection == RIGHT) {
            m_brush_player.texture = m_sprites_death_right[m_death_frame];
        }
        else if (m_lastDirection == LEFT) {
            m_brush_player.texture = m_sprites_death_left[m_death_frame];
        }
    }
    // damage animations
    else if (m_hit_registered) {
        if (m_lastDirection == RIGHT) {
            m_brush_player.texture = m_sprites_hurt_right[m_gethit_frame];
        }
        else if (m_lastDirection == LEFT) {
            m_brush_player.texture = m_sprites_hurt_left[m_gethit_frame];
        }
    }
    // attack animations
    else if (m_is_attacking) {
        if (m_lastDirection == RIGHT) {
            m_brush_player.texture = m_sprites_attack_right[m_attack_frame];
        }
        else if (m_lastDirection == LEFT) {
            m_brush_player.texture = m_sprites_attack_left[m_attack_frame];
        }
    }
    // idle/movement animation
    else {
        const float idle_frame_duration = 0.1f;

        // update idle animation frame
        if (m_idle_time > 0 && !m_is_attacking) {
            m_idle_frame = static_cast<int>(m_idle_time / idle_frame_duration) % m_sprites_idle_right.size();
        }

        int s_move = 0;

        // movement animations
        if ((graphics::getKeyState(graphics::SCANCODE_W) && graphics::getKeyState(graphics::SCANCODE_A)) ||
            (graphics::getKeyState(graphics::SCANCODE_S) && graphics::getKeyState(graphics::SCANCODE_A))) {
            s_move = static_cast<int>(fmodf(m_pos_x * 5.f, m_sprites_right.size()));
            m_brush_player.texture = m_sprites_left[s_move];
        }
        else if (graphics::getKeyState(graphics::SCANCODE_S)) {
            s_move = static_cast<int>(fmodf(m_pos_y * 5.f, m_sprites_right.size()));
            m_brush_player.texture = m_sprites_right[s_move];
        }
        else if (graphics::getKeyState(graphics::SCANCODE_D)) {
            s_move = static_cast<int>(fmodf(m_pos_x * 5.f, m_sprites_right.size()));
            m_brush_player.texture = m_sprites_right[s_move];
        }
        else if (graphics::getKeyState(graphics::SCANCODE_A)) {
            s_move = static_cast<int>(fmodf(m_pos_x * 5.f, m_sprites_right.size()));
            m_brush_player.texture = m_sprites_left[s_move];
        }
        else if (graphics::getKeyState(graphics::SCANCODE_W)) {
            s_move = static_cast<int>(fmodf(10000.f - m_pos_y * 5.f, m_sprites_right.size()));
            m_brush_player.texture = m_sprites_right[s_move];
        }
        else {
            // idle animation
            if (m_lastDirection == RIGHT) {
                m_brush_player.texture = m_sprites_idle_right[m_idle_frame];
            }
            else if (m_lastDirection == LEFT) {
                m_brush_player.texture = m_sprites_idle_left[m_idle_frame];
            }
        }
    }

    // draw player
    graphics::drawRect(m_pos_x, m_pos_y - 0.1f, 1.5f, 0.77f, m_brush_player);
    graphics::resetPose();

    // draw the hp bar (to hp bar einai 2 koutia, 1 gia to prasino fill kai ena gia to aspromauro bg)
    m_brush_hpbar1.outline_opacity = 1.0f;
    m_brush_hpbar1.outline_width = 5.f;
    SETCOLOR(m_brush_hpbar1.outline_color, 0.0f, 0.0f, 0.0f);
    SETCOLOR(m_brush_hpbar1.fill_color, 1.0f, 1.0f, 1.0f)
    graphics::drawRect(1.95f, 0.5f, 5.f, 0.3f, m_brush_hpbar1);
 
    m_brush_hpbar2.outline_opacity = 1.0f;
    m_brush_hpbar2.outline_width = 4.f;
    SETCOLOR(m_brush_hpbar2.outline_color, 0.0f, 0.0f, 0.0f);
    SETCOLOR(m_brush_hpbar2.fill_color, 0.0f, 1.0f, 0.0f)
    graphics::drawRect((max_health + m_health)-8, 0.5f, 4.92f, 0.25f, m_brush_hpbar2);
}





void Player::debugDraw()
{
    m_brush_player_debug.fill_opacity = 0.1f;
    SETCOLOR(m_brush_player_debug.fill_color, 0.2f, 1.0f, 0.1f);
    SETCOLOR(m_brush_player_debug.outline_color, 0.3f, 1.0f, 0.2f);

    m_brush_attack_debug.fill_opacity = 0.1f;
    SETCOLOR(m_brush_attack_debug.fill_color, 1.0f, 0.2f, 0.1f);
    SETCOLOR(m_brush_attack_debug.outline_color, 1.0f, 0.2f, 0.2f);
    
    //draw player hitbox
    graphics::drawRect(m_pos_x, m_pos_y, m_width, m_height, m_brush_player_debug);
    
    //draw attack hitbox
    if (m_hitbox_active) {
        graphics::drawRect(m_attack_hitbox.m_pos_x, m_attack_hitbox.m_pos_y, m_attack_hitbox.m_width, m_attack_hitbox.m_height, m_brush_attack_debug);
    }
}