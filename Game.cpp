//
// Created by Naama Nigri on 20/01/2025.
//

#include "Game.h"
#include "Player.h"
#include "Monster.h"
#include <fstream>
#include <iostream>

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
Game::Game() {
    try {this->First_room = std::make_shared<Room>("start", 0, nullptr);}
    catch(std::bad_alloc&) {throw std::bad_alloc();}

}
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void Game::Read_conf_file(const std::string& conf_file) const {

    std::ifstream file(conf_file);

    if (!file.is_open()) {return;} //exit if the file did not open


    std::string line;

    //------------------------------------------------------------------------------------------------------------------
    while (getline(file, line)) { //start the file read

        //init variables
        std::string room;
        int fire = 0;
        std::string type = "N";
        int monster_life = 0;
        int monster_damage = 0;


        int index = 0;
        std::string current_word;


        for (size_t i = 0; i < line.size(); ++i) {
            char letter = line[i];
            //separate the line and insert to the right var

            if (letter == ' ') {
                switch (index) {
                    case 0: room = current_word; break;
                    case 1: fire = std::stoi(current_word); break;
                    case 2:  break;
                    case 3: monster_life = std::stoi(current_word); break;
                    default: break;
                }
                current_word = "";
                index += 1;
            }

            else if (letter >= '0' && letter <= '9') {
                current_word += letter;
            }
            else if (letter >= 'A' && letter <= 'Z') {
                if (letter == 'N') {
                    break;
                }
                type = letter;

            }
        }

        std::shared_ptr<Monster> monster = nullptr;



        if (type == "D") {
            monster_damage = std::stoi(current_word);
            monster = std::make_shared<Dragon>("Dragon", monster_life, monster_damage);
        }
        else if (type == "G") {
            monster_damage = std::stoi(current_word);
            monster = std::make_shared<Goblin>("Goblin", monster_life, monster_damage);
        }

        std::shared_ptr<Room> new_room_to_add = nullptr;
        //create new room
        try {
            new_room_to_add = std::make_shared<Room>(room, fire, monster);
        }
        catch (const std::bad_alloc&) {
            throw std::bad_alloc();
        }
            add_new_room_to_game(new_room_to_add);//add room to game

    }
    file.close();
}
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void Game::add_new_room_to_game(std::shared_ptr<Room>& room) const {
    const int number_of_digits = static_cast<int>(room->get_id().length());

    std::shared_ptr<Room> current_room = this->First_room;

    for (int i = 0; i < number_of_digits; i++) { //go over every room until we get to the last one

        if (i == number_of_digits - 1) {
            //adds the rom to the room array of the last room
            current_room->add_room_to_connected_rooms(room);
            return;

        }

        std::string::size_type index = static_cast<std::string::size_type>(i);
        int next_index = (room->get_id()[index] - '0');

        if (next_index >= current_room->get_connected_rooms_array_size() || !current_room->operator[](next_index)) {
            throw std::runtime_error("Invalid Room");
            }
        //go to the next room
        current_room = current_room->operator[](next_index);

    }

}
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
bool Game::fight(Player& player, Monster& monster){
        //------------------------------------------------------------------------------------------------------------------------------------------------------
        //first print fight
        const std::string desc = (player > monster) ? "smaller" : (player < monster) ? "larger" : "equally sized";
        std::string name = monster.get_name();
        if (name == "Dragon") {name = "dragon";}
        if (name == "Goblin") {name = "goblin";}
        std::cout << "You encounter a " << desc << " "<< name << std::endl;
        std::cout << monster << std::endl;

        //------------------------------------------------------------------------------------------------------------------------------------------------------
        //start fight while loop
        while (monster.get_current_life() > 0 && player.get_current_life() > 0) {

            const bool is_player_won = player_attack(player, monster, name);
            if (is_player_won) {return true;}

            //------------------------------------------------------------------------------------------------------------------------------------------------------
            const bool is_monster_won = monster_attack(player, monster, name);
            if (is_monster_won) {return false;}
            //------------------------------------------------------------------------------------------------------------------------------------------------------
            ++player;

        }
        return false;
    }

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
bool Game::monster_attack(Player& player, Monster& monster, const std::string& name) {

    const int damage = monster.calculateDamageTo(player);

    player -= monster; //player gets hit second

    //print details
    std::cout << "The " << name << " deals "<< damage << " damage to you and leaves you with " << player.get_current_life() << " health" << std::endl;

    //check if the player wins or loses
    if (player.get_current_life() == 0) {
        std::cout << "You lost to the dungeon" << std::endl;
        return true;
    }
    return false;

}
bool Game::player_attack(Player& player, Monster& monster, const std::string& name) {
    const int damage = player.get_damage_amount();
    monster -= player; //monster get hit first

    //print details
    std::cout << "You deal " << damage << " damage to the " << name <<" and leave it with " << monster.get_current_life() << " health" << std::endl;

    //check if the player wins or loses
    if (monster.get_current_life() == 0) {
        std::cout << "You defeat the " << name <<" and go on with your journey" << std::endl;
        return true;
    }
    return false;
}

