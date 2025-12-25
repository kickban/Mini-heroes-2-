#include <SFML/Audio.hpp>
#include <SFML/Graphics.hpp>
#include <vector>
#include <iostream>
#include <cstdlib>
#include <ctime>





float frame_duration = 0.8f;
bool game_menu = true;
enum Character_state { Idle, Moving, Attack, Death, Damage };




std::vector<sf::Sprite>potion_sprites;
std::vector<bool>potions_availability;
std::vector<sf::Vector2f>potions_positions;





std::vector<sf::RectangleShape>health_bar_vector;
std::vector<sf::RectangleShape>xp_bar_vector;





std::vector<sf::Sprite>enemies;
std::vector<sf::RectangleShape> enemies_hitbox;
std::vector<bool> enemy_player_nearbys;
std::vector<std::string> enemies_direction;
std::vector<Character_state>enemies_character_state;
std::vector<int>enemies_health;
std::vector<bool>enemies_swinging;
std::vector<bool>enemies_alive;
std::vector<float>enemies_idle_left_animation_timer;
std::vector<int>enemies_idle_left_current_frame;
std::vector<float>enemies_idle_right_animation_timer;
std::vector<int>enemies_idle_right_current_frame;
std::vector<float>enemies_idle_up_animation_timer;
std::vector<int>enemies_idle_up_current_frame;
std::vector<float>enemies_idle_down_animation_timer;
std::vector<int>enemies_idle_down_current_frame;
std::vector<float>enemies_move_left_animation_timer;
std::vector<int>enemies_move_left_current_frame;
std::vector<float>enemies_move_right_animation_timer;
std::vector<int>enemies_move_right_current_frame;
std::vector<float>enemies_move_up_animation_timer;
std::vector<int>enemies_move_up_current_frame;
std::vector<float>enemies_move_down_animation_timer;
std::vector<int>enemies_move_down_current_frame;
std::vector<float>enemies_attack_up_animation_timer;
std::vector<int>enemies_attack_up_current_frame;
std::vector<float>enemies_attack_down_animation_timer;
std::vector<int>enemies_attack_down_current_frame;
std::vector<float>enemies_attack_left_animation_timer;
std::vector<int>enemies_attack_left_current_frame;
std::vector<float>enemies_attack_right_animation_timer;
std::vector<int>enemies_attack_right_current_frame;
std::vector<float>enemies_damage_up_animation_timer;
std::vector<int>enemies_damage_up_current_frame;
std::vector<float>enemies_damage_down_animation_timer;
std::vector<int>enemies_damage_down_current_frame;
std::vector<float>enemies_damage_left_animation_timer;
std::vector<int>enemies_damage_left_current_frame;
std::vector<float>enemies_damage_right_animation_timer;
std::vector<int>enemies_damage_right_current_frame;
std::vector<float>enemies_death_animation_timer;
std::vector<int>enemies_death_current_frame;
std::vector<float> enemies_cooldown_between_moves_timer;
std::vector<sf::Clock>enemies_movement_cooldown_clock;
std::vector<sf::Clock>enemies_swing_duration_clock;






enum CellData
{
    plains_tile,
    plains_tile_2,
    plains_tile_3,
    plains_tile_4,
    plains_tile_5,
    plains_tile_6,
    plains_tile_7,
    plains_tile_8,
    plains_tile_9,
    plains_tile_10,
    plains_tile_11,
    plains_tile_12,
    plains_tile_13,
    plains_tile_14,
    plains_tile_15,
    objects_tile,
    objects_tile_2,
    objects_tile_3,
    objects_tile_4,
    objects_tile_5,
    objects_tile_6,
    objects_tile_7,
    objects_tile_8,
    objects_tile_9,
    objects_tile_10,
    objects_tile_11,
    objects_tile_12,
    objects_tile_13,
    objects_tile_14,
    objects_tile_15,
    objects_tile_16,
    objects_tile_17,
    objects_tile_18,
    objects_tile_19,
    objects_tile_20,
    objects_tile_21,
    grass,
    fences_tile,
    fences_tile_2,
    fences_tile_3,
    fences_tile_4,
    fences_tile_5,
    fences_tile_6,
};
std::vector<sf::IntRect>map_tiles;
std::vector<CellData>map_data;
std::vector<sf::Sprite>map_sprites;
std::vector<sf::Vector2f>map_tiles_position;
std::vector<sf::Vector2i> inaccessible_positions;
//sf::Vector2i map_size(sf::Vector2i(0, 0));
std::vector<sf::Vector2i> level_transition_positions;
std::vector<sf::Vector2f>enemy_positions;





int tile_size = 16;//40
int tile_width = 20;
int tile_height = 20;





unsigned int window_size_x = 800;
unsigned int window_size_y = 608;
sf::Vector2u ui_size(0, 90);





void create_enemies_positions(int enemy_amount) {
    for (size_t iterator = 0; iterator < enemy_amount; iterator++)
    {
        int random_number;
        while (true) {
            random_number = 0 + rand() % ((map_sprites.size() - 1) - 0 + 1);
            sf::Sprite sprite = map_sprites[random_number];
            sf::Texture texture = sprite.getTexture();
            if (texture.getSize() == sf::Vector2u(16, 16)) {
                break;
            }
        }
        enemy_positions.push_back(map_sprites[random_number].getPosition());
    }
}





int manhattan_distance(sf::Vector2i position_a, sf::Vector2i position_b) {
    return std::abs(position_a.x-position_b.x) + std::abs(position_a.y - position_b.y);
}





std::string get_direction(sf::Vector2i from_position, sf::Vector2i to_position) {
    std::string direction = "";
    if (std::abs(from_position.x - to_position.x) > std::abs(to_position.y-to_position.y)) {
        if (to_position.x > from_position.x) {
            direction = "right";
        }
        else {
            direction = "left";
        }
    }
    else if (to_position.y != from_position.y) {
        if (to_position.y > from_position.y) {
            direction="down";
        }
        else {
            direction = "up";
        }
    }
    else {
        int a = 0;
    }
    return direction;
}





void load_map(std::string map_path,sf::Texture &tile_texture, sf::Texture& tile_texture_2, sf::Texture& tile_texture_3, sf::Texture& tile_texture_4, sf::Texture& tile_texture_5) {
    sf::Image image_data;
    image_data.loadFromFile(map_path);
    //map_size = sf::Vector2i(image_data.getSize());
    for (int iterator = 0; iterator < tile_height; iterator++) {
        for (int iterator_2 = 0; iterator_2 < tile_width; iterator_2++) {
            sf::Color cell_color = image_data.getPixel(sf::Vector2u(iterator_2, iterator));
            /*if (cell_color == sf::Color::Black)
            {
                map_data.push_back(plains_tile);
                map_tiles_position.push_back(sf::Vector2f(iterator_2 * tile_size, iterator * tile_size));
            }
            else if (cell_color == sf::Color::Red)
            {
                map_data.push_back(plains_tile_2);
                map_tiles_position.push_back(sf::Vector2f(iterator_2 * tile_size, iterator * tile_size));
            }
            else if (cell_color == sf::Color::Blue)
            {
                map_data.push_back(plains_tile_3);
                map_tiles_position.push_back(sf::Vector2f(iterator_2 * tile_size, iterator * tile_size));
            }
            else if (cell_color == sf::Color(255, 128, 0))
            {
                map_data.push_back(plains_tile_4);
                map_tiles_position.push_back(sf::Vector2f(iterator_2 * tile_size, iterator * tile_size));
            }
            else if (cell_color == sf::Color(128, 255, 128))
            {
                map_data.push_back(plains_tile_5);
                map_tiles_position.push_back(sf::Vector2f(iterator_2 * tile_size, iterator * tile_size));
            }
            else if (cell_color == sf::Color(192, 192, 192))
            {
                map_data.push_back(plains_tile_6);
                map_tiles_position.push_back(sf::Vector2f(iterator_2 * tile_size, iterator * tile_size));
            }
            else if (cell_color == sf::Color(255, 0, 255))
            {
                map_data.push_back(plains_tile_7);
                map_tiles_position.push_back(sf::Vector2f(iterator_2 * tile_size, iterator * tile_size));
            }
            else if (cell_color == sf::Color(0, 128, 128))
            {
                map_data.push_back(plains_tile_8);
                map_tiles_position.push_back(sf::Vector2f(iterator_2 * tile_size, iterator * tile_size));
            }
            else if (cell_color == sf::Color::Yellow)
            {
                map_data.push_back(plains_tile_9);
                map_tiles_position.push_back(sf::Vector2f(iterator_2 * tile_size, iterator * tile_size));
            }
            else if (cell_color == sf::Color::Green)
            {
                map_data.push_back(plains_tile_10);
                map_tiles_position.push_back(sf::Vector2f(iterator_2 * tile_size, iterator * tile_size));
            }*/
            if (cell_color == sf::Color::White)
            {
                map_data.push_back(grass);
                map_tiles_position.push_back(sf::Vector2f(iterator_2 * tile_size, iterator * tile_size));
            }
            else if (cell_color == sf::Color::Black)
            {
                map_data.push_back(plains_tile);
                map_tiles_position.push_back(sf::Vector2f(iterator_2 * tile_size, iterator * tile_size));
            }
            else if (cell_color == sf::Color::Red)
            {
                map_data.push_back(plains_tile_2);
                map_tiles_position.push_back(sf::Vector2f(iterator_2 * tile_size, iterator * tile_size));
            }
            else if (cell_color == sf::Color::Blue)
            {
                map_data.push_back(plains_tile_3);
                map_tiles_position.push_back(sf::Vector2f(iterator_2 * tile_size, iterator * tile_size));
            }
            else if (cell_color == sf::Color(255, 255, 128))
            {
                map_data.push_back(plains_tile_4);
                map_tiles_position.push_back(sf::Vector2f(iterator_2 * tile_size, iterator * tile_size));
            }
            else if (cell_color == sf::Color(128, 255, 128))
            {
                map_data.push_back(plains_tile_5);
                map_tiles_position.push_back(sf::Vector2f(iterator_2 * tile_size, iterator * tile_size));
            }
            else if (cell_color == sf::Color(0, 255, 128))
            {
                map_data.push_back(plains_tile_6);
                map_tiles_position.push_back(sf::Vector2f(iterator_2 * tile_size, iterator * tile_size));
            }
            else if (cell_color == sf::Color(128, 255, 255))
            {
                map_data.push_back(plains_tile_7);
                map_tiles_position.push_back(sf::Vector2f(iterator_2 * tile_size, iterator * tile_size));
            }
            else if (cell_color == sf::Color(0, 128, 255))
            {
                map_data.push_back(plains_tile_8);
                map_tiles_position.push_back(sf::Vector2f(iterator_2 * tile_size, iterator * tile_size));
            }
            else if (cell_color == sf::Color(255, 128, 192))
            {
                map_data.push_back(plains_tile_9);
                map_tiles_position.push_back(sf::Vector2f(iterator_2 * tile_size, iterator * tile_size));
            }
            else if (cell_color == sf::Color(255, 128, 255))
            {
                map_data.push_back(plains_tile_10);
                map_tiles_position.push_back(sf::Vector2f(iterator_2 * tile_size, iterator * tile_size));
            }
            else if (cell_color == sf::Color(255, 255, 0))
            {
                map_data.push_back(plains_tile_11);
                map_tiles_position.push_back(sf::Vector2f(iterator_2 * tile_size, iterator * tile_size));
            }
            else if (cell_color == sf::Color(64, 0, 64))
            {
                map_data.push_back(plains_tile_12);
                map_tiles_position.push_back(sf::Vector2f(iterator_2 * tile_size, iterator * tile_size));
            }
            else if (cell_color == sf::Color(128, 0, 255))
            {
                map_data.push_back(plains_tile_13);
                map_tiles_position.push_back(sf::Vector2f(iterator_2 * tile_size, iterator * tile_size));
            }
            else if (cell_color == sf::Color(192, 192, 192))
            {
                map_data.push_back(objects_tile);
                map_tiles_position.push_back(sf::Vector2f(iterator_2 * tile_size, iterator * tile_size));
            }
            else if (cell_color == sf::Color(64, 128, 128))
            {
                map_data.push_back(objects_tile_2);
                map_tiles_position.push_back(sf::Vector2f(iterator_2 * tile_size, iterator * tile_size));
            }
            else if (cell_color == sf::Color(128, 128, 128))
            {
                map_data.push_back(objects_tile_3);
                map_tiles_position.push_back(sf::Vector2f(iterator_2 * tile_size, iterator * tile_size));
            }
            else if (cell_color == sf::Color(128, 128, 64))
            {
                map_data.push_back(objects_tile_4);
                map_tiles_position.push_back(sf::Vector2f(iterator_2 * tile_size, iterator * tile_size));
            }
            else if (cell_color == sf::Color(128, 128, 0))
            {
                map_data.push_back(objects_tile_5);
                map_tiles_position.push_back(sf::Vector2f(iterator_2 * tile_size, iterator * tile_size));
            }
            else if (cell_color == sf::Color(64, 0, 128))
            {
                map_data.push_back(objects_tile_6);
                map_tiles_position.push_back(sf::Vector2f(iterator_2 * tile_size, iterator * tile_size));
            }
            else if (cell_color == sf::Color(64, 0, 0))
            {
                map_data.push_back(objects_tile_7);
                map_tiles_position.push_back(sf::Vector2f(iterator_2 * tile_size, iterator * tile_size));
            }
            else if (cell_color == sf::Color(0, 0, 64))
            {
                map_data.push_back(objects_tile_8);
                map_tiles_position.push_back(sf::Vector2f(iterator_2 * tile_size, iterator * tile_size));
            }
            else if (cell_color == sf::Color(0, 0, 128))
            {
                map_data.push_back(objects_tile_9);
                map_tiles_position.push_back(sf::Vector2f(iterator_2 * tile_size, iterator * tile_size));
            }
            else if (cell_color == sf::Color(0, 64, 64))
            {
                map_data.push_back(objects_tile_10);
                map_tiles_position.push_back(sf::Vector2f(iterator_2 * tile_size, iterator * tile_size));
            }
            else if (cell_color == sf::Color(0, 64, 0))
            {
                map_data.push_back(objects_tile_11);
                map_tiles_position.push_back(sf::Vector2f(iterator_2 * tile_size, iterator * tile_size));
            }
            else if (cell_color == sf::Color(128, 64, 0))
            {
                map_data.push_back(objects_tile_12);
                map_tiles_position.push_back(sf::Vector2f(iterator_2 * tile_size, iterator * tile_size));
            }
            else if (cell_color == sf::Color(255, 1, 0))
            {
                map_data.push_back(plains_tile_14);
                map_tiles_position.push_back(sf::Vector2f(iterator_2* tile_size, iterator* tile_size));
            }
            else if (cell_color == sf::Color(1, 255, 128))
            {
                map_data.push_back(plains_tile_15);
                map_tiles_position.push_back(sf::Vector2f(iterator_2* tile_size, iterator* tile_size));
            }
            else if (cell_color == sf::Color(128, 0, 128))
            {
                map_data.push_back(objects_tile_13);
                map_tiles_position.push_back(sf::Vector2f(iterator_2 * tile_size, iterator * tile_size));
            }
            else if (cell_color == sf::Color(129, 0, 128))
            {
                map_data.push_back(objects_tile_14);
                map_tiles_position.push_back(sf::Vector2f(iterator_2 * tile_size, iterator * tile_size));
                }
            else if (cell_color == sf::Color(130, 0, 128))
            {
                map_data.push_back(objects_tile_15);
                map_tiles_position.push_back(sf::Vector2f(iterator_2 * tile_size, iterator * tile_size));
                }
            else if (cell_color == sf::Color(131, 0, 128))
            {
                map_data.push_back(objects_tile_16);
                map_tiles_position.push_back(sf::Vector2f(iterator_2 * tile_size, iterator * tile_size));
                }
            else if (cell_color == sf::Color(129, 255, 255))
            {
                map_data.push_back(fences_tile);
                map_tiles_position.push_back(sf::Vector2f(iterator_2 * tile_size, iterator * tile_size));
            }
            else if (cell_color == sf::Color(3, 128, 255))
            {
                map_data.push_back(fences_tile_2);
                map_tiles_position.push_back(sf::Vector2f(iterator_2 * tile_size, iterator * tile_size));
            }
            else if (cell_color == sf::Color(25, 128, 255))
            {
                map_data.push_back(fences_tile_3);
                map_tiles_position.push_back(sf::Vector2f(iterator_2 * tile_size, iterator * tile_size));
                }
            else if (cell_color == sf::Color(36, 128, 255))
            {
                map_data.push_back(fences_tile_4);
                map_tiles_position.push_back(sf::Vector2f(iterator_2 * tile_size, iterator * tile_size));
                }
            else if (cell_color == sf::Color(37, 128, 255))
            {
                map_data.push_back(fences_tile_5);
                map_tiles_position.push_back(sf::Vector2f(iterator_2 * tile_size, iterator * tile_size));
                }
            else if (cell_color == sf::Color(38, 128, 255))
            {
                map_data.push_back(fences_tile_6);
                map_tiles_position.push_back(sf::Vector2f(iterator_2 * tile_size, iterator * tile_size));
            }
            else if (cell_color == sf::Color(39, 128, 255))
            {
                map_data.push_back(objects_tile_17);
                map_tiles_position.push_back(sf::Vector2f(iterator_2 * tile_size, iterator * tile_size));
                }
            else if (cell_color == sf::Color(40, 128, 255))
            {
                map_data.push_back(objects_tile_18);
                map_tiles_position.push_back(sf::Vector2f(iterator_2 * tile_size, iterator * tile_size));
                }
            else if (cell_color == sf::Color(41, 128, 255))
            {
                map_data.push_back(objects_tile_19);
                map_tiles_position.push_back(sf::Vector2f(iterator_2 * tile_size, iterator * tile_size));
                }
            else if (cell_color == sf::Color(42, 128, 255))
            {
                map_data.push_back(objects_tile_20);
                map_tiles_position.push_back(sf::Vector2f(iterator_2 * tile_size, iterator * tile_size));
            }
            else if (cell_color == sf::Color(254, 174, 201))
            {
                map_data.push_back(objects_tile_21);
                map_tiles_position.push_back(sf::Vector2f(iterator_2 * tile_size, iterator * tile_size));
            }
            else
            {

            }
            


        }
    }
    for (unsigned int iterator = 0; iterator < map_data.size(); iterator++) {
        if (map_data[iterator] == plains_tile) {
            int a = 0;
            //sf::Texture tile_texture;
            //tile_texture.loadFromFile(texture_path,false, sf::IntRect({ 67,50, }, {tile_size,tile_size }));
            //map_textures.push_back(tile_texture);
            sf::Sprite tile_sprite(tile_texture, map_tiles[0]);
            tile_sprite.setPosition(map_tiles_position[iterator]);
            map_sprites.push_back(tile_sprite);
        }
        else if (map_data[iterator] == plains_tile_2) {
            sf::Sprite tile_sprite(tile_texture, map_tiles[1]);
            tile_sprite.setPosition(map_tiles_position[iterator]);
            map_sprites.push_back(tile_sprite);
        }
        else if (map_data[iterator] == plains_tile_3) {
            sf::Sprite tile_sprite(tile_texture, map_tiles[2]);
            tile_sprite.setPosition(map_tiles_position[iterator]);
            map_sprites.push_back(tile_sprite);
        }
        else if (map_data[iterator] == plains_tile_4) {
            sf::Sprite tile_sprite(tile_texture, map_tiles[3]);
            tile_sprite.setPosition(map_tiles_position[iterator]);
            map_sprites.push_back(tile_sprite);
        }
        else if (map_data[iterator] == plains_tile_5) {
            sf::Sprite tile_sprite(tile_texture, map_tiles[4]);
            tile_sprite.setPosition(map_tiles_position[iterator]);
            map_sprites.push_back(tile_sprite);
        }
        else if (map_data[iterator] == plains_tile_6) {
            sf::Sprite tile_sprite(tile_texture, map_tiles[5]);
            tile_sprite.setPosition(map_tiles_position[iterator]);
            map_sprites.push_back(tile_sprite);
        }
        else if (map_data[iterator] == plains_tile_7) {
            sf::Sprite tile_sprite(tile_texture, map_tiles[6]);
            tile_sprite.setPosition(map_tiles_position[iterator]);
            map_sprites.push_back(tile_sprite);
        }
        else if (map_data[iterator] == plains_tile_8) {
            sf::Sprite tile_sprite(tile_texture, map_tiles[7]);
            tile_sprite.setPosition(map_tiles_position[iterator]);
            map_sprites.push_back(tile_sprite);
        }
        else if (map_data[iterator] == plains_tile_9) {
            sf::Sprite tile_sprite(tile_texture, map_tiles[8]);
            tile_sprite.setPosition(map_tiles_position[iterator]);
            map_sprites.push_back(tile_sprite);
        }
        else if (map_data[iterator] == plains_tile_10) {
            sf::Sprite tile_sprite(tile_texture, map_tiles[9]);
            tile_sprite.setPosition(map_tiles_position[iterator]);
            map_sprites.push_back(tile_sprite);
        }
        else if (map_data[iterator] == plains_tile_11) {
            sf::Sprite tile_sprite(tile_texture, map_tiles[10]);
            tile_sprite.setPosition(map_tiles_position[iterator]);
            map_sprites.push_back(tile_sprite);
        }
        else if (map_data[iterator] == plains_tile_12) {
            sf::Sprite tile_sprite(tile_texture, map_tiles[11]);
            tile_sprite.setPosition(map_tiles_position[iterator]);
            map_sprites.push_back(tile_sprite);
        }
        else if (map_data[iterator] == plains_tile_13) {
            sf::Sprite tile_sprite(tile_texture, map_tiles[12]);
            tile_sprite.setPosition(map_tiles_position[iterator]);
            map_sprites.push_back(tile_sprite);
        }
        else if (map_data[iterator] == objects_tile) {
            sf::Sprite tile_sprite(tile_texture_3, map_tiles[13]);
            tile_sprite.setPosition(map_tiles_position[iterator]);
            map_sprites.push_back(tile_sprite);




            inaccessible_positions.push_back(sf::Vector2i(map_tiles_position[iterator].x / tile_size, map_tiles_position[iterator].y / tile_size));
        }
        else if (map_data[iterator] == objects_tile_2) {
            sf::Sprite tile_sprite(tile_texture_3, map_tiles[14]);
            tile_sprite.setPosition(map_tiles_position[iterator]);
            map_sprites.push_back(tile_sprite);




            inaccessible_positions.push_back(sf::Vector2i(map_tiles_position[iterator].x / tile_size, map_tiles_position[iterator].y / tile_size));
        }
        else if (map_data[iterator] == objects_tile_3) {
            sf::Sprite tile_sprite(tile_texture_3, map_tiles[15]);
            tile_sprite.setPosition(map_tiles_position[iterator]);
            map_sprites.push_back(tile_sprite);
            inaccessible_positions.push_back(sf::Vector2i(map_tiles_position[iterator].x / tile_size, map_tiles_position[iterator].y / tile_size));
        }
        else if (map_data[iterator] == objects_tile_4) {
            sf::Sprite tile_sprite(tile_texture_3, map_tiles[16]);
            tile_sprite.setPosition(map_tiles_position[iterator]);
            map_sprites.push_back(tile_sprite);
            inaccessible_positions.push_back(sf::Vector2i(map_tiles_position[iterator].x / tile_size, map_tiles_position[iterator].y / tile_size));
        }
        else if (map_data[iterator] == objects_tile_5) {
            sf::Sprite tile_sprite(tile_texture_3, map_tiles[17]);
            tile_sprite.setPosition(map_tiles_position[iterator]);
            map_sprites.push_back(tile_sprite);
            inaccessible_positions.push_back(sf::Vector2i(map_tiles_position[iterator].x / tile_size, map_tiles_position[iterator].y / tile_size));
        }
        else if (map_data[iterator] == objects_tile_6) {
            sf::Sprite tile_sprite(tile_texture_3, map_tiles[18]);
            tile_sprite.setPosition(map_tiles_position[iterator]);
            map_sprites.push_back(tile_sprite);
            inaccessible_positions.push_back(sf::Vector2i(map_tiles_position[iterator].x / tile_size, map_tiles_position[iterator].y / tile_size));
        }
        else if (map_data[iterator] == objects_tile_7) {
            sf::Sprite tile_sprite(tile_texture_3, map_tiles[19]);
            tile_sprite.setPosition(map_tiles_position[iterator]);
            map_sprites.push_back(tile_sprite);
            inaccessible_positions.push_back(sf::Vector2i(map_tiles_position[iterator].x / tile_size, map_tiles_position[iterator].y / tile_size));
        }
        else if (map_data[iterator] == objects_tile_8) {
            sf::Sprite tile_sprite(tile_texture_3, map_tiles[20]);
            tile_sprite.setPosition(map_tiles_position[iterator]);
            map_sprites.push_back(tile_sprite);
            inaccessible_positions.push_back(sf::Vector2i(map_tiles_position[iterator].x / tile_size, map_tiles_position[iterator].y / tile_size));
        }
        else if (map_data[iterator] == objects_tile_9) {
            sf::Sprite tile_sprite(tile_texture_3, map_tiles[21]);
            tile_sprite.setPosition(map_tiles_position[iterator]);
            map_sprites.push_back(tile_sprite);
            inaccessible_positions.push_back(sf::Vector2i(map_tiles_position[iterator].x / tile_size, map_tiles_position[iterator].y / tile_size));
        }
        else if (map_data[iterator] == objects_tile_10) {
            sf::Sprite tile_sprite(tile_texture_3, map_tiles[22]);
            tile_sprite.setPosition(map_tiles_position[iterator]);
            map_sprites.push_back(tile_sprite);
            inaccessible_positions.push_back(sf::Vector2i(map_tiles_position[iterator].x / tile_size, map_tiles_position[iterator].y / tile_size));
        }
        else if (map_data[iterator] == objects_tile_11) {
            sf::Sprite tile_sprite(tile_texture_3, map_tiles[23]);
            tile_sprite.setPosition(map_tiles_position[iterator]);
            map_sprites.push_back(tile_sprite);
            inaccessible_positions.push_back(sf::Vector2i(map_tiles_position[iterator].x / tile_size, map_tiles_position[iterator].y / tile_size));
        }
        else if (map_data[iterator] == objects_tile_12) {
            sf::Sprite tile_sprite(tile_texture_3, map_tiles[24]);
            tile_sprite.setPosition(map_tiles_position[iterator]);
            map_sprites.push_back(tile_sprite);
            inaccessible_positions.push_back(sf::Vector2i(map_tiles_position[iterator].x / tile_size, map_tiles_position[iterator].y / tile_size));
        }
        else if (map_data[iterator] == plains_tile_14) {
            sf::Sprite tile_sprite(tile_texture, map_tiles[25]);
            tile_sprite.setPosition(map_tiles_position[iterator]);
            map_sprites.push_back(tile_sprite);
            }
        else if (map_data[iterator] == plains_tile_15) {
            sf::Sprite tile_sprite(tile_texture, map_tiles[26]);
            tile_sprite.setPosition(map_tiles_position[iterator]);
            map_sprites.push_back(tile_sprite);
            }
        else if (map_data[iterator] == objects_tile_13) {
            sf::Sprite tile_sprite(tile_texture_3, map_tiles[27]);
            tile_sprite.setPosition(map_tiles_position[iterator]);
            map_sprites.push_back(tile_sprite);
            inaccessible_positions.push_back(sf::Vector2i(map_tiles_position[iterator].x / tile_size, map_tiles_position[iterator].y / tile_size));
        }
        else if (map_data[iterator] == objects_tile_14) {
            sf::Sprite tile_sprite(tile_texture_3, map_tiles[28]);
            tile_sprite.setPosition(map_tiles_position[iterator]);
            map_sprites.push_back(tile_sprite);
            inaccessible_positions.push_back(sf::Vector2i(map_tiles_position[iterator].x / tile_size, map_tiles_position[iterator].y / tile_size));
            }
        else if (map_data[iterator] == objects_tile_15) {
            sf::Sprite tile_sprite(tile_texture_3, map_tiles[29]);
            tile_sprite.setPosition(map_tiles_position[iterator]);
            map_sprites.push_back(tile_sprite);
            inaccessible_positions.push_back(sf::Vector2i(map_tiles_position[iterator].x / tile_size, map_tiles_position[iterator].y / tile_size));
        }
        else if (map_data[iterator] == objects_tile_16) {
            sf::Sprite tile_sprite(tile_texture_3, map_tiles[30]);
            tile_sprite.setPosition(map_tiles_position[iterator]);
            map_sprites.push_back(tile_sprite);
            inaccessible_positions.push_back(sf::Vector2i(map_tiles_position[iterator].x / tile_size, map_tiles_position[iterator].y / tile_size));
            }
        else if (map_data[iterator] == fences_tile) {
            sf::Sprite tile_sprite(tile_texture_5, map_tiles[31]);
            tile_sprite.setPosition(map_tiles_position[iterator]);
            map_sprites.push_back(tile_sprite);
            inaccessible_positions.push_back(sf::Vector2i(map_tiles_position[iterator].x / tile_size, map_tiles_position[iterator].y / tile_size));
        }
        else if (map_data[iterator] == fences_tile_2) {
            sf::Sprite tile_sprite(tile_texture_5, map_tiles[32]);
            tile_sprite.setPosition(map_tiles_position[iterator]);
            map_sprites.push_back(tile_sprite);
            inaccessible_positions.push_back(sf::Vector2i(map_tiles_position[iterator].x / tile_size, map_tiles_position[iterator].y / tile_size));
            }
        else if (map_data[iterator] == fences_tile_3) {
            sf::Sprite tile_sprite(tile_texture_5, map_tiles[33]);
            tile_sprite.setPosition(map_tiles_position[iterator]);
            map_sprites.push_back(tile_sprite);
            inaccessible_positions.push_back(sf::Vector2i(map_tiles_position[iterator].x / tile_size, map_tiles_position[iterator].y / tile_size));
                }
        else if (map_data[iterator] == fences_tile_4) {
            sf::Sprite tile_sprite(tile_texture_5, map_tiles[34]);
            tile_sprite.setPosition(map_tiles_position[iterator]);
            map_sprites.push_back(tile_sprite);
            inaccessible_positions.push_back(sf::Vector2i(map_tiles_position[iterator].x / tile_size, map_tiles_position[iterator].y / tile_size));
            }
        else if (map_data[iterator] == fences_tile_5) {
            sf::Sprite tile_sprite(tile_texture_5, map_tiles[35]);
            tile_sprite.setPosition(map_tiles_position[iterator]);
            map_sprites.push_back(tile_sprite);
            inaccessible_positions.push_back(sf::Vector2i(map_tiles_position[iterator].x / tile_size, map_tiles_position[iterator].y / tile_size));
            }
        else if (map_data[iterator] == fences_tile_6) {
            sf::Sprite tile_sprite(tile_texture_5, map_tiles[36]);
            tile_sprite.setPosition(map_tiles_position[iterator]);
            map_sprites.push_back(tile_sprite);
            inaccessible_positions.push_back(sf::Vector2i(map_tiles_position[iterator].x / tile_size, map_tiles_position[iterator].y / tile_size));
            }
        else if (map_data[iterator] == objects_tile_17) {
            sf::Sprite tile_sprite(tile_texture_3, map_tiles[37]);
            tile_sprite.setPosition(map_tiles_position[iterator]);
            map_sprites.push_back(tile_sprite);
            inaccessible_positions.push_back(sf::Vector2i(map_tiles_position[iterator].x / tile_size, map_tiles_position[iterator].y / tile_size));
        }
        else if (map_data[iterator] == objects_tile_18) {
            sf::Sprite tile_sprite(tile_texture_3, map_tiles[38]);
            tile_sprite.setPosition(map_tiles_position[iterator]);
            map_sprites.push_back(tile_sprite);
            inaccessible_positions.push_back(sf::Vector2i(map_tiles_position[iterator].x / tile_size, map_tiles_position[iterator].y / tile_size));
            }
        else if (map_data[iterator] == objects_tile_19) {
                sf::Sprite tile_sprite(tile_texture_3, map_tiles[39]);
                tile_sprite.setPosition(map_tiles_position[iterator]);
                map_sprites.push_back(tile_sprite);
                inaccessible_positions.push_back(sf::Vector2i(map_tiles_position[iterator].x / tile_size, map_tiles_position[iterator].y / tile_size));
                }
        else if (map_data[iterator] == objects_tile_20) {
            sf::Sprite tile_sprite(tile_texture_3, map_tiles[40]);
            tile_sprite.setPosition(map_tiles_position[iterator]);
            map_sprites.push_back(tile_sprite);
            inaccessible_positions.push_back(sf::Vector2i(map_tiles_position[iterator].x / tile_size, map_tiles_position[iterator].y / tile_size));
            }
        else if (map_data[iterator] == objects_tile_21) {
            sf::Sprite tile_sprite(tile_texture_3, map_tiles[41]);
            tile_sprite.setPosition(map_tiles_position[iterator]);
            map_sprites.push_back(tile_sprite);
            inaccessible_positions.push_back(sf::Vector2i(map_tiles_position[iterator].x / tile_size, map_tiles_position[iterator].y / tile_size));
            }
        else if (map_data[iterator] == grass) {
            sf::Sprite tile_sprite(tile_texture_2, sf::IntRect({ 0,0 }, { tile_size, tile_size }));
            tile_sprite.setPosition(map_tiles_position[iterator]);
            map_sprites.push_back(tile_sprite);
            }
        else {

        }
    }
}





void clear_map() {
    map_data.clear();
    map_sprites.clear();
    map_tiles_position.clear();
    potions_positions.clear();
    enemy_positions.clear();
    level_transition_positions.clear();
    inaccessible_positions.clear();
}





void reset_enemies(){
    for (int iterator = 0; iterator < enemy_positions.size(); iterator++) {
        enemy_player_nearbys[iterator] = false;
        enemies_direction[iterator] = "left";
        sf::Vector2f enemy_position = enemy_positions[iterator];
        //sf::Vector2i a = sf::Vector2i(enemy_position.x / tile_size, enemy_position.y / tile_size);
        enemies[iterator].setPosition(enemy_position);
        enemies_health[iterator] = 2;
        enemies_swinging[iterator] = false;
        enemies_alive[iterator] = true;
        enemies_character_state[iterator] = Character_state::Idle;
        enemies_idle_left_animation_timer[iterator] = 0;
        enemies_idle_left_current_frame[iterator] = 0;
        enemies_idle_right_animation_timer[iterator] = 0;
        enemies_idle_right_current_frame[iterator] = 0;
        enemies_idle_up_animation_timer[iterator] = 0;
        enemies_idle_up_current_frame[iterator] = 0;
        enemies_idle_down_animation_timer[iterator] = 0;
        enemies_idle_down_current_frame[iterator] = 0;
        enemies_move_down_animation_timer[iterator] = 0;
        enemies_move_down_current_frame[iterator] = 0;
        enemies_move_up_animation_timer[iterator] = 0;
        enemies_move_up_current_frame[iterator] = 0;
        enemies_move_left_animation_timer[iterator] = 0;
        enemies_move_left_current_frame[iterator] = 0;
        enemies_move_right_animation_timer[iterator] = 0;
        enemies_move_right_current_frame[iterator] = 0;
        enemies_attack_down_animation_timer[iterator] = 0;
        enemies_attack_down_current_frame[iterator] = 0;
        enemies_attack_up_animation_timer[iterator] = 0;
        enemies_attack_up_current_frame[iterator] = 0;
        enemies_attack_right_animation_timer[iterator] = 0;
        enemies_attack_right_current_frame[iterator] = 0;
        enemies_attack_left_animation_timer[iterator] = 0;
        enemies_attack_left_current_frame[iterator] = 0;
        enemies_death_animation_timer[iterator] = 0;
        enemies_death_current_frame[iterator] = 0;
        enemies_damage_right_animation_timer[iterator] = 0;
        enemies_damage_right_current_frame[iterator] = 0;
        enemies_damage_left_animation_timer[iterator] = 0;
        enemies_damage_left_current_frame[iterator] = 0;
        enemies_damage_up_animation_timer[iterator] = 0;
        enemies_damage_up_current_frame[iterator] = 0;
        enemies_damage_down_animation_timer[iterator] = 0;
        enemies_damage_down_current_frame[iterator] = 0;
    }
}





void reset_ui() {
    for (int iterator = 0; iterator < health_bar_vector.size(); iterator++) {
        health_bar_vector[iterator].setFillColor(sf::Color::Red);
    }
    for (int iterator = 0; iterator < xp_bar_vector.size(); iterator++) {
        xp_bar_vector[iterator].setFillColor(sf::Color(192, 192, 192));
    }
}





void create_potions_positions(int potions_amount,sf::Texture &tile_texture_4) {
    for (size_t iterator = 0; iterator < potions_amount; iterator++)
    {
        int a = 0;
        potions_availability.push_back(true);
        int random_number;
        while (true) {
            random_number = 0 + rand() % ((map_sprites.size() - 1) - 0 + 1);
            sf::Sprite sprite = map_sprites[random_number];
            sf::Texture texture = sprite.getTexture();
            if (texture.getSize() == sf::Vector2u(16, 16)) {
                break;
            }

        }
        potions_positions.push_back(map_sprites[random_number].getPosition());
    }
}





void reset_potions() {
    for (size_t iterator = 0; iterator < potions_positions.size(); iterator++)
    {
        potion_sprites[iterator].setPosition(potions_positions[iterator]);
    }
}






int main()
{
    srand(time(0));





    std::string tile_texture_path = "assets/plains.png";
    sf::Texture tile_texture;
    tile_texture.loadFromFile(tile_texture_path);
    std::string tile_texture_2_path = "assets/grass.png";
    sf::Texture tile_texture_2;
    tile_texture_2.loadFromFile(tile_texture_2_path);
    std::string tile_texture_3_path = "assets/objects.png";
    sf::Texture tile_texture_3;
    tile_texture_3.loadFromFile(tile_texture_3_path);
    std::string tile_texture_4_path = "assets/tilemap.png";
    sf::Texture tile_texture_4;
    tile_texture_4.loadFromFile(tile_texture_4_path);
    std::string tile_texture_5_path = "assets/fences.png";
    sf::Texture tile_texture_5;
    tile_texture_5.loadFromFile(tile_texture_5_path);
    std::string font_path = "assets/font.ttf";
    sf::Font font;
    font.openFromFile(font_path);
    std::string player_sprite_path = "assets/player.png";
    sf::Texture player_texture;
    player_texture.loadFromFile(player_sprite_path);
    std::string player_flipped_sprite_path = "assets/flipped_player.png";
    sf::Texture player_flipped_texture;
    player_flipped_texture.loadFromFile(player_flipped_sprite_path);
    std::string enemy_sprite_path = "assets/slime.png";
    sf::Texture enemy_texture;
    enemy_texture.loadFromFile(enemy_sprite_path);
    std::string enemy_flipped_sprite_path = "assets/flipped_slime.png";
    sf::Texture enemy_flipped_texture;
    enemy_flipped_texture.loadFromFile(enemy_flipped_sprite_path);
    std::string game_menu_sprite_path = "assets/game_screen.png";
    sf::Texture game_menu_texture;
    game_menu_texture.loadFromFile(game_menu_sprite_path);






    sf::RenderWindow window(sf::VideoMode({ 800+ui_size.x, 600+ui_size.y }), "Mini heroes 2D");
    sf::RenderTexture scene({ 800,600 });
    sf::View main_view(sf::FloatRect(sf::Vector2f(0.f, 0.f),sf::Vector2f( tile_size* tile_width, tile_size* tile_width)));
    //window.setFramerateLimit(60);






    //sf::Sprite game_menu_image(game_menu_texture);
    sf::RectangleShape shape;
    shape.setSize(sf::Vector2f(20*tile_size, 20*tile_size));
    shape.setTexture(&game_menu_texture);






    sf::Text press_enter_to_continue_text(font);
    press_enter_to_continue_text.setString("Press enter to continue");
    press_enter_to_continue_text.setFillColor(sf::Color::White);
    press_enter_to_continue_text.setCharacterSize(20);
    sf::Vector2f press_enter_to_continue_text_position = sf::Vector2f(window_size_x/2-200,window_size_y+20);
    press_enter_to_continue_text.setPosition(press_enter_to_continue_text_position);





    sf::Text press_enter_to_restart_text(font);
    press_enter_to_restart_text.setString("Press enter to restart");
    //press_enter_to_restart_text.setFillColor(sf::Color::Black);
    press_enter_to_restart_text.setCharacterSize(6);
    //press_enter_to_restart_text.setStyle(sf::Text::Bold);
    //sf::Vector2f press_enter_to_restart_text_position = sf::Vector2f(0,-50);
    //press_enter_to_restart_text.setPosition(press_enter_to_restart_text_position);






    sf::Text player_current_level_text(font);
    int player_current_level = 1;
    player_current_level_text.setString("Level:"+std::to_string(player_current_level));
    player_current_level_text.setCharacterSize(10);
    sf::Vector2f player_current_level_text_position = sf::Vector2f(250,window_size_y+10);
    player_current_level_text.setPosition(player_current_level_text_position);
    bool update_level_text = false;





    for (int iterator = 0; iterator < 5; iterator++) {
        sf::RectangleShape xp_bar(sf::Vector2f(10, 20));
        xp_bar.setFillColor(sf::Color(192,192,192));
        xp_bar.setPosition(sf::Vector2f((10 * iterator)+110, window_size_y+50));
        xp_bar_vector.push_back(xp_bar);
    }
    sf::Text xp_bar_text(font);
    xp_bar_text.setString("XP:");
    xp_bar_text.setCharacterSize(10);
    sf::Vector2f xp_bar_text_position = sf::Vector2f(100, window_size_y+10);
    xp_bar_text.setPosition(xp_bar_text_position);





    int health_bar_rectangles = 3;
    for (int iterator = 0; iterator < health_bar_rectangles; iterator++) {
        sf::RectangleShape health_bar(sf::Vector2f(10, 20));
        health_bar.setFillColor(sf::Color::Red);
        health_bar.setPosition(sf::Vector2f(10*iterator, window_size_y+50));
        health_bar_vector.push_back(health_bar);
    }
    sf::Text health_bar_text(font);
    health_bar_text.setString("Health:");
    health_bar_text.setCharacterSize(10);
    sf::Vector2f health_bar_text_position = sf::Vector2f(0, window_size_y + 10);
    health_bar_text.setPosition(health_bar_text_position);
    /*health_bar_text.setPosition(health_bar_text_position);
    health_bar_background.setFillColor(sf::Color(54,46,46));
    health_bar_foreground.setFillColor(sf::Color::Red);
    health_bar_background.setPosition(sf::Vector2f(0, 20.f));
    health_bar_foreground.setPosition(sf::Vector2f(0,20.f));
    */






    /*std::vector<sf::RectangleShape>map;
    int count = 0;
    for (int iterator = 0; iterator < window_size_x/tile_size; iterator++) {
        for (int iterator_2 = 0; iterator_2 < window_size_y/tile_size; iterator_2++) {
            sf::RectangleShape tile;
            tile.setSize(sf::Vector2f(tile_size,tile_size));
            tile.setFillColor(sf::Color::Yellow);
            tile.setPosition(sf::Vector2f(iterator * tile_size, iterator_2 * tile_size));
            tile.setOutlineColor(sf::Color::Black);
            tile.setOutlineThickness(1.f);
            map.push_back(tile);
        }
    }*/
    for (int iterator = 0; iterator < tile_width; iterator++)
    {
        inaccessible_positions.push_back(sf::Vector2i(-1, iterator));
    }
    for (int iterator = 0; iterator < tile_width; iterator++)
    {
        inaccessible_positions.push_back(sf::Vector2i(iterator, -1));
    }
    for (int iterator = 0; iterator < tile_width; iterator++)
    {
        inaccessible_positions.push_back(sf::Vector2i(iterator, 20));
    }
    for (int iterator = 0; iterator < tile_width; iterator++)
    {
        inaccessible_positions.push_back(sf::Vector2i(20,iterator));
    }






    map_tiles.push_back(sf::IntRect(sf::Vector2i(48,0),sf::Vector2i(tile_size,tile_size)));
    map_tiles.push_back(sf::IntRect(sf::Vector2i(64, 16), sf::Vector2i(tile_size, tile_size)));
    map_tiles.push_back(sf::IntRect(sf::Vector2i(48, 16), sf::Vector2i(tile_size, tile_size)));
    map_tiles.push_back(sf::IntRect(sf::Vector2i(32, 0), sf::Vector2i(tile_size, tile_size)));
    map_tiles.push_back(sf::IntRect(sf::Vector2i(80, 16), sf::Vector2i(tile_size, tile_size)));
    map_tiles.push_back(sf::IntRect(sf::Vector2i(16, 0), sf::Vector2i(tile_size, tile_size)));
    map_tiles.push_back(sf::IntRect(sf::Vector2i(32, 16), sf::Vector2i(tile_size, tile_size)));
    map_tiles.push_back(sf::IntRect(sf::Vector2i(16, 32), sf::Vector2i(tile_size, tile_size)));
    map_tiles.push_back(sf::IntRect(sf::Vector2i(32, 32), sf::Vector2i(tile_size, tile_size)));
    map_tiles.push_back(sf::IntRect(sf::Vector2i(48, 32), sf::Vector2i(tile_size, tile_size)));
    map_tiles.push_back(sf::IntRect(sf::Vector2i(48, 32), sf::Vector2i(tile_size, tile_size)));
    map_tiles.push_back(sf::IntRect(sf::Vector2i(64, 0), sf::Vector2i(tile_size, tile_size)));
    map_tiles.push_back(sf::IntRect(sf::Vector2i(80, 0), sf::Vector2i(tile_size, tile_size)));
    




    map_tiles.push_back(sf::IntRect(sf::Vector2i(0, 80), sf::Vector2i(tile_size, tile_size)));
    map_tiles.push_back(sf::IntRect(sf::Vector2i(16, 80), sf::Vector2i(tile_size, tile_size)));
    map_tiles.push_back(sf::IntRect(sf::Vector2i(32, 80), sf::Vector2i(tile_size, tile_size)));
    map_tiles.push_back(sf::IntRect(sf::Vector2i(0, 96), sf::Vector2i(tile_size, tile_size)));
    map_tiles.push_back(sf::IntRect(sf::Vector2i(16, 96), sf::Vector2i(tile_size, tile_size)));
    map_tiles.push_back(sf::IntRect(sf::Vector2i(32, 96), sf::Vector2i(tile_size, tile_size)));
    map_tiles.push_back(sf::IntRect(sf::Vector2i(0, 112), sf::Vector2i(tile_size, tile_size)));
    map_tiles.push_back(sf::IntRect(sf::Vector2i(16, 112), sf::Vector2i(tile_size, tile_size)));
    map_tiles.push_back(sf::IntRect(sf::Vector2i(32, 112), sf::Vector2i(tile_size, tile_size)));
    map_tiles.push_back(sf::IntRect(sf::Vector2i(0, 128), sf::Vector2i(tile_size, tile_size)));
    map_tiles.push_back(sf::IntRect(sf::Vector2i(16, 128), sf::Vector2i(tile_size, tile_size)));
    map_tiles.push_back(sf::IntRect(sf::Vector2i(32, 128), sf::Vector2i(tile_size, tile_size)));






    map_tiles.push_back(sf::IntRect(sf::Vector2i(16, 16), sf::Vector2i(tile_size, tile_size)));
    map_tiles.push_back(sf::IntRect(sf::Vector2i(48, 32), sf::Vector2i(tile_size, tile_size)));





    map_tiles.push_back(sf::IntRect(sf::Vector2i(96, 112), sf::Vector2i(tile_size, tile_size)));
    map_tiles.push_back(sf::IntRect(sf::Vector2i(112, 112), sf::Vector2i(tile_size, tile_size)));
    map_tiles.push_back(sf::IntRect(sf::Vector2i(96, 128), sf::Vector2i(tile_size, tile_size)));
    map_tiles.push_back(sf::IntRect(sf::Vector2i(112, 128), sf::Vector2i(tile_size, tile_size)));





    map_tiles.push_back(sf::IntRect(sf::Vector2i(48, 48), sf::Vector2i(tile_size, tile_size)));
    map_tiles.push_back(sf::IntRect(sf::Vector2i(32, 48), sf::Vector2i(tile_size, tile_size)));
    map_tiles.push_back(sf::IntRect(sf::Vector2i(16, 32), sf::Vector2i(tile_size, tile_size)));
    map_tiles.push_back(sf::IntRect(sf::Vector2i(0, 16), sf::Vector2i(tile_size, tile_size)));
    map_tiles.push_back(sf::IntRect(sf::Vector2i(48, 0), sf::Vector2i(tile_size, tile_size)));
    map_tiles.push_back(sf::IntRect(sf::Vector2i(16, 48), sf::Vector2i(tile_size, tile_size)));





    map_tiles.push_back(sf::IntRect(sf::Vector2i(160, 112), sf::Vector2i(tile_size, tile_size)));
    map_tiles.push_back(sf::IntRect(sf::Vector2i(176, 112), sf::Vector2i(tile_size, tile_size)));
    map_tiles.push_back(sf::IntRect(sf::Vector2i(160, 128), sf::Vector2i(tile_size, tile_size)));
    map_tiles.push_back(sf::IntRect(sf::Vector2i(176, 128), sf::Vector2i(tile_size, tile_size)));





    map_tiles.push_back(sf::IntRect(sf::Vector2i(0, 0), sf::Vector2i(tile_size, tile_size)));





    level_transition_positions.push_back(sf::Vector2i(19,6));
    level_transition_positions.push_back(sf::Vector2i(19 , 7 ));
    level_transition_positions.push_back(sf::Vector2i(19 , 8 ));
    int current_map = 0;
    load_map("assets/levels/level_0.png", tile_texture, tile_texture_2, tile_texture_3, tile_texture_4, tile_texture_5);




    
    int a = 0;
    int potions_amount = 2;
    create_potions_positions(potions_amount,tile_texture_4);
    for (size_t iterator = 0; iterator < potions_positions.size(); iterator++)
    {
        sf::IntRect texture_rectangle(sf::Vector2i(119, 151), sf::Vector2i(tile_size, tile_size));
        sf::Sprite potion_sprite(tile_texture_4, texture_rectangle);
        potion_sprite.setScale(sf::Vector2f(0.8f, 0.8f));
        potion_sprite.setPosition(potions_positions[iterator]);
        potion_sprites.push_back(potion_sprite);
    }




    
    
    sf::Time player_cooldown_between_moves = sf::seconds(0.4f);
    sf::Vector2f player_level_0_default_position = sf::Vector2f(0,5*tile_size);
    sf::Vector2f player_level_1_default_position = sf::Vector2f(0, 9 * tile_size);
    sf::Vector2f player_level_2_default_position = sf::Vector2f(0, 17 * tile_size);
    sf::Vector2f player_level_game_over_default_position = sf::Vector2f(0, 10 * tile_size);
    sf::Time last_player_input = sf::Time::Zero;
    Character_state player_state = Character_state::Idle;
    bool player_alive = true;
    std::vector<sf::IntRect>idle_right_frames_vector;
    idle_right_frames_vector.push_back(sf::IntRect(sf::Vector2i(0, 48), sf::Vector2i(48, 48)));
    idle_right_frames_vector.push_back(sf::IntRect(sf::Vector2i(48, 48), sf::Vector2i(48, 48)));
    idle_right_frames_vector.push_back(sf::IntRect(sf::Vector2i(96, 48), sf::Vector2i(48, 48)));
    idle_right_frames_vector.push_back(sf::IntRect(sf::Vector2i(144, 48), sf::Vector2i(48, 48)));
    idle_right_frames_vector.push_back(sf::IntRect(sf::Vector2i(192, 48), sf::Vector2i(48, 48)));
    idle_right_frames_vector.push_back(sf::IntRect(sf::Vector2i(240, 48), sf::Vector2i(48, 48)));
    std::vector<sf::IntRect>idle_left_frames_vector;
    idle_left_frames_vector.push_back(sf::IntRect(sf::Vector2i(0, 48), sf::Vector2i(48, 48)));
    idle_left_frames_vector.push_back(sf::IntRect(sf::Vector2i(48, 48), sf::Vector2i(48, 48)));
    idle_left_frames_vector.push_back(sf::IntRect(sf::Vector2i(96, 48), sf::Vector2i(48, 48)));
    idle_left_frames_vector.push_back(sf::IntRect(sf::Vector2i(144, 48), sf::Vector2i(48, 48)));
    idle_left_frames_vector.push_back(sf::IntRect(sf::Vector2i(192, 48), sf::Vector2i(48, 48)));
    idle_left_frames_vector.push_back(sf::IntRect(sf::Vector2i(240, 48), sf::Vector2i(48, 48)));
    std::vector<sf::IntRect>idle_down_frames_vector;
    idle_down_frames_vector.push_back(sf::IntRect(sf::Vector2i(0, 0), sf::Vector2i(48, 48)));
    idle_down_frames_vector.push_back(sf::IntRect(sf::Vector2i(48, 0), sf::Vector2i(48, 48)));
    idle_down_frames_vector.push_back(sf::IntRect(sf::Vector2i(96, 0), sf::Vector2i(48, 48)));
    idle_down_frames_vector.push_back(sf::IntRect(sf::Vector2i(144, 0), sf::Vector2i(48, 48)));
    idle_down_frames_vector.push_back(sf::IntRect(sf::Vector2i(192, 0), sf::Vector2i(48, 48)));
    idle_down_frames_vector.push_back(sf::IntRect(sf::Vector2i(240, 0), sf::Vector2i(48, 48)));
    std::vector<sf::IntRect>idle_up_frames_vector;
    idle_up_frames_vector.push_back(sf::IntRect(sf::Vector2i(0, 96), sf::Vector2i(48, 48)));
    idle_up_frames_vector.push_back(sf::IntRect(sf::Vector2i(48, 96), sf::Vector2i(48, 48)));
    idle_up_frames_vector.push_back(sf::IntRect(sf::Vector2i(96, 96), sf::Vector2i(48, 48)));
    idle_up_frames_vector.push_back(sf::IntRect(sf::Vector2i(144, 96), sf::Vector2i(48, 48)));
    idle_up_frames_vector.push_back(sf::IntRect(sf::Vector2i(192, 96), sf::Vector2i(48, 48)));
    idle_up_frames_vector.push_back(sf::IntRect(sf::Vector2i(240, 96), sf::Vector2i(48, 48)));
    std::vector<sf::IntRect>move_down_frames_vector;
    move_down_frames_vector.push_back(sf::IntRect(sf::Vector2i(0, 144), sf::Vector2i(48, 48)));
    move_down_frames_vector.push_back(sf::IntRect(sf::Vector2i(48, 144), sf::Vector2i(48, 48)));
    move_down_frames_vector.push_back(sf::IntRect(sf::Vector2i(96, 144), sf::Vector2i(48, 48)));
    move_down_frames_vector.push_back(sf::IntRect(sf::Vector2i(144, 144), sf::Vector2i(48, 48)));
    move_down_frames_vector.push_back(sf::IntRect(sf::Vector2i(192, 144), sf::Vector2i(48, 48)));
    move_down_frames_vector.push_back(sf::IntRect(sf::Vector2i(240, 144), sf::Vector2i(48, 48)));
    std::vector<sf::IntRect>move_right_frames_vector;
    move_right_frames_vector.push_back(sf::IntRect(sf::Vector2i(48, 192), sf::Vector2i(48, 48)));
    move_right_frames_vector.push_back(sf::IntRect(sf::Vector2i(96, 192), sf::Vector2i(48, 48)));
    move_right_frames_vector.push_back(sf::IntRect(sf::Vector2i(144, 192), sf::Vector2i(48, 48)));
    move_right_frames_vector.push_back(sf::IntRect(sf::Vector2i(192, 192), sf::Vector2i(48, 48)));
    move_right_frames_vector.push_back(sf::IntRect(sf::Vector2i(240, 192), sf::Vector2i(48, 48)));
    std::vector<sf::IntRect>move_left_frames_vector;
    move_left_frames_vector.push_back(sf::IntRect(sf::Vector2i(48, 192), sf::Vector2i(48, 48)));
    move_left_frames_vector.push_back(sf::IntRect(sf::Vector2i(96, 192), sf::Vector2i(48, 48)));
    move_left_frames_vector.push_back(sf::IntRect(sf::Vector2i(144, 192), sf::Vector2i(48, 48)));
    move_left_frames_vector.push_back(sf::IntRect(sf::Vector2i(192, 192), sf::Vector2i(48, 48)));
    move_left_frames_vector.push_back(sf::IntRect(sf::Vector2i(240, 192), sf::Vector2i(48, 48)));
    std::vector<sf::IntRect>move_up_frames_vector;
    move_up_frames_vector.push_back(sf::IntRect(sf::Vector2i(0, 240), sf::Vector2i(48, 48)));
    move_up_frames_vector.push_back(sf::IntRect(sf::Vector2i(48, 240), sf::Vector2i(48, 48)));
    move_up_frames_vector.push_back(sf::IntRect(sf::Vector2i(96, 240), sf::Vector2i(48, 48)));
    move_up_frames_vector.push_back(sf::IntRect(sf::Vector2i(144, 240), sf::Vector2i(48, 48)));
    move_up_frames_vector.push_back(sf::IntRect(sf::Vector2i(192, 240), sf::Vector2i(48, 48)));
    move_up_frames_vector.push_back(sf::IntRect(sf::Vector2i(240, 240), sf::Vector2i(48, 48)));
    std::vector<sf::IntRect>attack_down_frames_vector;
    attack_down_frames_vector.push_back(sf::IntRect(sf::Vector2i(0, 288), sf::Vector2i(48, 48)));
    attack_down_frames_vector.push_back(sf::IntRect(sf::Vector2i(48, 288), sf::Vector2i(48, 48)));
    attack_down_frames_vector.push_back(sf::IntRect(sf::Vector2i(96, 288), sf::Vector2i(48, 48)));
    attack_down_frames_vector.push_back(sf::IntRect(sf::Vector2i(144, 288), sf::Vector2i(48, 48)));
    std::vector<sf::IntRect>attack_right_frames_vector;
    attack_right_frames_vector.push_back(sf::IntRect(sf::Vector2i(0, 336), sf::Vector2i(48, 48)));
    attack_right_frames_vector.push_back(sf::IntRect(sf::Vector2i(48, 336), sf::Vector2i(48, 48)));
    attack_right_frames_vector.push_back(sf::IntRect(sf::Vector2i(96, 336), sf::Vector2i(48, 48)));
    attack_right_frames_vector.push_back(sf::IntRect(sf::Vector2i(144, 336), sf::Vector2i(48, 48)));
    std::vector<sf::IntRect>attack_left_frames_vector;
    attack_left_frames_vector.push_back(sf::IntRect(sf::Vector2i(96, 336), sf::Vector2i(48, 48)));
    attack_left_frames_vector.push_back(sf::IntRect(sf::Vector2i(144, 336), sf::Vector2i(48, 48)));
    attack_left_frames_vector.push_back(sf::IntRect(sf::Vector2i(192, 336), sf::Vector2i(48, 48)));
    attack_left_frames_vector.push_back(sf::IntRect(sf::Vector2i(240, 336), sf::Vector2i(48, 48)));
    std::vector<sf::IntRect>attack_up_frames_vector;
    attack_up_frames_vector.push_back(sf::IntRect(sf::Vector2i(0, 384), sf::Vector2i(48, 48)));
    attack_up_frames_vector.push_back(sf::IntRect(sf::Vector2i(48, 384), sf::Vector2i(48, 48)));
    attack_up_frames_vector.push_back(sf::IntRect(sf::Vector2i(96, 384), sf::Vector2i(48, 48)));
    attack_up_frames_vector.push_back(sf::IntRect(sf::Vector2i(144, 384), sf::Vector2i(48, 48)));
    std::vector<sf::IntRect>death_right_frames_vector;
    death_right_frames_vector.push_back(sf::IntRect(sf::Vector2i(0, 432), sf::Vector2i(48, 48)));
    death_right_frames_vector.push_back(sf::IntRect(sf::Vector2i(48, 432), sf::Vector2i(48, 48)));
    death_right_frames_vector.push_back(sf::IntRect(sf::Vector2i(96, 432), sf::Vector2i(48, 48)));
    std::vector<sf::IntRect>death_left_frames_vector;
    death_left_frames_vector.push_back(sf::IntRect(sf::Vector2i(240, 432), sf::Vector2i(48, 48)));
    death_left_frames_vector.push_back(sf::IntRect(sf::Vector2i(192, 432), sf::Vector2i(48, 48)));
    death_left_frames_vector.push_back(sf::IntRect(sf::Vector2i(144, 432), sf::Vector2i(48, 48)));
    float idle_right_animation_timer = 0;
    int idle_right_current_frame = 0;
    float idle_up_animation_timer = 0;
    int idle_up_current_frame = 0;
    float idle_down_animation_timer = 0;
    int idle_down_current_frame = 0;
    float idle_left_animation_timer = 0;
    int idle_left_current_frame = 0;
    float move_down_animation_timer = 0;
    int move_down_current_frame = 0;
    float move_right_animation_timer = 0;
    int move_right_current_frame = 0;
    float move_left_animation_timer = 0;
    int move_left_current_frame = 0;
    float move_up_animation_timer = 0;
    int move_up_current_frame = 0;
    float attack_up_animation_timer = 0;
    int attack_up_current_frame = 0;
    float attack_down_animation_timer = 0;
    int attack_down_current_frame = 0;
    float attack_right_animation_timer = 0;
    int attack_right_current_frame = 0;
    float attack_left_animation_timer = 0;
    int attack_left_current_frame = 0;
    float death_right_animation_timer = 0;
    int death_right_current_frame = 0;
    float death_left_animation_timer = 0;
    int death_left_current_frame = 0;
    //player_texture.loadFromFile(player_texture_path,false, sf::IntRect({ 16,136, }, {tile_size,tile_size }));
    //sf::Sprite player_sprite(player_texture);
    //sf::RectangleShape player_sprite(sf::Vector2f(tile_size, tile_size));
    sf::Sprite player_sprite(player_texture);
    player_sprite.setScale(sf::Vector2f(16.f / 48.f, 16.f / 48.f));
    //player_sprite.setPosition(sf::Vector2f(25 * tile_size, 24 * tile_size));
    player_sprite.setPosition(sf::Vector2f(0 * tile_size, 4 * tile_size));
    //player_sprite.setFillColor(sf::Color::Blue);
    //float player_sprite_radius = std::sqrt((player_sprite.getGlobalBounds().size.x * player_sprite.getGlobalBounds().size.x + player_sprite.getGlobalBounds().size.y * player_sprite.getGlobalBounds().size.y)) / 2.f;
    //sf::Vector2f player_velocity = sf::Vector2f(0,0);
    //float player_speed = 1.f;
    //player_sprite.setScale(sf::Vector2f(general_scale, general_scale));
    //sf::Vector2f player_current_position;
    std::string player_direction = "right";
    sf::RectangleShape player_swing_hitbox(sf::Vector2f(tile_size, tile_size));
    player_swing_hitbox.setPosition(sf::Vector2f(-1000, -1000));
    player_swing_hitbox.setFillColor(sf::Color::Red);
    bool player_swinging = false;
    sf::Time player_swing_duration = sf::seconds(2.15f);
    //sf::Time player_swing_timer = sf::Time::Zero;
    //int player_health = 20;
    int player_current_health = health_bar_rectangles;
    sf::Clock player_swing_duration_clock;
    sf::Clock player_input_cooldown_clock;





    sf::View camera_view;
    camera_view.setSize({ main_view.getSize().x , main_view.getSize().y });
    camera_view.setCenter(player_sprite.getPosition());
    camera_view.zoom(0.4f);





    sf::Clock enemy_movement_cooldown_clock;
    sf::Clock enemy_swing_duration_clock;
    /*int player_current_level = 1;
    sf::Time time_for_simulation = sf::seconds(1);
    sf::View view;
    view.setSize(sf::Vector2f(window_size_x, window_size_y));
    view.setCenter(player_sprite.getPosition());
    view.zoom(0.3f);*/
    sf::Time enemy_cooldown_between_moves_initial_value = sf::seconds(2.f);
    //bool enemy_just_died = false;
    int enemy_amount = 7;
    create_enemies_positions(enemy_amount);
    for (int iterator = 0; iterator < enemy_positions.size(); iterator++) {
        sf::Sprite enemy(enemy_texture);
        enemy.setScale(sf::Vector2f(16.f / 32.f, 16.f / 32.f));
        bool enemy_player_nearby = false;
        std::string enemy_direction = "left";
        sf::RectangleShape enemy_swing_hitbox(sf::Vector2f(tile_size, tile_size));
        enemy_swing_hitbox.setPosition(sf::Vector2f(-1000, -1000));//possible error
        enemy_swing_hitbox.setFillColor(sf::Color::Red);
        enemy.setPosition(enemy_positions[iterator]);
        int enemy_health = 2;
        bool enemy_swinging = false;
        bool enemy_state = true;
        float enemy_idle_left_animation_timer = 0;
        int enemy_idle_left_current_frame = 0;
        float enemy_idle_right_animation_timer = 0;
        int enemy_idle_right_current_frame = 0;
        float enemy_idle_up_animation_timer = 0;
        int enemy_idle_up_current_frame = 0;
        float enemy_idle_down_animation_timer = 0;
        int enemy_idle_down_current_frame = 0;
        float enemy_move_down_animation_timer = 0;
        int enemy_move_down_current_frame = 0;
        float enemy_move_up_animation_timer = 0;
        int enemy_move_up_current_frame = 0;
        float enemy_move_left_animation_timer = 0;
        int enemy_move_left_current_frame = 0;
        float enemy_move_right_animation_timer = 0;
        int enemy_move_right_current_frame = 0;
        float enemy_attacking_down_animation_timer = 0;
        int enemy_attacking_down_current_frame = 0;
        float enemy_attacking_up_animation_timer = 0;
        int enemy_attacking_up_current_frame = 0;
        float enemy_attacking_right_animation_timer = 0;
        int enemy_attacking_right_current_frame = 0;
        float enemy_attacking_left_animation_timer = 0;
        int enemy_attacking_left_current_frame = 0;
        float enemy_death_animation_timer = 0;
        int enemy_death_current_frame = 0;
        float enemy_damage_right_animation_timer = 0;
        int enemy_damage_right_current_frame = 0;
        float enemy_damage_left_animation_timer = 0;
        int enemy_damage_left_current_frame = 0;
        float enemy_damage_up_animation_timer = 0;
        int enemy_damage_up_current_frame = 0;
        float enemy_damage_down_animation_timer = 0;
        int enemy_damage_down_current_frame = 0;





        enemy_player_nearbys.push_back(enemy_player_nearby);
        enemies_hitbox.push_back(enemy_swing_hitbox);
        enemies.push_back(enemy);
        enemies_direction.push_back(enemy_direction);
        enemies_character_state.push_back(Character_state::Idle);
        enemies_health.push_back(enemy_health);
        enemies_swinging.push_back(enemy_swinging);
        enemies_alive.push_back(enemy_state);
        enemies_cooldown_between_moves_timer.push_back(0.0f);
        enemies_swing_duration_clock.push_back(enemy_swing_duration_clock);
        enemies_movement_cooldown_clock.push_back(enemy_movement_cooldown_clock);





        enemies_idle_left_animation_timer.push_back(0);
        enemies_idle_right_animation_timer.push_back(0);
        enemies_idle_down_animation_timer.push_back(0);
        enemies_idle_up_animation_timer.push_back(0);
        enemies_idle_left_current_frame.push_back(0);
        enemies_idle_right_current_frame.push_back(0);
        enemies_idle_up_current_frame.push_back(0);
        enemies_idle_down_current_frame.push_back(0);





        enemies_move_right_animation_timer.push_back(0);
        enemies_move_left_animation_timer.push_back(0);
        enemies_move_down_animation_timer.push_back(0);
        enemies_move_up_animation_timer.push_back(0);
        enemies_move_left_current_frame.push_back(0);
        enemies_move_right_current_frame.push_back(0);
        enemies_move_up_current_frame.push_back(0);
        enemies_move_down_current_frame.push_back(0);
        
        
        

        
        enemies_attack_right_animation_timer.push_back(0);
        enemies_attack_left_animation_timer.push_back(0);
        enemies_attack_down_animation_timer.push_back(0);
        enemies_attack_up_animation_timer.push_back(0);
        enemies_attack_left_current_frame.push_back(0);
        enemies_attack_right_current_frame.push_back(0);
        enemies_attack_up_current_frame.push_back(0);
        enemies_attack_down_current_frame.push_back(0);





        enemies_damage_right_animation_timer.push_back(0);
        enemies_damage_left_animation_timer.push_back(0);
        enemies_damage_down_animation_timer.push_back(0);
        enemies_damage_up_animation_timer.push_back(0);
        enemies_damage_left_current_frame.push_back(0);
        enemies_damage_right_current_frame.push_back(0);
        enemies_damage_up_current_frame.push_back(0);
        enemies_damage_down_current_frame.push_back(0);





        enemies_death_animation_timer.push_back(0);
        enemies_death_current_frame.push_back(0);
    }
    /*//enemy.setFillColor(sf::Color::Green);
    //enemy.setPosition(sf::Vector2f(25 * tile_size, 26 * tile_size));
    //float player_sprite_radius = std::sqrt((player_sprite.getGlobalBounds().size.x * player_sprite.getGlobalBounds().size.x + player_sprite.getGlobalBounds().size.y * player_sprite.getGlobalBounds().size.y)) / 2.f;
    //sf::Vector2f player_velocity = sf::Vector2f(0,0);
    //float player_speed = 1.f;
    //player_sprite.setScale(sf::Vector2f(general_scale, general_scale));
    //sf::Vector2f player_current_position;
    //bool player_swinging = false;*/
    sf::Time enemy_swing_duration = sf::seconds(0.15f);
    sf::Time enemy_swing_duration_initial_value = sf::seconds(0.15f);
    std::vector<sf::IntRect>enemy_idle_down_frames_vector;
    enemy_idle_down_frames_vector.push_back(sf::IntRect(sf::Vector2i(0, 0), sf::Vector2i(32, 32)));
    enemy_idle_down_frames_vector.push_back(sf::IntRect(sf::Vector2i(32, 0), sf::Vector2i(32, 32)));
    enemy_idle_down_frames_vector.push_back(sf::IntRect(sf::Vector2i(64, 0), sf::Vector2i(32, 32)));
    enemy_idle_down_frames_vector.push_back(sf::IntRect(sf::Vector2i(96, 0), sf::Vector2i(32, 32)));
    std::vector<sf::IntRect>enemy_idle_right_frames_vector;
    enemy_idle_right_frames_vector.push_back(sf::IntRect(sf::Vector2i(0, 32), sf::Vector2i(32, 32)));
    enemy_idle_right_frames_vector.push_back(sf::IntRect(sf::Vector2i(32, 32), sf::Vector2i(32, 32)));
    enemy_idle_right_frames_vector.push_back(sf::IntRect(sf::Vector2i(64, 32), sf::Vector2i(32, 32)));
    enemy_idle_right_frames_vector.push_back(sf::IntRect(sf::Vector2i(96, 32), sf::Vector2i(32, 32)));
    std::vector<sf::IntRect>enemy_idle_left_frames_vector;
    enemy_idle_left_frames_vector.push_back(sf::IntRect(sf::Vector2i(192, 32), sf::Vector2i(32, 32)));
    enemy_idle_left_frames_vector.push_back(sf::IntRect(sf::Vector2i(160, 32), sf::Vector2i(32, 32)));
    enemy_idle_left_frames_vector.push_back(sf::IntRect(sf::Vector2i(128, 32), sf::Vector2i(32, 32)));
    enemy_idle_left_frames_vector.push_back(sf::IntRect(sf::Vector2i(96, 32), sf::Vector2i(32, 32)));
    std::vector<sf::IntRect>enemy_idle_up_frames_vector;
    enemy_idle_up_frames_vector.push_back(sf::IntRect(sf::Vector2i(0, 64), sf::Vector2i(32, 32)));
    enemy_idle_up_frames_vector.push_back(sf::IntRect(sf::Vector2i(32, 64), sf::Vector2i(32, 32)));
    enemy_idle_up_frames_vector.push_back(sf::IntRect(sf::Vector2i(64, 64), sf::Vector2i(32, 32)));
    enemy_idle_up_frames_vector.push_back(sf::IntRect(sf::Vector2i(96, 64), sf::Vector2i(32, 32)));
    std::vector<sf::IntRect>enemy_moving_down_frames_vector;
    enemy_moving_down_frames_vector.push_back(sf::IntRect(sf::Vector2i(0, 96), sf::Vector2i(32, 32)));
    enemy_moving_down_frames_vector.push_back(sf::IntRect(sf::Vector2i(32, 96), sf::Vector2i(32, 32)));
    enemy_moving_down_frames_vector.push_back(sf::IntRect(sf::Vector2i(64, 96), sf::Vector2i(32, 32)));
    enemy_moving_down_frames_vector.push_back(sf::IntRect(sf::Vector2i(96, 96), sf::Vector2i(32, 32)));
    enemy_moving_down_frames_vector.push_back(sf::IntRect(sf::Vector2i(128, 96), sf::Vector2i(32, 32)));
    enemy_moving_down_frames_vector.push_back(sf::IntRect(sf::Vector2i(160, 96), sf::Vector2i(32, 32)));
    std::vector<sf::IntRect>enemy_moving_right_frames_vector;
    enemy_moving_right_frames_vector.push_back(sf::IntRect(sf::Vector2i(0, 128), sf::Vector2i(32, 32)));
    enemy_moving_right_frames_vector.push_back(sf::IntRect(sf::Vector2i(32, 128), sf::Vector2i(32, 32)));
    enemy_moving_right_frames_vector.push_back(sf::IntRect(sf::Vector2i(64, 128), sf::Vector2i(32, 32)));
    enemy_moving_right_frames_vector.push_back(sf::IntRect(sf::Vector2i(96, 128), sf::Vector2i(32, 32)));
    enemy_moving_right_frames_vector.push_back(sf::IntRect(sf::Vector2i(128, 128), sf::Vector2i(32, 32)));
    enemy_moving_right_frames_vector.push_back(sf::IntRect(sf::Vector2i(160, 128), sf::Vector2i(32, 32)));
    std::vector<sf::IntRect>enemy_moving_left_frames_vector;
    enemy_moving_left_frames_vector.push_back(sf::IntRect(sf::Vector2i(192, 128), sf::Vector2i(32, 32)));
    enemy_moving_left_frames_vector.push_back(sf::IntRect(sf::Vector2i(160, 128), sf::Vector2i(32, 32)));
    enemy_moving_left_frames_vector.push_back(sf::IntRect(sf::Vector2i(128, 128), sf::Vector2i(32, 32)));
    enemy_moving_left_frames_vector.push_back(sf::IntRect(sf::Vector2i(96, 128), sf::Vector2i(32, 32)));
    enemy_moving_left_frames_vector.push_back(sf::IntRect(sf::Vector2i(64, 128), sf::Vector2i(32, 32)));
    enemy_moving_left_frames_vector.push_back(sf::IntRect(sf::Vector2i(32, 128), sf::Vector2i(32, 32)));
    std::vector<sf::IntRect>enemy_moving_up_frames_vector;
    enemy_moving_up_frames_vector.push_back(sf::IntRect(sf::Vector2i(0, 160), sf::Vector2i(32, 32)));
    enemy_moving_up_frames_vector.push_back(sf::IntRect(sf::Vector2i(32, 160), sf::Vector2i(32, 32)));
    enemy_moving_up_frames_vector.push_back(sf::IntRect(sf::Vector2i(64, 160), sf::Vector2i(32, 32)));
    enemy_moving_up_frames_vector.push_back(sf::IntRect(sf::Vector2i(96, 160), sf::Vector2i(32, 32)));
    enemy_moving_up_frames_vector.push_back(sf::IntRect(sf::Vector2i(128, 160), sf::Vector2i(32, 32)));
    enemy_moving_up_frames_vector.push_back(sf::IntRect(sf::Vector2i(160, 160), sf::Vector2i(32, 32)));
    std::vector<sf::IntRect>enemy_attacking_down_frames_vector;
    enemy_attacking_down_frames_vector.push_back(sf::IntRect(sf::Vector2i(0, 192), sf::Vector2i(32, 32)));
    enemy_attacking_down_frames_vector.push_back(sf::IntRect(sf::Vector2i(32, 192), sf::Vector2i(32, 32)));
    enemy_attacking_down_frames_vector.push_back(sf::IntRect(sf::Vector2i(64, 192), sf::Vector2i(32, 32)));
    enemy_attacking_down_frames_vector.push_back(sf::IntRect(sf::Vector2i(96, 192), sf::Vector2i(32, 32)));
    enemy_attacking_down_frames_vector.push_back(sf::IntRect(sf::Vector2i(128, 192), sf::Vector2i(32, 32)));
    enemy_attacking_down_frames_vector.push_back(sf::IntRect(sf::Vector2i(160, 192), sf::Vector2i(32, 32)));
    enemy_attacking_down_frames_vector.push_back(sf::IntRect(sf::Vector2i(192, 192), sf::Vector2i(32, 32)));
    std::vector<sf::IntRect>enemy_attacking_right_frames_vector;
    enemy_attacking_right_frames_vector.push_back(sf::IntRect(sf::Vector2i(0, 224), sf::Vector2i(32, 32)));
    enemy_attacking_right_frames_vector.push_back(sf::IntRect(sf::Vector2i(32, 224), sf::Vector2i(32, 32)));
    enemy_attacking_right_frames_vector.push_back(sf::IntRect(sf::Vector2i(64, 224), sf::Vector2i(32, 32)));
    enemy_attacking_right_frames_vector.push_back(sf::IntRect(sf::Vector2i(96, 224), sf::Vector2i(32, 32)));
    enemy_attacking_right_frames_vector.push_back(sf::IntRect(sf::Vector2i(128, 224), sf::Vector2i(32, 32)));
    enemy_attacking_right_frames_vector.push_back(sf::IntRect(sf::Vector2i(160, 224), sf::Vector2i(32, 32)));
    enemy_attacking_right_frames_vector.push_back(sf::IntRect(sf::Vector2i(192, 224), sf::Vector2i(32, 32)));
    std::vector<sf::IntRect>enemy_attacking_left_frames_vector;
    enemy_attacking_left_frames_vector.push_back(sf::IntRect(sf::Vector2i(192, 224), sf::Vector2i(32, 32)));
    enemy_attacking_left_frames_vector.push_back(sf::IntRect(sf::Vector2i(160, 224), sf::Vector2i(32, 32)));
    enemy_attacking_left_frames_vector.push_back(sf::IntRect(sf::Vector2i(128, 224), sf::Vector2i(32, 32)));
    enemy_attacking_left_frames_vector.push_back(sf::IntRect(sf::Vector2i(96, 224), sf::Vector2i(32, 32)));
    enemy_attacking_left_frames_vector.push_back(sf::IntRect(sf::Vector2i(64, 224), sf::Vector2i(32, 32)));
    enemy_attacking_left_frames_vector.push_back(sf::IntRect(sf::Vector2i(32, 224), sf::Vector2i(32, 32)));
    enemy_attacking_left_frames_vector.push_back(sf::IntRect(sf::Vector2i(0, 224), sf::Vector2i(32, 32)));
    std::vector<sf::IntRect>enemy_attacking_up_frames_vector;
    enemy_attacking_up_frames_vector.push_back(sf::IntRect(sf::Vector2i(0, 256), sf::Vector2i(32, 32)));
    enemy_attacking_up_frames_vector.push_back(sf::IntRect(sf::Vector2i(32, 256), sf::Vector2i(32, 32)));
    enemy_attacking_up_frames_vector.push_back(sf::IntRect(sf::Vector2i(64, 256), sf::Vector2i(32, 32)));
    enemy_attacking_up_frames_vector.push_back(sf::IntRect(sf::Vector2i(96, 256), sf::Vector2i(32, 32)));
    enemy_attacking_up_frames_vector.push_back(sf::IntRect(sf::Vector2i(128, 256), sf::Vector2i(32, 32)));
    enemy_attacking_up_frames_vector.push_back(sf::IntRect(sf::Vector2i(160, 256), sf::Vector2i(32, 32)));
    enemy_attacking_up_frames_vector.push_back(sf::IntRect(sf::Vector2i(192, 256), sf::Vector2i(32, 32)));
    std::vector<sf::IntRect>enemy_damage_down_frames_vector;
    enemy_damage_down_frames_vector.push_back(sf::IntRect(sf::Vector2i(0, 288), sf::Vector2i(32, 32)));
    enemy_damage_down_frames_vector.push_back(sf::IntRect(sf::Vector2i(32, 288), sf::Vector2i(32, 32)));
    enemy_damage_down_frames_vector.push_back(sf::IntRect(sf::Vector2i(64, 288), sf::Vector2i(32, 32)));
    std::vector<sf::IntRect>enemy_damage_right_frames_vector;
    enemy_damage_right_frames_vector.push_back(sf::IntRect(sf::Vector2i(0, 320), sf::Vector2i(32, 32)));
    enemy_damage_right_frames_vector.push_back(sf::IntRect(sf::Vector2i(32, 320), sf::Vector2i(32, 32)));
    enemy_damage_right_frames_vector.push_back(sf::IntRect(sf::Vector2i(64, 320), sf::Vector2i(32, 32)));
    std::vector<sf::IntRect>enemy_damage_left_frames_vector;
    enemy_damage_left_frames_vector.push_back(sf::IntRect(sf::Vector2i(192, 320), sf::Vector2i(32, 32)));
    enemy_damage_left_frames_vector.push_back(sf::IntRect(sf::Vector2i(160, 320), sf::Vector2i(32, 32)));
    enemy_damage_left_frames_vector.push_back(sf::IntRect(sf::Vector2i(128, 320), sf::Vector2i(32, 32)));
    std::vector<sf::IntRect>enemy_damage_up_frames_vector;
    enemy_damage_up_frames_vector.push_back(sf::IntRect(sf::Vector2i(0, 352), sf::Vector2i(32, 32)));
    enemy_damage_up_frames_vector.push_back(sf::IntRect(sf::Vector2i(32, 352), sf::Vector2i(32, 32)));
    enemy_damage_up_frames_vector.push_back(sf::IntRect(sf::Vector2i(64, 352), sf::Vector2i(32, 32)));
    std::vector<sf::IntRect>enemy_death_frames_vector;
    enemy_death_frames_vector.push_back(sf::IntRect(sf::Vector2i(0, 384), sf::Vector2i(32, 32)));
    enemy_death_frames_vector.push_back(sf::IntRect(sf::Vector2i(32, 384), sf::Vector2i(32, 32)));
    enemy_death_frames_vector.push_back(sf::IntRect(sf::Vector2i(64, 384), sf::Vector2i(32, 32)));
    enemy_death_frames_vector.push_back(sf::IntRect(sf::Vector2i(96, 384), sf::Vector2i(32, 32)));
    enemy_death_frames_vector.push_back(sf::IntRect(sf::Vector2i(128, 384), sf::Vector2i(32, 32)));






    /*sf::Clock clock;
    sf::Time delta_time;*/
    while (window.isOpen())
    {
        while (const std::optional event = window.pollEvent())
        {
            if (event->is<sf::Event::Closed>())
                window.close();
        }
        //Update
        /*delta_time = clock.restart();
        float elapsed = delta_time.asSeconds();
        //sf::Time limit = sf::seconds(2.0f);
        //for (int iterator = 0; iterator < enemy_positions.size(); iterator++) {
        //    if (enemies_state[iterator]) {
        //        if (enemies_movement_cooldown_clock[iterator].getElapsedTime().asSeconds() > limit.asSeconds()) {
        //            int a = 0;
        //        }
        //    }
        //}

        /*time_for_simulation -= health_bar_simulation_clock.restart();
        if (time_for_simulation <= sf::Time::Zero)
        {
            for (int iterator = health_bar_foreground_vector.size()-1; iterator >=0; iterator--)
            {
                if (health_bar_foreground_vector[iterator].getFillColor()==sf::Color::Red)
                {
                    health_bar_foreground_vector[iterator].setFillColor(sf::Color::Black);
                    break;
                }
            }
            time_for_simulation = sf::seconds(1);
        }*/
        sf::Vector2f center=player_sprite.getPosition();
        center.x = std::clamp(center.x, camera_view.getSize().x / 2, tile_size * tile_width - camera_view.getSize().x / 2);
        center.y = std::clamp(center.y, camera_view.getSize().y / 2, tile_size * tile_width - camera_view.getSize().y / 2);
        camera_view.setCenter(center);





        /*//std::cout << "Elapsed Time: " << clock.getElapsedTime().asSeconds() << std::endl;
        //std::cout << "cooldown Time: " << enemy_cooldown_between_moves_initial_value.asSeconds() << std::endl;
        delta_time = clock.restart();
        float delta_time_as_seconds = delta_time.asSeconds();*/
        float fixed_time = 1.f / 60.f;
        for (int iterator=0; iterator < enemy_positions.size(); iterator++) {
            if (enemies_character_state[iterator] == Character_state::Idle) {
                if (enemies_direction[iterator] == "right")
                {
                    enemies_idle_right_animation_timer[iterator] += fixed_time;
                    if (enemies_idle_right_animation_timer[iterator] >= frame_duration)
                    {
                        enemies_idle_right_animation_timer[iterator] = 0.f;
                        enemies_idle_right_current_frame[iterator] = (enemies_idle_right_current_frame[iterator] + 1) % enemy_idle_right_frames_vector.size();
                    }
                    enemies[iterator].setTexture(enemy_texture);
                    enemies[iterator].setTextureRect(enemy_idle_right_frames_vector[enemies_idle_right_current_frame[iterator]]);
                }
                else if (enemies_direction[iterator] == "down") {
                    enemies_idle_down_animation_timer[iterator] += fixed_time;
                    if (enemies_idle_down_animation_timer[iterator] >= frame_duration)
                    {
                        enemies_idle_down_animation_timer[iterator] = 0.f;
                        enemies_idle_down_current_frame[iterator] = (enemies_idle_down_current_frame[iterator] + 1) % enemy_idle_down_frames_vector.size();

                    }
                    enemies[iterator].setTexture(enemy_texture);
                    enemies[iterator].setTextureRect(enemy_idle_down_frames_vector[enemies_idle_down_current_frame[iterator]]);
                }
                else if (enemies_direction[iterator] == "up") {
                    enemies_idle_up_animation_timer[iterator] += fixed_time;
                    if (enemies_idle_up_animation_timer[iterator] >= frame_duration)
                    {
                        enemies_idle_up_animation_timer[iterator] = 0.f;
                        enemies_idle_up_current_frame[iterator] = (enemies_idle_up_current_frame[iterator] + 1) % enemy_idle_up_frames_vector.size();

                    }
                    enemies[iterator].setTexture(enemy_texture);
                    enemies[iterator].setTextureRect(enemy_idle_up_frames_vector[enemies_idle_up_current_frame[iterator]]);
                }
                else if (enemies_direction[iterator] == "left") {
                    enemies_idle_left_animation_timer[iterator] += fixed_time;
                    if (enemies_idle_left_animation_timer[iterator] >= frame_duration)
                    {
                        enemies_idle_left_animation_timer[iterator] = 0.f;
                        enemies_idle_left_current_frame[iterator] = (enemies_idle_left_current_frame[iterator] + 1) % enemy_idle_left_frames_vector.size();
                    }
                    enemies[iterator].setTexture(enemy_flipped_texture);
                    enemies[iterator].setTextureRect(enemy_idle_left_frames_vector[enemies_idle_left_current_frame[iterator]]);

                }
                else
                {

                }
            }
            else if (enemies_character_state[iterator] == Character_state::Moving) {
                if (enemies_direction[iterator] == "right")
                {
                    enemies_move_right_animation_timer[iterator] += fixed_time;
                    if (enemies_move_right_animation_timer[iterator] >= frame_duration)
                    {
                        enemies_move_right_animation_timer[iterator] = 0.f;
                        enemies_move_right_current_frame[iterator] += 1;
                    }
                    if (enemies_move_right_current_frame[iterator] > enemy_moving_right_frames_vector.size() - 1)
                    {
                        enemies_character_state[iterator] = Character_state::Idle;
                        enemies_move_right_current_frame[iterator] = 0;
                    }
                    else if (enemies_move_right_current_frame[iterator] <= enemy_moving_right_frames_vector.size() - 1) {
                        enemies[iterator].setTexture(enemy_texture);
                        enemies[iterator].setTextureRect(enemy_moving_right_frames_vector[enemies_move_right_current_frame[iterator]]);

                    }
                    else {

                    }
                }
                else if (enemies_direction[iterator] == "left") {
                    enemies_move_left_animation_timer[iterator] += fixed_time;
                    if (enemies_move_left_animation_timer[iterator] >= frame_duration)
                    {
                        enemies_move_left_animation_timer[iterator] = 0.f;
                        enemies_move_left_current_frame[iterator] += 1;
                    }
                    if (enemies_move_left_current_frame[iterator] > enemy_moving_left_frames_vector.size() - 1)
                    {
                        enemies_character_state[iterator] = Character_state::Idle;
                        enemies_move_left_current_frame[iterator] = 0;
                    }
                    else if (enemies_move_left_current_frame[iterator] <= enemy_moving_left_frames_vector.size() - 1) {
                        enemies[iterator].setTexture(enemy_flipped_texture);
                        enemies[iterator].setTextureRect(enemy_moving_left_frames_vector[enemies_move_left_current_frame[iterator]]);

                    }
                    else {

                    }
                }
                else if (enemies_direction[iterator] == "down") {
                    enemies_move_down_animation_timer[iterator] += fixed_time;
                    if (enemies_move_down_animation_timer[iterator] >= frame_duration)
                    {
                        enemies_move_down_animation_timer[iterator] = 0.f;
                        enemies_move_down_current_frame[iterator] += 1;
                    }
                    if (enemies_move_down_current_frame[iterator] >= enemy_moving_down_frames_vector.size() - 1)
                    {
                        enemies_character_state[iterator] = Character_state::Idle;
                        enemies_move_down_current_frame[iterator] = 0;
                    }
                    else if (enemies_move_down_current_frame[iterator] < enemy_moving_down_frames_vector.size() - 1) {
                        enemies[iterator].setTexture(enemy_texture);
                        enemies[iterator].setTextureRect(enemy_moving_down_frames_vector[enemies_move_down_current_frame[iterator]]);

                    }
                    else {

                    }
                }
                else if (enemies_direction[iterator] == "up") {
                    enemies_move_up_animation_timer[iterator] += fixed_time;
                    if (enemies_move_up_animation_timer[iterator] >= frame_duration)
                    {
                        enemies_move_up_animation_timer[iterator] = 0.f;
                        enemies_move_up_current_frame[iterator] += 1;
                    }
                    if (enemies_move_up_current_frame[iterator] >= enemy_moving_up_frames_vector.size() - 1)
                    {
                        enemies_character_state[iterator] = Character_state::Idle;
                        enemies_move_up_current_frame[iterator] = 0;
                    }
                    else if (enemies_move_up_current_frame[iterator] < enemy_moving_up_frames_vector.size() - 1) {
                        enemies[iterator].setTexture(enemy_texture);
                        enemies[iterator].setTextureRect(enemy_moving_up_frames_vector[enemies_move_up_current_frame[iterator]]);

                    }
                    else {

                    }
                }
                else
                {

                }
            }
            else if (enemies_character_state[iterator] == Character_state::Attack) {
                if (enemies_direction[iterator] == "right")
                {
                    enemies_attack_right_animation_timer[iterator] += fixed_time;
                    if (enemies_attack_right_animation_timer[iterator] >= frame_duration)
                    {
                        enemies_attack_right_animation_timer[iterator] = 0.f;
                        enemies_attack_right_current_frame[iterator] += 1;
                    }
                    if (enemies_attack_right_current_frame[iterator] > enemy_attacking_right_frames_vector.size() - 1)
                    {
                        enemies_character_state[iterator] = Character_state::Idle;
                        enemies_attack_right_current_frame[iterator] = 0;
                    }
                    else if (enemies_attack_right_current_frame[iterator] <= enemy_attacking_right_frames_vector.size() - 1) {
                        enemies[iterator].setTexture(enemy_texture);
                        enemies[iterator].setTextureRect(enemy_attacking_right_frames_vector[enemies_attack_right_current_frame[iterator]]);

                    }
                    else {

                    }
                }
                else if (enemies_direction[iterator] == "left") {
                    enemies_attack_left_animation_timer[iterator] += fixed_time;
                    if (enemies_attack_left_animation_timer[iterator] >= frame_duration)
                    {
                        enemies_attack_left_animation_timer[iterator] = 0.f;
                        enemies_attack_left_current_frame[iterator] += 1;
                    }
                    if (enemies_attack_left_current_frame[iterator] > enemy_attacking_left_frames_vector.size() - 1)
                    {
                        enemies_character_state[iterator] = Character_state::Idle;
                        enemies_attack_left_current_frame[iterator] = 0;
                    }
                    else if (enemies_attack_left_current_frame[iterator] <= enemy_attacking_left_frames_vector.size() - 1) {
                        enemies[iterator].setTexture(enemy_flipped_texture);
                        enemies[iterator].setTextureRect(enemy_attacking_left_frames_vector[enemies_attack_left_current_frame[iterator]]);

                    }
                    else {

                    }
                }
                else if (enemies_direction[iterator] == "down") {
                    enemies_attack_down_animation_timer[iterator] += fixed_time;
                    if (enemies_attack_down_animation_timer[iterator] >= frame_duration)
                    {
                        enemies_attack_down_animation_timer[iterator] = 0.f;
                        enemies_attack_down_current_frame[iterator] += 1;
                    }
                    if (enemies_attack_down_current_frame[iterator] > enemy_attacking_down_frames_vector.size() - 1)
                    {
                        enemies_character_state[iterator] = Character_state::Idle;
                        enemies_attack_down_current_frame[iterator] = 0;
                    }
                    else if (enemies_attack_down_current_frame[iterator] <= enemy_attacking_down_frames_vector.size() - 1) {
                        enemies[iterator].setTexture(enemy_texture);
                        enemies[iterator].setTextureRect(enemy_attacking_down_frames_vector[enemies_attack_down_current_frame[iterator]]);

                    }
                    else {

                    }
                }
                else if (enemies_direction[iterator] == "up") {
                    enemies_attack_up_animation_timer[iterator] += fixed_time;
                    if (enemies_attack_up_animation_timer[iterator] >= frame_duration)
                    {
                        enemies_attack_up_animation_timer[iterator] = 0.f;
                        enemies_attack_up_current_frame[iterator] += 1;
                    }
                    if (enemies_attack_up_current_frame[iterator] > enemy_attacking_up_frames_vector.size() - 1)
                    {
                        enemies_character_state[iterator] = Character_state::Idle;
                        enemies_attack_up_current_frame[iterator] = 0;
                    }
                    else if (enemies_attack_up_current_frame[iterator] <= enemy_attacking_up_frames_vector.size() - 1) {
                        enemies[iterator].setTexture(enemy_texture);
                        enemies[iterator].setTextureRect(enemy_attacking_up_frames_vector[enemies_attack_up_current_frame[iterator]]);

                    }
                    else {

                    }
                }
                else
                {

                }
            }
            else if (enemies_character_state[iterator] == Character_state::Damage) {
                if (enemies_direction[iterator] == "right")
                {
                    enemies_damage_right_animation_timer[iterator] += fixed_time;
                    if (enemies_damage_right_animation_timer[iterator] >= frame_duration)
                    {
                        enemies_damage_right_animation_timer[iterator] = 0.f;
                        enemies_damage_right_current_frame[iterator] += 1;
                    }
                    if (enemies_damage_right_current_frame[iterator] > enemy_damage_right_frames_vector.size() - 1)
                    {
                        enemies_character_state[iterator] = Character_state::Idle;
                        enemies_damage_right_current_frame[iterator] = 0;
                    }
                    else if (enemies_damage_right_current_frame[iterator] <= enemy_damage_right_frames_vector.size() - 1) {
                        enemies[iterator].setTexture(enemy_texture);
                        enemies[iterator].setTextureRect(enemy_damage_right_frames_vector[enemies_damage_right_current_frame[iterator]]);

                    }
                    else {

                    }
                }
                else if (enemies_direction[iterator] == "left") {
                    enemies_damage_left_animation_timer[iterator] += fixed_time;
                    if (enemies_damage_left_animation_timer[iterator] >= frame_duration)
                    {
                        enemies_damage_left_animation_timer[iterator] = 0.f;
                        enemies_damage_left_current_frame[iterator] += 1;
                    }
                    if (enemies_damage_left_current_frame[iterator] > enemy_damage_left_frames_vector.size() - 1)
                    {
                        enemies_character_state[iterator] = Character_state::Idle;
                        enemies_damage_left_current_frame[iterator] = 0;
                    }
                    else if (enemies_damage_left_current_frame[iterator] <= enemy_damage_left_frames_vector.size() - 1) {
                        enemies[iterator].setTexture(enemy_flipped_texture);
                        enemies[iterator].setTextureRect(enemy_damage_left_frames_vector[enemies_damage_left_current_frame[iterator]]);

                    }
                    else {

                    }
                }
                else if (enemies_direction[iterator] == "down") {
                    enemies_damage_down_animation_timer[iterator] += fixed_time;
                    if (enemies_damage_down_animation_timer[iterator] >= frame_duration)
                    {
                        enemies_damage_down_animation_timer[iterator] = 0.f;
                        enemies_damage_down_current_frame[iterator] += 1;
                    }
                    if (enemies_damage_down_current_frame[iterator] > enemy_damage_down_frames_vector.size() - 1)
                    {
                        enemies_character_state[iterator] = Character_state::Idle;
                        enemies_damage_down_current_frame[iterator] = 0;
                    }
                    else if (enemies_damage_down_current_frame[iterator] <= enemy_damage_down_frames_vector.size() - 1) {
                        enemies[iterator].setTexture(enemy_texture);
                        enemies[iterator].setTextureRect(enemy_damage_down_frames_vector[enemies_damage_down_current_frame[iterator]]);

                    }
                    else {

                    }
                }
                else if (enemies_direction[iterator] == "up") {
                    enemies_damage_up_animation_timer[iterator] += fixed_time;
                    if (enemies_damage_up_animation_timer[iterator] >= frame_duration)
                    {
                        enemies_damage_up_animation_timer[iterator] = 0.f;
                        enemies_damage_up_current_frame[iterator] += 1;
                    }
                    if (enemies_damage_up_current_frame[iterator] > enemy_damage_up_frames_vector.size() - 1)
                    {
                        enemies_character_state[iterator] = Character_state::Idle;
                        enemies_damage_up_current_frame[iterator] = 0;
                    }
                    else if (enemies_damage_up_current_frame[iterator] <= enemy_damage_up_frames_vector.size() - 1) {
                        enemies[iterator].setTexture(enemy_texture);
                        enemies[iterator].setTextureRect(enemy_damage_up_frames_vector[enemies_damage_up_current_frame[iterator]]);

                    }
                    else {

                    }
                }
                else
                {

                }

            }
            else if (enemies_character_state[iterator] == Character_state::Death) {
                enemies_death_animation_timer[iterator] += fixed_time;
                if (enemies_death_animation_timer[iterator] >= frame_duration)
                {
                    enemies_death_animation_timer[iterator] = 0.f;
                    enemies_death_current_frame[iterator] += 1;
                }
                if (enemies_death_current_frame[iterator] > enemy_death_frames_vector.size() - 1)
                {
                    enemies_death_current_frame[iterator] -= 1;
                    enemies[iterator].setTextureRect(enemy_death_frames_vector[enemies_death_current_frame[iterator]]);
                }
                else if (enemies_death_current_frame[iterator] <= enemy_death_frames_vector.size() - 1) {
                    enemies[iterator].setTexture(enemy_texture);
                    enemies[iterator].setTextureRect(enemy_death_frames_vector[enemies_death_current_frame[iterator]]);

                }
                else {

                }
            }
            else {

            }
        }
        




        if (player_state == Character_state::Idle) {
            if (player_direction == "right") {
                idle_right_animation_timer += fixed_time;
                if (idle_right_animation_timer >= frame_duration)
                {
                    idle_right_animation_timer = 0.f;
                    idle_right_current_frame = (idle_right_current_frame + 1) % idle_right_frames_vector.size();

                }
                player_sprite.setTexture(player_texture);
                player_sprite.setTextureRect(idle_right_frames_vector[idle_right_current_frame]);
            }
            else if (player_direction == "left") {
                idle_left_animation_timer += fixed_time;
                if (idle_left_animation_timer >= frame_duration)
                {
                    idle_left_animation_timer = 0.f;
                    idle_left_current_frame = (idle_left_current_frame + 1) % idle_left_frames_vector.size();

                }
                player_sprite.setTexture(player_flipped_texture);
                player_sprite.setTextureRect(idle_left_frames_vector[idle_left_current_frame]);
            }
            else if (player_direction == "down") {
                idle_down_animation_timer += fixed_time;
                if (idle_down_animation_timer >= frame_duration)
                {
                    idle_down_animation_timer = 0.f;
                    idle_down_current_frame = (idle_down_current_frame + 1) % idle_down_frames_vector.size();

                }
                player_sprite.setTexture(player_texture);
                player_sprite.setTextureRect(idle_down_frames_vector[idle_down_current_frame]);
            }
            else if (player_direction == "up") {
                idle_up_animation_timer += fixed_time;
                if (idle_up_animation_timer >= frame_duration)
                {
                    idle_up_animation_timer = 0.f;
                    idle_up_current_frame = (idle_up_current_frame + 1) % idle_up_frames_vector.size();

                }
                player_sprite.setTexture(player_texture);
                player_sprite.setTextureRect(idle_up_frames_vector[idle_up_current_frame]);
            }
            else
            {

            }
        }
        else if (player_state == Character_state::Attack) {
            if (player_direction == "right") {
                attack_right_animation_timer += fixed_time;
                if (attack_right_animation_timer >= frame_duration)
                {
                    attack_right_animation_timer = 0.f;
                    attack_right_current_frame+=1;
                }
                if (attack_right_current_frame >= attack_right_frames_vector.size()-1)
                {
                    player_state = Character_state::Idle;
                    attack_right_current_frame = 0;
                }
                else if (attack_right_current_frame<attack_right_frames_vector.size()-1) {
                    player_sprite.setTexture(player_texture);
                    player_sprite.setTextureRect(attack_right_frames_vector[attack_right_current_frame]);
                }
                else {

                }
            }
            else if (player_direction == "left") {
                attack_left_animation_timer += fixed_time;
                if (attack_left_animation_timer >= frame_duration)
                {
                    attack_left_animation_timer = 0.f;
                    attack_left_current_frame += 1;
                }
                if (attack_left_current_frame >= attack_left_frames_vector.size() - 1)
                {
                    player_state = Character_state::Idle;
                    attack_left_current_frame = 0;
                }
                else if (attack_left_current_frame < attack_left_frames_vector.size() - 1) {
                    player_sprite.setTexture(player_flipped_texture);
                    player_sprite.setTextureRect(attack_left_frames_vector[attack_left_current_frame]);
                }
                else {

                }
            }
            else if (player_direction == "down") {
                attack_down_animation_timer += fixed_time;
                if (attack_down_animation_timer >= frame_duration)
                {
                    attack_down_animation_timer = 0.f;
                    attack_down_current_frame += 1;
                }
                if (attack_down_current_frame >= attack_down_frames_vector.size() - 1)
                {
                    player_state = Character_state::Idle;
                    attack_down_current_frame = 0;
                }
                else if (attack_down_current_frame < attack_down_frames_vector.size() - 1) {
                    player_sprite.setTexture(player_texture);
                    player_sprite.setTextureRect(attack_down_frames_vector[attack_down_current_frame]);
                }
                else {

                }
            }
            else if (player_direction == "up") {
                attack_up_animation_timer += fixed_time;
                if (attack_up_animation_timer >= frame_duration)
                {
                    attack_up_animation_timer = 0.f;
                    attack_up_current_frame += 1;
                }
                if (attack_up_current_frame >= attack_up_frames_vector.size() - 1)
                {
                    player_state = Character_state::Idle;
                    attack_up_current_frame = 0;
                }
                else if (attack_up_current_frame < attack_up_frames_vector.size() - 1) {
                    player_sprite.setTexture(player_texture);
                    player_sprite.setTextureRect(attack_up_frames_vector[attack_up_current_frame]);
                }
                else {

                }
            }
            else
            {

            }
        }
        else if (player_state == Character_state::Moving) {
            if (player_direction == "right") {
                move_right_animation_timer += fixed_time;
                if (move_right_animation_timer >= frame_duration)
                {
                    move_right_animation_timer = 0.f;
                    move_right_current_frame += 1;
                }
                if (move_right_current_frame >= move_right_frames_vector.size() - 1)
                {
                    player_state = Character_state::Idle;
                    move_right_current_frame = 0;
                }
                else if (move_right_current_frame < move_right_frames_vector.size() - 1) {
                    player_sprite.setTexture(player_texture);
                    player_sprite.setTextureRect(move_right_frames_vector[move_right_current_frame]);
                    
                }
                else {

                }
            }
            else if (player_direction == "left") {
                move_left_animation_timer += fixed_time;
                if (move_left_animation_timer >= frame_duration)
                {
                    move_left_animation_timer = 0.f;
                    move_left_current_frame += 1;
                }
                if (move_left_current_frame >= move_left_frames_vector.size() - 1)
                {
                    player_state = Character_state::Idle;
                    move_left_current_frame = 0;
                }
                else if (move_left_current_frame < move_left_frames_vector.size() - 1) {
                    player_sprite.setTexture(player_flipped_texture);
                    player_sprite.setTextureRect(move_left_frames_vector[move_left_current_frame]);
                }
                else {

                }
            }
            else if (player_direction == "down") {
                move_down_animation_timer += fixed_time;
                if (move_down_animation_timer >= frame_duration)
                {
                    move_down_animation_timer = 0.f;
                    move_down_current_frame += 1;
                }
                if (move_down_current_frame >= move_down_frames_vector.size() - 1)
                {
                    player_state = Character_state::Idle;
                    move_down_current_frame = 0;
                }
                else if (move_down_current_frame < move_down_frames_vector.size() - 1) {
                    player_sprite.setTexture(player_texture);
                    player_sprite.setTextureRect(move_down_frames_vector[move_down_current_frame]);
                }
                else {

                }
            }
            else if (player_direction == "up") {
                move_up_animation_timer += fixed_time;
                if (move_up_animation_timer >= frame_duration)
                {
                    move_up_animation_timer = 0.f;
                    move_up_current_frame += 1;
                }
                if (move_up_current_frame >= move_up_frames_vector.size() - 1)
                {
                    player_state = Character_state::Idle;
                    move_up_current_frame = 0;
                }
                else if (move_up_current_frame < move_up_frames_vector.size() - 1) {
                    player_sprite.setTexture(player_texture);
                    player_sprite.setTextureRect(move_up_frames_vector[move_up_current_frame]);
                }
                else {

                }
            }
            else
            {

            }
        }
        else if (player_state == Character_state::Death) {
            if (player_direction == "right") {
                death_right_animation_timer += fixed_time;
                if (death_right_animation_timer >= frame_duration)
                {
                    death_right_animation_timer = 0.f;
                    death_right_current_frame += 1;
                }
                if (death_right_current_frame >= death_right_frames_vector.size() - 1)
                {
                    //player_state = Character_state::Idle;
                    death_right_current_frame = death_right_frames_vector.size() - 1;
                }
                else if (death_right_current_frame < death_right_frames_vector.size() - 1) {
                    player_sprite.setTexture(player_texture);
                    player_sprite.setTextureRect(death_right_frames_vector[death_right_current_frame]);
                }
                else {

                }
            }
            else if (player_direction == "left") {
                death_left_animation_timer += fixed_time;
                if (death_left_animation_timer >= frame_duration)
                {
                    death_left_animation_timer = 0.f;
                    death_left_current_frame += 1;
                }
                if (death_left_current_frame >= death_left_frames_vector.size() - 1)
                {
                    //player_state = Character_state::Idle;
                    death_right_current_frame = death_right_frames_vector.size() - 1;
                }
                else if (death_left_current_frame < death_left_frames_vector.size() - 1) {
                    player_sprite.setTexture(player_flipped_texture);
                    player_sprite.setTextureRect(death_left_frames_vector[death_left_current_frame]);
                }
                else {

                }
            }
            else {
                death_left_animation_timer += fixed_time;
                if (death_left_animation_timer >= frame_duration)
                {
                    death_left_animation_timer = 0.f;
                    death_left_current_frame += 1;
                }
                if (death_left_current_frame >= death_left_frames_vector.size() - 1)
                {
                    //player_state = Character_state::Idle;
                    death_right_current_frame = death_right_frames_vector.size() - 1;
                }
                else if (death_left_current_frame < death_left_frames_vector.size() - 1) {
                    player_sprite.setTexture(player_flipped_texture);
                    player_sprite.setTextureRect(death_left_frames_vector[death_left_current_frame]);
                }
                else {

                }
            }
        }
        else {

        }
        




        if (update_level_text==true)
        {
            player_current_level_text.setString("Level:" + std::to_string(player_current_level));
            update_level_text = false;
        }





        for (int iterator = 0; iterator<health_bar_vector.size(); iterator++)
        {
            if (health_bar_vector[iterator].getFillColor() == sf::Color::Black)
            {
                int a = 0;
            }
            else
            {
                break;
            }
            player_current_health = 0;
        }





        if (player_swinging == true) {
            player_swing_duration -= player_swing_duration_clock.restart();
        }
        else
        {
            player_swing_hitbox.setPosition(sf::Vector2f(-500,-500));

        }
        if (player_swing_duration <= sf::Time::Zero) {
            player_swinging = false;
            player_swing_duration = sf::seconds(0.15f);
        }





        for (int iterator=0; iterator < enemy_positions.size(); iterator++) {
            if (enemies_swinging[iterator] == true) {
                enemy_swing_duration -= enemies_swing_duration_clock[iterator].restart();
            }
            else {
                enemies_hitbox[iterator].setPosition(sf::Vector2f(-1000, -1000));
            }
            if (enemy_swing_duration <= sf::Time::Zero) {
                enemies_swinging[iterator] = false;
                enemy_swing_duration = sf::seconds(0.15f);
            }
        }





        /*//sf::Time sdtime = sf::seconds(5.f);
        //sf::Time sdtime_timer=sf::Time::Zero;
        //sf::Time elapsed = enemy_movement_cooldown_clock.getElapsedTime();
        //sdtime_timer += elapsed;
        //if (elapsed - sdtime_timer > sdtime) {
            //sdtime_timer = elapsed;
        //}*/
        for (int iterator=0; iterator < enemy_positions.size(); iterator++) {
            if (enemies_alive[iterator]) {
                /*//sf::sleep(sf::milliseconds(100));
                //std::cout << "Elapsed Time: " << enemies_cooldown_between_moves_timer[iterator] << std::endl;
                //std::cout << "cooldown Time: " << enemy_cooldown_between_moves_initial_value.asSeconds() << std::endl;*/
                std::string direction = get_direction(sf::Vector2i(enemies[iterator].getPosition()) / tile_size, sf::Vector2i(player_sprite.getPosition()) / tile_size);
                if (enemies_movement_cooldown_clock[iterator].getElapsedTime().asSeconds() > enemy_cooldown_between_moves_initial_value.asSeconds()) {
                    if (manhattan_distance(sf::Vector2i(enemies[iterator].getPosition()) / tile_size, sf::Vector2i(player_sprite.getPosition()) / tile_size) <= 1 && player_alive==true) {
                        int a = 0;
                        enemies_character_state[iterator] = Character_state::Attack;
                        enemies_swinging[iterator] = true;
                        enemies_hitbox[iterator].setPosition(player_sprite.getPosition());
                    }
                    else {
                        if (enemy_player_nearbys[iterator] == true && player_alive==true) {
                            if (direction == "left") {
                                enemies_alive[iterator] = Character_state::Moving;
                                enemies[iterator].move(sf::Vector2f(-tile_size, 0));
                                enemies_direction[iterator] = "left";
                                sf::Vector2f future_position = enemies[iterator].getPosition();
                                for (int iterator_2 = 0; iterator_2 < inaccessible_positions.size(); iterator_2++) {
                                    sf::Vector2i future_position_tile_based = sf::Vector2i(future_position.x / tile_size, future_position.y / tile_size);
                                    if (future_position_tile_based == inaccessible_positions[iterator_2]) {
                                        enemies[iterator].move(sf::Vector2f(tile_size, 0));
                                    }
                                }
                            }
                            else if (direction == "right") {
                                enemies_alive[iterator] = Character_state::Moving;
                                enemies[iterator].move(sf::Vector2f(tile_size, 0));
                                enemies_direction[iterator] = "right";
                                sf::Vector2f future_position = enemies[iterator].getPosition();
                                for (int iterator_2 = 0; iterator_2 < inaccessible_positions.size(); iterator_2++) {
                                    sf::Vector2i future_position_tile_based = sf::Vector2i(future_position.x / tile_size, future_position.y / tile_size);
                                    if (future_position_tile_based == inaccessible_positions[iterator_2]) {
                                        enemies[iterator].move(sf::Vector2f(-tile_size, 0));
                                    }
                                }
                            }
                            else if (direction == "up") {
                                enemies_alive[iterator] = Character_state::Moving;
                                enemies[iterator].move(sf::Vector2f(0, -tile_size));
                                enemies_direction[iterator] = "up";
                                sf::Vector2f future_position = enemies[iterator].getPosition();
                                for (int iterator_2 = 0; iterator_2 < inaccessible_positions.size(); iterator_2++) {
                                    sf::Vector2i future_position_tile_based = sf::Vector2i(future_position.x / tile_size, future_position.y / tile_size);
                                    if (future_position_tile_based == inaccessible_positions[iterator_2]) {
                                        enemies[iterator].move(sf::Vector2f(0, tile_size));
                                    }
                                }
                            }
                            else if (direction == "down") {
                                enemies_alive[iterator] = Character_state::Moving;
                                enemies[iterator].move(sf::Vector2f(0, tile_size));
                                enemies_direction[iterator] = "down";
                                sf::Vector2f future_position = enemies[iterator].getPosition();
                                for (int iterator_2 = 0; iterator_2 < inaccessible_positions.size(); iterator_2++) {
                                    sf::Vector2i future_position_tile_based = sf::Vector2i(future_position.x / tile_size, future_position.y / tile_size);
                                    if (future_position_tile_based == inaccessible_positions[iterator_2]) {
                                        enemies[iterator].move(sf::Vector2f(0, -tile_size));
                                    }
                                }
                            }
                            else
                            {

                            }
                        }
                    }
                    /*//enemies_movement_cooldown_clock[iterator].restart();
                    //enemies_cooldown_between_moves_timer[iterator]=0.0f;*/
                    enemies_movement_cooldown_clock[iterator].restart();
                }
            }
            if (manhattan_distance(sf::Vector2i(enemies[iterator].getPosition()) / tile_size, sf::Vector2i(player_sprite.getPosition()) / tile_size) <= 5) {
                enemy_player_nearbys[iterator] = true;
            }
        }
        




        sf::Time player_input_cooldown_clock_elapsed_time = player_input_cooldown_clock.getElapsedTime();
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A))
        {
            if (player_input_cooldown_clock_elapsed_time - last_player_input >= player_cooldown_between_moves && player_alive == true) {
                player_sprite.move(sf::Vector2f(-tile_size, 0));
                sf::Vector2f future_position=player_sprite.getPosition();
                for (int iterator = 0; iterator < inaccessible_positions.size(); iterator++) {
                    sf::Vector2i future_position_tile_based = sf::Vector2i(future_position.x / tile_size, future_position.y/tile_size);
                    if (future_position_tile_based == inaccessible_positions[iterator]) {
                        player_sprite.move(sf::Vector2f(tile_size, 0));
                    }
                }
                player_direction = "left";
                player_state = Character_state::Moving;
                last_player_input = player_input_cooldown_clock.getElapsedTime();
            }

        }
        else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D))
        {
            if (player_input_cooldown_clock_elapsed_time - last_player_input >= player_cooldown_between_moves && player_alive == true) {
                player_sprite.move(sf::Vector2f(tile_size, 0));
                sf::Vector2f future_position = player_sprite.getPosition();
                for (int iterator = 0; iterator < inaccessible_positions.size(); iterator++) {
                    sf::Vector2i future_position_tile_based = sf::Vector2i(future_position.x / tile_size, future_position.y / tile_size);
                    if (future_position_tile_based == inaccessible_positions[iterator]) {
                        player_sprite.move(sf::Vector2f(-tile_size, 0));
                    }
                }
                player_direction = "right";
                player_state = Character_state::Moving;
                last_player_input = player_input_cooldown_clock.getElapsedTime();
            }
        }
        else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::W))
        {
            if (player_input_cooldown_clock_elapsed_time - last_player_input >= player_cooldown_between_moves && player_alive == true) {
                player_sprite.move(sf::Vector2f(0, -tile_size));
                sf::Vector2f future_position = player_sprite.getPosition();
                for (int iterator = 0; iterator < inaccessible_positions.size(); iterator++) {
                    sf::Vector2i future_position_tile_based = sf::Vector2i(future_position.x / tile_size, future_position.y / tile_size);
                    if (future_position_tile_based == inaccessible_positions[iterator]) {
                        player_sprite.move(sf::Vector2f(0, tile_size));
                    }
                }
                player_direction = "up";
                player_state = Character_state::Moving;
                last_player_input = player_input_cooldown_clock.getElapsedTime();
            }
        }
        else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::S))
        {
            if (player_input_cooldown_clock_elapsed_time - last_player_input >= player_cooldown_between_moves && player_alive == true) {
                player_sprite.move(sf::Vector2f(0, tile_size));
                sf::Vector2f future_position = player_sprite.getPosition();
                for (int iterator = 0; iterator < inaccessible_positions.size(); iterator++) {
                    sf::Vector2i future_position_tile_based = sf::Vector2i(future_position.x / tile_size, future_position.y / tile_size);
                    if (future_position_tile_based == inaccessible_positions[iterator]) {
                        player_sprite.move(sf::Vector2f(0, -tile_size));
                    }
                }
                player_direction = "down";
                player_state = Character_state::Moving;
                last_player_input = player_input_cooldown_clock.getElapsedTime();
            }
        }
        else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::LShift))
        {
            int a = 0;
        }
        else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Space))
        {
            if (player_input_cooldown_clock_elapsed_time - last_player_input >= player_cooldown_between_moves && player_alive== true) {
                player_swinging = true;
                player_state = Character_state::Attack;
                last_player_input = player_input_cooldown_clock.getElapsedTime();
                if (player_direction == "right") {
                    sf::Vector2f player_hitbox_position = player_sprite.getPosition() + sf::Vector2f(tile_size, 0);
                    player_swing_hitbox.setPosition(player_hitbox_position);
                }
                else if (player_direction == "left") {
                    sf::Vector2f player_hitbox_position = player_sprite.getPosition() + sf::Vector2f(-tile_size, 0);
                    player_swing_hitbox.setPosition(player_hitbox_position);
                }
                else if (player_direction == "up") {
                    sf::Vector2f player_hitbox_position = player_sprite.getPosition() + sf::Vector2f(0, -tile_size);
                    player_swing_hitbox.setPosition(player_hitbox_position);
                }
                else if (player_direction == "down") {
                    sf::Vector2f player_hitbox_position = player_sprite.getPosition() + sf::Vector2f(0, tile_size);
                    player_swing_hitbox.setPosition(player_hitbox_position);
                }
                else {

                }
            }
        }
        else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Enter))
        {
            if (player_input_cooldown_clock_elapsed_time - last_player_input >= player_cooldown_between_moves) {
                if (game_menu) {

                    game_menu = false;

                }
                else {
                    if (player_alive == false) {
                        //press_enter_to_restart_text.setPosition(sf::Vector2f(window_size_x / 2 - 370, window_size_y / 2 - 200));
                        death_right_current_frame = 0;
                        death_left_current_frame = 0;
                        player_alive = true;
                        player_current_level = 1;
                        update_level_text = true;
                        player_current_health = health_bar_rectangles;
                        player_state = Character_state::Idle;
                        player_sprite.setPosition(player_level_0_default_position);
                        current_map = 0;






                        clear_map();
                        load_map("assets/levels/level_0.png",tile_texture, tile_texture_2, tile_texture_3, tile_texture_4, tile_texture_5);
                        reset_enemies();
                        reset_potions();
                        /*for (int iterator = 0; iterator < enemy_positions.size(); iterator++) {
                            enemy_player_nearbys[iterator] = false;
                            enemies_direction[iterator] = "left";
                            sf::Vector2f enemy_position = enemy_positions[iterator];
                            //sf::Vector2i a = sf::Vector2i(enemy_position.x / tile_size, enemy_position.y / tile_size);
                            enemies[iterator].setPosition(enemy_position);
                            enemies_health[iterator] = 2;
                            enemies_swinging[iterator] = false;
                            enemies_state[iterator] = true;
                            enemies_character_state[iterator] = Character_state::Idle;
                            enemies_idle_left_animation_timer[iterator] = 0;
                            enemies_idle_left_current_frame[iterator] = 0;
                            enemies_idle_right_animation_timer[iterator] = 0;
                            enemies_idle_right_current_frame[iterator] = 0;
                            enemies_idle_up_animation_timer[iterator] = 0;
                            enemies_idle_up_current_frame[iterator] = 0;
                            enemies_idle_down_animation_timer[iterator] = 0;
                            enemies_idle_down_current_frame[iterator] = 0;
                            enemies_move_down_animation_timer[iterator] = 0;
                            enemies_move_down_current_frame[iterator] = 0;
                            enemies_move_up_animation_timer[iterator] = 0;
                            enemies_move_up_current_frame[iterator] = 0;
                            enemies_move_left_animation_timer[iterator] = 0;
                            enemies_move_left_current_frame[iterator] = 0;
                            enemies_move_right_animation_timer[iterator] = 0;
                            enemies_move_right_current_frame[iterator] = 0;
                            enemies_attack_down_animation_timer[iterator] = 0;
                            enemies_attack_down_current_frame[iterator] = 0;
                            enemies_attack_up_animation_timer[iterator] = 0;
                            enemies_attack_up_current_frame[iterator] = 0;
                            enemies_attack_right_animation_timer[iterator] = 0;
                            enemies_attack_right_current_frame[iterator] = 0;
                            enemies_attack_left_animation_timer[iterator] = 0;
                            enemies_attack_left_current_frame[iterator] = 0;
                            enemies_death_animation_timer[iterator] = 0;
                            enemies_death_current_frame[iterator] = 0;
                            enemies_damage_right_animation_timer[iterator] = 0;
                            enemies_damage_right_current_frame[iterator] = 0;
                            enemies_damage_left_animation_timer[iterator] = 0;
                            enemies_damage_left_current_frame[iterator] = 0;
                            enemies_damage_up_animation_timer[iterator] = 0;
                            enemies_damage_up_current_frame[iterator] = 0;
                            enemies_damage_down_animation_timer[iterator] = 0;
                            enemies_damage_down_current_frame[iterator] = 0;





                            enemy_player_nearbys.push_back(enemy_player_nearby);
                            enemies_hitbox.push_back(enemy_swing_hitbox);
                            enemies.push_back(enemy);
                            enemies_direction.push_back(enemy_direction);
                            enemies_character_state.push_back(Character_state::Idle);
                            enemies_health.push_back(enemy_health);
                            enemies_swinging.push_back(enemy_swinging);
                            enemies_state.push_back(enemy_state);
                            enemies_cooldown_between_moves_timer.push_back(0.0f);
                            enemies_swing_duration_clock.push_back(enemy_swing_duration_clock);
                            enemies_movement_cooldown_clock.push_back(enemy_movement_cooldown_clock);





                            enemies_idle_left_animation_timer.push_back(0);
                            enemies_idle_right_animation_timer.push_back(0);
                            enemies_idle_down_animation_timer.push_back(0);
                            enemies_idle_up_animation_timer.push_back(0);
                            enemies_idle_left_current_frame.push_back(0);
                            enemies_idle_right_current_frame.push_back(0);
                            enemies_idle_up_current_frame.push_back(0);
                            enemies_idle_down_current_frame.push_back(0);





                            enemies_move_right_animation_timer.push_back(0);
                            enemies_move_left_animation_timer.push_back(0);
                            enemies_move_down_animation_timer.push_back(0);
                            enemies_move_up_animation_timer.push_back(0);
                            enemies_move_left_current_frame.push_back(0);
                            enemies_move_right_current_frame.push_back(0);
                            enemies_move_up_current_frame.push_back(0);
                            enemies_move_down_current_frame.push_back(0);





                            enemies_attack_right_animation_timer.push_back(0);
                            enemies_attack_left_animation_timer.push_back(0);
                            enemies_attack_down_animation_timer.push_back(0);
                            enemies_attack_up_animation_timer.push_back(0);
                            enemies_attack_left_current_frame.push_back(0);
                            enemies_attack_right_current_frame.push_back(0);
                            enemies_attack_up_current_frame.push_back(0);
                            enemies_attack_down_current_frame.push_back(0);





                            enemies_damage_right_animation_timer.push_back(0);
                            enemies_damage_left_animation_timer.push_back(0);
                            enemies_damage_down_animation_timer.push_back(0);
                            enemies_damage_up_animation_timer.push_back(0);
                            enemies_damage_left_current_frame.push_back(0);
                            enemies_damage_right_current_frame.push_back(0);
                            enemies_damage_up_current_frame.push_back(0);
                            enemies_damage_down_current_frame.push_back(0);





                            enemies_death_animation_timer.push_back(0);
                            enemies_death_current_frame.push_back(0);
                        }*/
                        reset_ui();
                        level_transition_positions.push_back(sf::Vector2i(19, 6));
                        level_transition_positions.push_back(sf::Vector2i(19, 7));
                        level_transition_positions.push_back(sf::Vector2i(19, 8));
                        for (int iterator = 0; iterator < tile_width; iterator++)
                        {
                            inaccessible_positions.push_back(sf::Vector2i(-1, iterator));
                        }
                        for (int iterator = 0; iterator < tile_width; iterator++)
                        {
                            inaccessible_positions.push_back(sf::Vector2i(iterator, -1));
                        }
                        for (int iterator = 0; iterator < tile_width; iterator++)
                        {
                            inaccessible_positions.push_back(sf::Vector2i(iterator, 20));
                        }
                        for (int iterator = 0; iterator < tile_width; iterator++)
                        {
                            inaccessible_positions.push_back(sf::Vector2i(20, iterator));
                        }
                    }
                }
            }
        }
        else {

        }
        




        std::vector<sf::FloatRect> other_hitboxes;
        for (int iterator=0; iterator < enemy_positions.size(); iterator++) {
            other_hitboxes.push_back(enemies_hitbox[iterator].getGlobalBounds());
        }
        for (int iterator = 0; iterator < other_hitboxes.size(); iterator++)
        {
            if (const std::optional intersection = player_sprite.getGlobalBounds().findIntersection(other_hitboxes[iterator]))
            {
                if (enemies_swinging[iterator] == true && player_alive==true) {
                    for (int iterator = health_bar_vector.size()-1; iterator >=0; iterator--)
                    {
                        if (health_bar_vector[iterator].getFillColor()==sf::Color::Red)
                        {
                            health_bar_vector[iterator].setFillColor(sf::Color::Black);
                            break;
                        }
                    }
                }
            }
        }
        




        sf::FloatRect player_hitbox = player_swing_hitbox.getGlobalBounds();
        for (int iterator = 0; iterator <enemy_positions.size(); iterator++) {
            if (const std::optional intersection = enemies[iterator].getGlobalBounds().findIntersection(player_hitbox))
            {
                if (enemies_alive[iterator] == false) {
                    continue;
                }
                if (player_swinging == true)
                {
                    enemies_health[iterator]--;
                    enemies_character_state[iterator] = Character_state::Damage;
                }
            }
        }





        int a = 0;
        for (int iterator = 0; iterator < potions_amount; iterator++) {
            int a = 0;
            if (player_sprite.getPosition() == potion_sprites[iterator].getPosition()) {
                int a = 0;
                potions_availability[iterator] = false;





                player_current_health = health_bar_rectangles;
                for (int iterator_2 = 0; iterator_2 < health_bar_vector.size(); iterator_2++) {
                    health_bar_vector[iterator_2].setFillColor(sf::Color::Red);
                }
            }
        }





        /*for (int iterator = 0; iterator < potions_positions.size(); iterator++) {
            if (player_sprite.getPosition() == potions_positions[iterator]) {
                //sf::Sprite tile_sprite(tile_texture_2, sf::IntRect({ 0,0 }, { tile_size, tile_size }));
                //tile_sprite.setPosition(potions_positions[iterator]);
                for (int iterator_2 = 0; iterator_2 < map_sprites.size(); iterator_2++) {
                    sf::Vector2f position = potions_positions[iterator];
                    if (map_sprites[iterator_2].getPosition() == position) {
                        map_sprites[iterator_2].setTexture(tile_texture_2);
                    }

                }
                potions_positions[iterator] = sf::Vector2f(-1000, -1000);
                for (int iterator_3 = health_bar_vector.size() - 1; iterator_3 >= 0; iterator_3--)
                {
                    if (health_bar_vector[iterator_3].getFillColor() == sf::Color::Red)
                    {
                        break;

                    }
                    else if (health_bar_vector[iterator_3].getFillColor() == sf::Color::Black) {
                        int a = 0;
                        health_bar_vector[iterator_3].setFillColor(sf::Color::Red);
                    }
                    else {

                    }
                }
            }
            break;
        }*/





        for (int iterator = 0; iterator < level_transition_positions.size(); iterator++) {
            sf::Vector2i position_in_tiles=sf::Vector2i(player_sprite.getPosition().x/tile_size,player_sprite.getPosition().y/tile_size);
            if (position_in_tiles == level_transition_positions[iterator]) {
                if (current_map == 0) {
                    int a = 0;
                    clear_map();
                    load_map("assets/levels/level_1.png", tile_texture, tile_texture_2, tile_texture_3, tile_texture_4, tile_texture_5);
                    create_enemies_positions(enemy_amount);
                    create_potions_positions(potions_amount, tile_texture_4);
                    reset_enemies();
                    reset_potions();
                    level_transition_positions.push_back(sf::Vector2i(19, 6));
                    level_transition_positions.push_back(sf::Vector2i(19, 7));
                    level_transition_positions.push_back(sf::Vector2i(19, 8));
                    level_transition_positions.push_back(sf::Vector2i(19, 9));
                    level_transition_positions.push_back(sf::Vector2i(19, 10));
                    level_transition_positions.push_back(sf::Vector2i(19, 11));
                    for (int iterator = 0; iterator < tile_width; iterator++)
                    {
                        inaccessible_positions.push_back(sf::Vector2i(-1, iterator));
                    }
                    for (int iterator = 0; iterator < tile_width; iterator++)
                    {
                        inaccessible_positions.push_back(sf::Vector2i(iterator, -1));
                    }
                    for (int iterator = 0; iterator < tile_width; iterator++)
                    {
                        inaccessible_positions.push_back(sf::Vector2i(iterator, 20));
                    }
                    for (int iterator = 0; iterator < tile_width; iterator++)
                    {
                        inaccessible_positions.push_back(sf::Vector2i(20, iterator));
                    }
                    current_map++;
                    player_sprite.setPosition(player_level_1_default_position);
                }
                else if (current_map == 1) {
                    clear_map();
                    load_map("assets/levels/level_2.png", tile_texture, tile_texture_2, tile_texture_3, tile_texture_4, tile_texture_5);
                    create_enemies_positions(enemy_amount);
                    create_potions_positions(potions_amount, tile_texture_4);
                    reset_enemies();
                    reset_potions();
                    level_transition_positions.push_back(sf::Vector2i(7,0));
                    level_transition_positions.push_back(sf::Vector2i(8,0));
                    level_transition_positions.push_back(sf::Vector2i(9,0));
                    level_transition_positions.push_back(sf::Vector2i(10,0));
                    level_transition_positions.push_back(sf::Vector2i(11,0));
                    for (int iterator = 0; iterator < tile_width; iterator++)
                    {
                        inaccessible_positions.push_back(sf::Vector2i(-1, iterator));
                    }
                    for (int iterator = 0; iterator < tile_width; iterator++)
                    {
                        inaccessible_positions.push_back(sf::Vector2i(iterator, -1));
                    }
                    for (int iterator = 0; iterator < tile_width; iterator++)
                    {
                        inaccessible_positions.push_back(sf::Vector2i(iterator, 20));
                    }
                    for (int iterator = 0; iterator < tile_width; iterator++)
                    {
                        inaccessible_positions.push_back(sf::Vector2i(20, iterator));
                    }
                    current_map++;
                    player_sprite.setPosition(player_level_2_default_position);
                }
                else {
                    clear_map();
                    load_map("assets/levels/level_game_over.png", tile_texture, tile_texture_2, tile_texture_3, tile_texture_4, tile_texture_5);
                    create_enemies_positions(enemy_amount);
                    create_potions_positions(potions_amount, tile_texture_4);
                    reset_enemies();
                    reset_potions();
                    level_transition_positions.push_back(sf::Vector2i(19, 6));
                    level_transition_positions.push_back(sf::Vector2i(19, 7));
                    level_transition_positions.push_back(sf::Vector2i(19, 8));
                    level_transition_positions.push_back(sf::Vector2i(19, 9));
                    level_transition_positions.push_back(sf::Vector2i(19, 10));
                    level_transition_positions.push_back(sf::Vector2i(19, 11));
                    for (int iterator = 0; iterator < tile_width; iterator++)
                    {
                        inaccessible_positions.push_back(sf::Vector2i(-1, iterator));
                    }
                    for (int iterator = 0; iterator < tile_width; iterator++)
                    {
                        inaccessible_positions.push_back(sf::Vector2i(iterator, -1));
                    }
                    for (int iterator = 0; iterator < tile_width; iterator++)
                    {
                        inaccessible_positions.push_back(sf::Vector2i(iterator, 20));
                    }
                    for (int iterator = 0; iterator < tile_width; iterator++)
                    {
                        inaccessible_positions.push_back(sf::Vector2i(20, iterator));
                    }
                    current_map++;
                    player_sprite.setPosition(player_level_game_over_default_position);
                }
                    /*map_data.clear();
                    map_sprites.clear();
                    map_tiles_position.clear();
                    //potions_positions.clear();
                    enemy_positions.clear();
                    player_sprite.setPosition(sf::Vector2f(1 * tile_size, 7 * tile_size));
                    //map_size = sf::Vector2i(0, 0);
                    sf::Image image_data;
                    image_data.loadFromFile("assets/level_2_20_tiles.png");
                    //map_size = sf::Vector2i(image_data.getSize());
                    for (int iterator = 0; iterator < tile_width; iterator++) {
                        for (int iterator_2 = 0; iterator_2 < tile_width; iterator_2++) {
                            sf::Color cell_color = image_data.getPixel(sf::Vector2u(iterator_2, iterator));
                            if (cell_color == sf::Color::White)
                            {
                                map_data.push_back(grass);
                                map_tiles_position.push_back(sf::Vector2f(iterator_2 * tile_size, iterator * tile_size));
                            }
                            else if (cell_color == sf::Color::Black)
                            {
                                map_data.push_back(plains_tile);
                                map_tiles_position.push_back(sf::Vector2f(iterator_2 * tile_size, iterator * tile_size));
                            }
                            else if (cell_color == sf::Color::Red)
                            {
                                map_data.push_back(plains_tile_2);
                                map_tiles_position.push_back(sf::Vector2f(iterator_2 * tile_size, iterator * tile_size));
                            }
                            else if (cell_color == sf::Color::Blue)
                            {
                                map_data.push_back(plains_tile_3);
                                map_tiles_position.push_back(sf::Vector2f(iterator_2 * tile_size, iterator * tile_size));
                            }
                            else if (cell_color == sf::Color(255, 255, 128))
                            {
                                map_data.push_back(plains_tile_4);
                                map_tiles_position.push_back(sf::Vector2f(iterator_2 * tile_size, iterator * tile_size));
                            }
                            else if (cell_color == sf::Color(128, 255, 128))
                            {
                                map_data.push_back(plains_tile_5);
                                map_tiles_position.push_back(sf::Vector2f(iterator_2 * tile_size, iterator * tile_size));
                            }
                            else if (cell_color == sf::Color(0, 255, 128))
                            {
                                map_data.push_back(plains_tile_6);
                                map_tiles_position.push_back(sf::Vector2f(iterator_2 * tile_size, iterator * tile_size));
                            }
                            else if (cell_color == sf::Color(128, 255, 255))
                            {
                                map_data.push_back(plains_tile_7);
                                map_tiles_position.push_back(sf::Vector2f(iterator_2 * tile_size, iterator * tile_size));
                            }
                            else if (cell_color == sf::Color(0, 128, 255))
                            {
                                map_data.push_back(plains_tile_8);
                                map_tiles_position.push_back(sf::Vector2f(iterator_2 * tile_size, iterator * tile_size));
                            }
                            else if (cell_color == sf::Color(255, 128, 192))
                            {
                                map_data.push_back(plains_tile_9);
                                map_tiles_position.push_back(sf::Vector2f(iterator_2 * tile_size, iterator * tile_size));
                            }
                            else if (cell_color == sf::Color(255, 128, 255))
                            {
                                map_data.push_back(plains_tile_10);
                                map_tiles_position.push_back(sf::Vector2f(iterator_2 * tile_size, iterator * tile_size));
                            }
                            else if (cell_color == sf::Color(255, 255, 0))
                            {
                                map_data.push_back(plains_tile_11);
                                map_tiles_position.push_back(sf::Vector2f(iterator_2 * tile_size, iterator * tile_size));
                            }
                            else if (cell_color == sf::Color(64, 0, 64))
                            {
                                map_data.push_back(plains_tile_12);
                                map_tiles_position.push_back(sf::Vector2f(iterator_2 * tile_size, iterator * tile_size));
                            }
                            else if (cell_color == sf::Color(128, 0, 255))
                            {
                                map_data.push_back(plains_tile_13);
                                map_tiles_position.push_back(sf::Vector2f(iterator_2 * tile_size, iterator * tile_size));
                            }
                            else if (cell_color == sf::Color(192, 192, 192))
                            {
                                map_data.push_back(objects_tile);
                                map_tiles_position.push_back(sf::Vector2f(iterator_2 * tile_size, iterator * tile_size));
                            }
                            else if (cell_color == sf::Color(64, 128, 128))
                            {
                                map_data.push_back(objects_tile_2);
                                map_tiles_position.push_back(sf::Vector2f(iterator_2 * tile_size, iterator * tile_size));
                            }
                            else if (cell_color == sf::Color(128, 128, 128))
                            {
                                map_data.push_back(objects_tile_3);
                                map_tiles_position.push_back(sf::Vector2f(iterator_2 * tile_size, iterator * tile_size));
                            }
                            else if (cell_color == sf::Color(128, 128, 64))
                            {
                                map_data.push_back(objects_tile_4);
                                map_tiles_position.push_back(sf::Vector2f(iterator_2 * tile_size, iterator * tile_size));
                            }
                            else if (cell_color == sf::Color(128, 128, 0))
                            {
                                map_data.push_back(objects_tile_5);
                                map_tiles_position.push_back(sf::Vector2f(iterator_2 * tile_size, iterator * tile_size));
                            }
                            else if (cell_color == sf::Color(64, 0, 128))
                            {
                                map_data.push_back(objects_tile_6);
                                map_tiles_position.push_back(sf::Vector2f(iterator_2 * tile_size, iterator * tile_size));
                            }
                            else if (cell_color == sf::Color(64, 0, 0))
                            {
                                map_data.push_back(objects_tile_7);
                                map_tiles_position.push_back(sf::Vector2f(iterator_2 * tile_size, iterator * tile_size));
                            }
                            else if (cell_color == sf::Color(0, 0, 64))
                            {
                                map_data.push_back(objects_tile_8);
                                map_tiles_position.push_back(sf::Vector2f(iterator_2 * tile_size, iterator * tile_size));
                            }
                            else if (cell_color == sf::Color(0, 0, 128))
                            {
                                map_data.push_back(objects_tile_9);
                                map_tiles_position.push_back(sf::Vector2f(iterator_2 * tile_size, iterator * tile_size));
                            }
                            else if (cell_color == sf::Color(0, 64, 64))
                            {
                                map_data.push_back(objects_tile_10);
                                map_tiles_position.push_back(sf::Vector2f(iterator_2 * tile_size, iterator * tile_size));
                            }
                            else if (cell_color == sf::Color(0, 64, 0))
                            {
                                map_data.push_back(objects_tile_11);
                                map_tiles_position.push_back(sf::Vector2f(iterator_2 * tile_size, iterator * tile_size));
                            }
                            else if (cell_color == sf::Color(128, 64, 0))
                            {
                                map_data.push_back(objects_tile_12);
                                map_tiles_position.push_back(sf::Vector2f(iterator_2 * tile_size, iterator * tile_size));
                            }
                            else if (cell_color == sf::Color(128, 0, 128))
                            {
                                enemy_positions.push_back(sf::Vector2f(iterator_2 * tile_size, iterator * tile_size));
                            }
                            else if (cell_color == sf::Color(255, 0, 128)) {
                                int a = 0;
                                level_transition_positions = sf::Vector2f(iterator_2 * tile_size, iterator * tile_size);
                                map_data.push_back(plains_tile_7);
                                map_tiles_position.push_back(sf::Vector2f(iterator_2 * tile_size, iterator * tile_size));
                            }
                            else
                            {

                            }

                        }
                    }
                    for (unsigned int iterator = 0; iterator < map_data.size(); iterator++) {
                        if (map_data[iterator] == plains_tile) {
                            sf::Sprite tile_sprite(tile_texture, map_tiles[0]);
                            tile_sprite.setPosition(map_tiles_position[iterator]);
                            map_sprites.push_back(tile_sprite);
                        }
                        else if (map_data[iterator] == plains_tile_2) {
                            sf::Sprite tile_sprite(tile_texture, map_tiles[1]);
                            tile_sprite.setPosition(map_tiles_position[iterator]);
                            map_sprites.push_back(tile_sprite);
                        }
                        else if (map_data[iterator] == plains_tile_3) {
                            sf::Sprite tile_sprite(tile_texture, map_tiles[2]);
                            tile_sprite.setPosition(map_tiles_position[iterator]);
                            map_sprites.push_back(tile_sprite);
                        }
                        else if (map_data[iterator] == plains_tile_4) {
                            sf::Sprite tile_sprite(tile_texture, map_tiles[3]);
                            tile_sprite.setPosition(map_tiles_position[iterator]);
                            map_sprites.push_back(tile_sprite);
                        }
                        else if (map_data[iterator] == plains_tile_5) {
                            sf::Sprite tile_sprite(tile_texture, map_tiles[4]);
                            tile_sprite.setPosition(map_tiles_position[iterator]);
                            map_sprites.push_back(tile_sprite);
                        }
                        else if (map_data[iterator] == plains_tile_6) {
                            sf::Sprite tile_sprite(tile_texture, map_tiles[5]);
                            tile_sprite.setPosition(map_tiles_position[iterator]);
                            map_sprites.push_back(tile_sprite);
                        }
                        else if (map_data[iterator] == plains_tile_7) {
                            sf::Sprite tile_sprite(tile_texture, map_tiles[6]);
                            tile_sprite.setPosition(map_tiles_position[iterator]);
                            map_sprites.push_back(tile_sprite);
                        }
                        else if (map_data[iterator] == plains_tile_8) {
                            sf::Sprite tile_sprite(tile_texture, map_tiles[7]);
                            tile_sprite.setPosition(map_tiles_position[iterator]);
                            map_sprites.push_back(tile_sprite);
                        }
                        else if (map_data[iterator] == plains_tile_9) {
                            sf::Sprite tile_sprite(tile_texture, map_tiles[8]);
                            tile_sprite.setPosition(map_tiles_position[iterator]);
                            map_sprites.push_back(tile_sprite);
                        }
                        else if (map_data[iterator] == plains_tile_10) {
                            sf::Sprite tile_sprite(tile_texture, map_tiles[9]);
                            tile_sprite.setPosition(map_tiles_position[iterator]);
                            map_sprites.push_back(tile_sprite);
                        }
                        else if (map_data[iterator] == plains_tile_11) {
                            sf::Sprite tile_sprite(tile_texture, map_tiles[10]);
                            tile_sprite.setPosition(map_tiles_position[iterator]);
                            map_sprites.push_back(tile_sprite);
                        }
                        else if (map_data[iterator] == plains_tile_12) {
                            sf::Sprite tile_sprite(tile_texture, map_tiles[11]);
                            tile_sprite.setPosition(map_tiles_position[iterator]);
                            map_sprites.push_back(tile_sprite);
                        }
                        else if (map_data[iterator] == plains_tile_13) {
                            sf::Sprite tile_sprite(tile_texture, map_tiles[12]);
                            tile_sprite.setPosition(map_tiles_position[iterator]);
                            map_sprites.push_back(tile_sprite);
                        }
                        else if (map_data[iterator] == objects_tile) {
                            sf::Sprite tile_sprite(tile_texture_3, map_tiles[13]);
                            tile_sprite.setPosition(map_tiles_position[iterator]);
                            map_sprites.push_back(tile_sprite);
                        }
                        else if (map_data[iterator] == objects_tile_2) {
                            sf::Sprite tile_sprite(tile_texture_3, map_tiles[14]);
                            tile_sprite.setPosition(map_tiles_position[iterator]);
                            map_sprites.push_back(tile_sprite);
                        }
                        else if (map_data[iterator] == objects_tile_3) {
                            sf::Sprite tile_sprite(tile_texture_3, map_tiles[15]);
                            tile_sprite.setPosition(map_tiles_position[iterator]);
                            map_sprites.push_back(tile_sprite);
                        }
                        else if (map_data[iterator] == objects_tile_4) {
                            sf::Sprite tile_sprite(tile_texture_3, map_tiles[16]);
                            tile_sprite.setPosition(map_tiles_position[iterator]);
                            map_sprites.push_back(tile_sprite);
                        }
                        else if (map_data[iterator] == objects_tile_5) {
                            sf::Sprite tile_sprite(tile_texture_3, map_tiles[17]);
                            tile_sprite.setPosition(map_tiles_position[iterator]);
                            map_sprites.push_back(tile_sprite);
                        }
                        else if (map_data[iterator] == objects_tile_6) {
                            sf::Sprite tile_sprite(tile_texture_3, map_tiles[18]);
                            tile_sprite.setPosition(map_tiles_position[iterator]);
                            map_sprites.push_back(tile_sprite);
                        }
                        else if (map_data[iterator] == objects_tile_7) {
                            sf::Sprite tile_sprite(tile_texture_3, map_tiles[19]);
                            tile_sprite.setPosition(map_tiles_position[iterator]);
                            map_sprites.push_back(tile_sprite);
                        }
                        else if (map_data[iterator] == objects_tile_8) {
                            sf::Sprite tile_sprite(tile_texture_3, map_tiles[20]);
                            tile_sprite.setPosition(map_tiles_position[iterator]);
                            map_sprites.push_back(tile_sprite);
                        }
                        else if (map_data[iterator] == objects_tile_9) {
                            sf::Sprite tile_sprite(tile_texture_3, map_tiles[21]);
                            tile_sprite.setPosition(map_tiles_position[iterator]);
                            map_sprites.push_back(tile_sprite);
                        }
                        else if (map_data[iterator] == objects_tile_10) {
                            sf::Sprite tile_sprite(tile_texture_3, map_tiles[22]);
                            tile_sprite.setPosition(map_tiles_position[iterator]);
                            map_sprites.push_back(tile_sprite);
                        }
                        else if (map_data[iterator] == objects_tile_11) {
                            sf::Sprite tile_sprite(tile_texture_3, map_tiles[23]);
                            tile_sprite.setPosition(map_tiles_position[iterator]);
                            map_sprites.push_back(tile_sprite);
                        }
                        else if (map_data[iterator] == objects_tile_12) {
                            sf::Sprite tile_sprite(tile_texture_3, map_tiles[24]);
                            tile_sprite.setPosition(map_tiles_position[iterator]);
                            map_sprites.push_back(tile_sprite);
                        }
                        else if (map_data[iterator] == grass) {
                            sf::Sprite tile_sprite(tile_texture_2, sf::IntRect({ 0,0 }, { tile_size, tile_size }));
                            tile_sprite.setPosition(map_tiles_position[iterator]);
                            map_sprites.push_back(tile_sprite);
                        }
                        else if (map_data[iterator] == tile_map_tile) {
                            sf::Sprite tile_sprite(tile_texture_4, map_tiles[25]);
                            tile_sprite.setPosition(map_tiles_position[iterator]);
                            map_sprites.push_back(tile_sprite);
                        }
                        else {

                        }

                    }
                    current_map += 1;
                    for (int iterator = 0; iterator < enemy_positions.size(); iterator++) {
                        enemy_player_nearbys[iterator] = false;
                        enemies_direction[iterator] = "left";
                        sf::Vector2f enemy_position = enemy_positions[iterator];
                        //sf::Vector2i a = sf::Vector2i(enemy_position.x / tile_size, enemy_position.y / tile_size);
                        enemies[iterator].setPosition(enemy_position);
                        enemies_health[iterator] = 2;
                        enemies_swinging[iterator] = false;
                        enemies_state[iterator] = true;
                        enemies_character_state[iterator] = Character_state::Idle;
                        enemies_idle_left_animation_timer[iterator] = 0;
                        enemies_idle_left_current_frame[iterator] = 0;
                        enemies_idle_right_animation_timer[iterator] = 0;
                        enemies_idle_right_current_frame[iterator] = 0;
                        enemies_idle_up_animation_timer[iterator] = 0;
                        enemies_idle_up_current_frame[iterator] = 0;
                        enemies_idle_down_animation_timer[iterator] = 0;
                        enemies_idle_down_current_frame[iterator] = 0;
                        enemies_move_down_animation_timer[iterator] = 0;
                        enemies_move_down_current_frame[iterator] = 0;
                        enemies_move_up_animation_timer[iterator] = 0;
                        enemies_move_up_current_frame[iterator] = 0;
                        enemies_move_left_animation_timer[iterator] = 0;
                        enemies_move_left_current_frame[iterator] = 0;
                        enemies_move_right_animation_timer[iterator] = 0;
                        enemies_move_right_current_frame[iterator] = 0;
                        enemies_attack_down_animation_timer[iterator] = 0;
                        enemies_attack_down_current_frame[iterator] = 0;
                        enemies_attack_up_animation_timer[iterator] = 0;
                        enemies_attack_up_current_frame[iterator] = 0;
                        enemies_attack_right_animation_timer[iterator] = 0;
                        enemies_attack_right_current_frame[iterator] = 0;
                        enemies_attack_left_animation_timer[iterator] = 0;
                        enemies_attack_left_current_frame[iterator] = 0;
                        enemies_death_animation_timer[iterator] = 0;
                        enemies_death_current_frame[iterator] = 0;
                        enemies_damage_right_animation_timer[iterator] = 0;
                        enemies_damage_right_current_frame[iterator] = 0;
                        enemies_damage_left_animation_timer[iterator] = 0;
                        enemies_damage_left_current_frame[iterator] = 0;
                        enemies_damage_up_animation_timer[iterator] = 0;
                        enemies_damage_up_current_frame[iterator] = 0;
                        enemies_damage_down_animation_timer[iterator] = 0;
                        enemies_damage_down_current_frame[iterator] = 0;





                        /*enemy_player_nearbys.push_back(enemy_player_nearby);
                        enemies_hitbox.push_back(enemy_swing_hitbox);
                        enemies.push_back(enemy);
                        enemies_direction.push_back(enemy_direction);
                        enemies_character_state.push_back(Character_state::Idle);
                        enemies_health.push_back(enemy_health);
                        enemies_swinging.push_back(enemy_swinging);
                        enemies_state.push_back(enemy_state);
                        enemies_cooldown_between_moves_timer.push_back(0.0f);
                        enemies_swing_duration_clock.push_back(enemy_swing_duration_clock);
                        enemies_movement_cooldown_clock.push_back(enemy_movement_cooldown_clock);





                        enemies_idle_left_animation_timer.push_back(0);
                        enemies_idle_right_animation_timer.push_back(0);
                        enemies_idle_down_animation_timer.push_back(0);
                        enemies_idle_up_animation_timer.push_back(0);
                        enemies_idle_left_current_frame.push_back(0);
                        enemies_idle_right_current_frame.push_back(0);
                        enemies_idle_up_current_frame.push_back(0);
                        enemies_idle_down_current_frame.push_back(0);





                        enemies_move_right_animation_timer.push_back(0);
                        enemies_move_left_animation_timer.push_back(0);
                        enemies_move_down_animation_timer.push_back(0);
                        enemies_move_up_animation_timer.push_back(0);
                        enemies_move_left_current_frame.push_back(0);
                        enemies_move_right_current_frame.push_back(0);
                        enemies_move_up_current_frame.push_back(0);
                        enemies_move_down_current_frame.push_back(0);





                        enemies_attack_right_animation_timer.push_back(0);
                        enemies_attack_left_animation_timer.push_back(0);
                        enemies_attack_down_animation_timer.push_back(0);
                        enemies_attack_up_animation_timer.push_back(0);
                        enemies_attack_left_current_frame.push_back(0);
                        enemies_attack_right_current_frame.push_back(0);
                        enemies_attack_up_current_frame.push_back(0);
                        enemies_attack_down_current_frame.push_back(0);





                        enemies_damage_right_animation_timer.push_back(0);
                        enemies_damage_left_animation_timer.push_back(0);
                        enemies_damage_down_animation_timer.push_back(0);
                        enemies_damage_up_animation_timer.push_back(0);
                        enemies_damage_left_current_frame.push_back(0);
                        enemies_damage_right_current_frame.push_back(0);
                        enemies_damage_up_current_frame.push_back(0);
                        enemies_damage_down_current_frame.push_back(0);





                        enemies_death_animation_timer.push_back(0);
                        enemies_death_current_frame.push_back(0);*/
            }
        }





        if (player_current_health <= 0) {
            int a = 0;
            if (player_alive == true) {
                player_alive = false;
                player_state = Character_state::Death;
                press_enter_to_restart_text.setPosition(sf::Vector2f(camera_view.getCenter()-(sf::Vector2f(57,0))));
            }

        }





        for (int iterator = 0; iterator < enemy_positions.size(); iterator++) {
            if (enemies_alive[iterator] ==false) {
                continue;
            }
            if (enemies_health[iterator] <= 0) {
                int a = 0;
                enemies_alive[iterator] = false;
                enemies_character_state[iterator] = Character_state::Death;




                for (int iterator = 0; iterator < xp_bar_vector.size(); iterator++)
                {
                    if (xp_bar_vector[iterator].getFillColor() == sf::Color(192, 192, 192))
                    {
                        xp_bar_vector[iterator].setFillColor(sf::Color::Green);
                        int a = xp_bar_vector.size() - 1;
                        break;
                    }
                    else if (xp_bar_vector[iterator].getFillColor() == sf::Color::Green && iterator == xp_bar_vector.size() - 1) {
                        player_current_level += 1;
                        update_level_text = true;
                        for (int iterator_2 = 0; iterator_2 < xp_bar_vector.size(); iterator_2++) {
                            xp_bar_vector[iterator_2].setFillColor(sf::Color(192, 192, 192));

                        }
                        player_current_health = health_bar_rectangles;
                        for (int iterator_3 = 0; iterator_3 < health_bar_vector.size(); iterator_3++) {
                            health_bar_vector[iterator_3].setFillColor(sf::Color::Red);
                        }
                        break;

                    }
                    else if (xp_bar_vector[iterator].getFillColor() == sf::Color::Green) {
                        continue;
                    }
                    else {
                        int a = 0;
                    }
                }
            }
        }
        //





        //Draw
        window.clear();
        scene.clear(sf::Color(80,155,102));
        scene.setView(main_view);
        if (game_menu) {
            scene.draw(shape);
            window.draw(press_enter_to_continue_text);
        }
        else
        {
            scene.setView(camera_view);





            //for (int iterator = 0; iterator < map.size(); iterator++) {
                //window.draw(map[iterator]);
            //}
            for (int iterator = 0; iterator < map_sprites.size(); iterator++) {
                scene.draw(map_sprites[iterator]);
            }
            for (int iterator = 0; iterator < potion_sprites.size(); iterator++) {
                if (potions_availability[iterator] == true) {
                    scene.draw(potion_sprites[iterator]);
                }
            }





            scene.draw(player_sprite);
            for (int iterator = 0; iterator < enemy_positions.size(); iterator++) {
                scene.draw(enemies[iterator]);
            }
            if (player_swinging == true) {
                //scene.draw(player_swing_hitbox);
            }
            if (player_alive == false) {
                scene.draw(press_enter_to_restart_text);
            }
            //window.draw(player_swing_hitbox);
            //for (int iterator; iterator < enemy_positions.size(); iterator++) {
            //    if (enemies_swinging[iterator] == true) {
            //        scene.draw(enemies_hitbox[iterator]);
            //    }
            //}
            //window.draw(enemy_swing_hitbox);
            //window.draw(health_bar_background);
            for (int iterator = 0; iterator < health_bar_vector.size(); iterator++)
            {
                window.draw(health_bar_vector[iterator]);
            }
            for (int iterator = 0; iterator < xp_bar_vector.size(); iterator++)
            {
                window.draw(xp_bar_vector[iterator]);
            }
            window.draw(health_bar_text);
            window.draw(xp_bar_text);
            window.draw(player_current_level_text);
        }
        const sf::Texture& scene_texture = scene.getTexture();
        sf::Sprite scene_sprite(scene_texture);
        window.draw(scene_sprite);
        scene.display();
        window.display();
        //
    }
}