#pragma once
#include <SFML/Graphics.hpp>

// All magic numbers used across the game live here.
namespace Constants
{
    // ---- Window ----
    constexpr unsigned int WINDOW_WIDTH = 480;
    constexpr unsigned int WINDOW_HEIGHT = 720;
    constexpr const char *WINDOW_TITLE = "Doodle Jump";
    constexpr unsigned int FRAME_RATE_LIMIT = 60;

    // ---- Physics ----
    constexpr float GRAVITY = 900.f;
    constexpr float JUMP_VELOCITY = -650.f;
    constexpr float SPRING_JUMP_VELOCITY = -1000.f;
    constexpr float MONSTER_BOUNCE_VELOCITY = -1000.f; // landing on top of a monster gives a strong (spring-like) bounce
    // Shooting@Pose.png (62x60) is noticeably smaller on-canvas than
    // right_doodle/left_doodle (93x80), so it reads as a size drop when
    // the player starts shooting. Scale it up to visually match.
    constexpr float SHOOTING_POSE_SCALE = 1.4f;
    // The nose overlay's origin sits at its top edge; shift it up by
    // this many pixels above the muzzle point so it doesn't sit low
    // enough to cover the eyes on the shooting sprite.
    constexpr float NOSE_VERTICAL_OFFSET = 1.f;
    constexpr float PLAYER_MOVE_SPEED = 300.f;
    // Max jump height = v^2 / (2*g) = 650^2 / 1800 ~= 235 px.
    // BAND_HEIGHT (below) is kept comfortably under this so a single
    // jump can always cross one band, even accounting for the discrete
    // per-frame integration step.

    // ---- Player ----
    constexpr float PLAYER_WIDTH = 50.f;
    constexpr float PLAYER_HEIGHT = 50.f;
    constexpr float PLAYER_START_Y_RATIO = 0.8f;

    // ---- Platforms ----
    constexpr float PLATFORM_WIDTH = 70.f;
    constexpr float PLATFORM_HEIGHT = 20.f;
    constexpr float MOVING_PLATFORM_SPEED = 100.f;
    constexpr float BREAKABLE_FALL_SPEED = 250.f;

    // The world is divided into vertical bands of this height. Every
    // band is guaranteed to contain at least one solid (non-Breakable)
    // platform, so a single jump can always cover one band.
    constexpr float BAND_HEIGHT = 180.f;
    constexpr int INITIAL_BAND_COUNT = 6;

    // ---- Spawn probabilities ----
    constexpr double MOVING_PLATFORM_CHANCE = 0.30;
    constexpr double BREAKABLE_BONUS_CHANCE = 0.35;
    constexpr double SPRING_SPAWN_CHANCE = 0.15;

    // ---- Spring ----
    constexpr float SPRING_WIDTH = 24.f;
    constexpr float SPRING_HEIGHT = 24.f;
    constexpr float SPRING_COMPRESS_DURATION = 0.15f;
    constexpr float SPRING_COMPRESSED_SCALE_Y = 0.5f;

    // ---- Scroll / View ----
    constexpr float SCROLL_TRIGGER_RATIO = 0.5f;

    // ---- Score ----
    constexpr float SCORE_PER_UNIT_HEIGHT = 0.1f;

    // ---- UI ----
    constexpr const char *GAME_TITLE = "Doodle Jump";
    constexpr float BUTTON_SCALE = 0.5f;

    // =====================================================
    // ---- Phase 2 ----
    // =====================================================

    // ---- Difficulty ----
    enum class Difficulty
    {
        Easy,
        Medium,
        Hard
    };

    // ---- Monsters ----
    constexpr float MONSTER_WIDTH = 60.f;
    constexpr float MONSTER_HEIGHT = 60.f;
    constexpr float MONSTER_MOVE_SPEED = 80.f;
    constexpr double MONSTER_SPAWN_CHANCE = 0.35; // chance a band also gets a bonus monster
    // Monsters/holes only start appearing after the player has climbed
    // this much (world Y delta from start), so the very first jumps are
    // always safe.
    constexpr float HAZARD_SAFE_START_HEIGHT = 400.f;

    constexpr int MONSTER_HEALTH_EASY = 1;
    constexpr int MONSTER_HEALTH_MEDIUM = 3;
    constexpr int MONSTER_HEALTH_HARD = 3;

    // ---- Shooting ----
    constexpr float BULLET_SPEED = 500.f;
    constexpr float BULLET_RADIUS = 8.f;
    constexpr float FIRE_INTERVAL_EASY = 0.18f;   // faster fire rate
    constexpr float FIRE_INTERVAL_MEDIUM = 0.45f; // slower fire rate
    constexpr float FIRE_INTERVAL_HARD = 0.45f;

    // ---- Holes (Hard difficulty only) ----
    constexpr float HOLE_SMALL_RADIUS = 20.f;
    constexpr float HOLE_LARGE_RADIUS = 32.f;
    constexpr double HOLE_SPAWN_CHANCE = 0.30; // chance a band also gets a bonus hole (Hard only)
    constexpr float HOLE_SUCK_DURATION = 0.8f; // seconds for the shrink-and-suck animation

    // ---- Settings ----
    constexpr int DEFAULT_VOLUME = 70; // 0-100

    // ---- Asset file names (relative to assets/ and fonts/) ----
    namespace Assets
    {
        constexpr const char *BACKGROUND = "background.png";
        constexpr const char *NORMAL_PLATFORM = "normal_platform.png";
        constexpr const char *MOVING_PLATFORM = "moving_platform.png";
        constexpr const char *BROKEN_PLATFORM = "broken_platform.png";
        constexpr const char *SPRING_SPRITE = "spring_sprite.png";
        constexpr const char *LEFT_DOODLE = "left_doodle.png";
        constexpr const char *RIGHT_DOODLE = "right_doodle.png";
        constexpr const char *SHOOTING_POSE = "Shooting@Pose.png";
        constexpr const char *NOSE = "Nose.png";
        constexpr const char *START_BUTTON = "start_button.png";
        constexpr const char *MENU_BUTTON = "menu_button.png";
        constexpr const char *RESTART_BUTTON = "restart_button.png";
        constexpr const char *SETTINGS_BUTTON = "Settings_button.png";
        constexpr const char *BACK_BUTTON = "back_button.png";
        constexpr const char *MONSTER_BLUE = "BlueMonster.png";
        constexpr const char *MONSTER_GREEN = "green_monster.png";
        constexpr const char *HOLE_SMALL = "hole.png";
        constexpr const char *HOLE_LARGE = "hole@2x.png";
        constexpr const char *BULLET = "bullet.png";
        constexpr const char *FONT = "ariblk.ttf";

        constexpr const char *SOUND_JUMP = "Jumping_Sound.wav";
        constexpr const char *SOUND_LOSE = "Loosing_Sound.wav";
        constexpr const char *SOUND_SHOOT = "Shooting_Sound.wav";
        constexpr const char *MUSIC_MENU = "MainMenu_Song.flac";
    }

    // ---- Paths ----
    namespace Paths
    {
        constexpr const char *ASSETS_DIR = "assets/";
        constexpr const char *FONTS_DIR = "fonts/";
        constexpr const char *SOUNDS_DIR = "sounds/";
        constexpr const char *HIGHSCORE_FILE = "highscore.txt";
        constexpr const char *SETTINGS_FILE = "settings.txt";
    }

    // ---- Colors ----
    namespace Colors
    {
        const sf::Color BACKGROUND_FALLBACK = sf::Color(135, 206, 235);
        const sf::Color TEXT_PRIMARY = sf::Color::Black;
        const sf::Color TEXT_GAME_OVER = sf::Color(214, 66, 66);
    }
}