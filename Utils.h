#pragma once

#include <raylib.h>
#include <raymath.h>
#include <string>

#include "Mine_Field.h"

Vector2 handle_mouse_input(int& mouse_key, double& press_time, bool& is_pressed, int& button);

void handle_camera_movement(Mine_Field& mine_field, Vector2 movement, Camera2D& camera);

void handle_camera_zoom(Mine_Field& mine_field, Vector2 zoom, Camera2D& camera);

void draw_text_box(float pos_x, float pos_y, float height, float width, std::string text, std::string& data, int& id, int box_id);

void draw_text_box(float pos_x, float pos_y, float height, float width, std::string text, std::string& data);

bool draw_button_box(float pos_x, float pos_y, float height, float width, std::string text);

bool main_menu(int& row, int& column, int& mines, int& id);

void update_camera_offset(Camera2D& camera);

bool HUD(int mine_count, int time_elapsed, bool is_over);