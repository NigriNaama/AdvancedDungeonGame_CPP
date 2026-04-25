#include <iostream>

#include "Game.h"
#include "Monster.h"
#include "Player.h"
#include "Fighter.h"
#include "Sorcerer.h"

// TIP To <b>Run</b> code, press <shortcut actionId="Run"/> or
// click the <icon src="AllIcons.Actions.Execute"/> icon in the gutter.
int main(const int argc, char* argv[]) {

    std::string player_type;
    int player_life = 0;
    int player_damage = 0;

    Game game;
    try{game= Game();}
    catch(std::bad_alloc&) {
        std::cout << "Problem Memory" << std::endl;
        return 1;
    }


    try {
        if (argc < 4) {
            std::cout << "Need 4 arguments" << std::endl;
            return 1;
        }//check if nuber of argument is valid

        //init variables
        player_type = argv[1];
        player_life = std::stoi(argv[2]);
        player_damage = std::stoi(argv[3]);
        const std::string file = argv[4];

        if (player_life < 0 || player_damage < 0) {
            throw std::invalid_argument("Invalid player life or damage");
        }


        game.Read_conf_file(file);
    }
    catch (std::bad_alloc&) {
        std::cout << "Problem Memory" << std::endl;
        return 1;
    }
    catch (std::runtime_error&) {
        std::cout << "Invalid Room" << std::endl;
        return 1;
    }
    catch (const std::invalid_argument&) {
        std::cout << "Invalid Value" << std::endl;
        return 1;
    }

    //------------------------------------------------------------------------------------------------------------------------------------------------------
    std::shared_ptr<Player> player = nullptr;

    if (player_type == "F") {
        player = std::make_shared<Fighter>("Fighter", player_life, player_damage);
    }
    else if (player_type == "S") {
        player = std::make_shared<Sorcerer>("Sorcerer", player_life, player_damage);
    }
    else {
        std::cout << "Invalid Player" << std::endl;
        return 1;
    }
    //------------------------------------------------------------------------------------------------------------------------------------------------------

    //------------------------------------------------------------------------------------------------------------------------------------------------------
    std::shared_ptr<Room> current_room = game.Get_first_room();
    bool run = true;

    //start the while loop (main game)
    while (current_room) {
        std::cout << *player << std::endl;

        //if there is a fire, add points
        if (current_room->get_fire() > 0) {
            std::cout << "You sit by the campfire and heal " <<current_room->get_fire() << " health" << std::endl;
            (*player) += current_room->get_fire();
            ++(*player);
        }

        //------------------------------------------------------------------------------------------------------------------------------------------------------
        //if there is a monster create monster
        if (current_room->get_Monster() !=nullptr) {

            std::shared_ptr<Monster> monster = current_room->get_Monster();
            //start fight
            const bool is_player_the_winner = Game::fight((*player), *monster);

            if (!is_player_the_winner) { //player lost
                return 0;
            }

        }

        //------------------------------------------------------------------------------------------------------------------------------------------------------
        //initial print
        if (run) {std::cout << "You arrive to an empty room" << std::endl; run = false;}
        //------------------------------------------------------------------------------------------------------------------------------------------------------

        //chose witch room we would like to enter

        if (current_room->get_connected_rooms_array_size() == 0) { //there are no rooms
            std::cout << "The room continues and opens up to the outside. You won against the dungeon" << std::endl;
            return 0;
        }
        if (current_room->get_connected_rooms_array_size() == 1) { //only one room
            std::cout << "You see a single corridor ahead of you labeled 0" << std::endl;
        }
        else { //we have a choice
            std::cout << "You see corridors labeled from 0 to "<< current_room->get_connected_rooms_array_size() - 1 << ". Which one will you choose?" << std::endl;
        }
        ++(*player);
        //------------------------------------------------------------------------------------------------------------------------------------------------------
        //chose a room to enter
        int choice = -1;
        try {
            std::cin >> choice;
            if (choice < 0 || choice >= current_room->get_connected_rooms_array_size()){
                throw std::invalid_argument("Invalid choice");
            }
        }
        catch (std::invalid_argument&) {
            std::cout << "Invalid Value" << std::endl;
            return 1;
        }

        //------------------------------------------------------------------------------------------------------------------------------------------------------
        //init the next room by user choice

        current_room = current_room->operator[](choice);

    }
    return 0;
}
