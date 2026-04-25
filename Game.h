//
// Created by Naama Nigri on 20/01/2025.
//

#ifndef GAME_H
#define GAME_H
#include "Room.h"


class Game {

    private:
    std::shared_ptr<Room> First_room;

    void add_new_room_to_game(std::shared_ptr<Room>& room) const;
    //adds a new room to the game based on its unique room ID.
    //get
    //a pointer to the room to add
    //this function assumes valid input and updates the room structure.


public:

    Game();
    //initializes the game by creating the first room ("start").

    ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////


    ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

    void Read_conf_file(const std::string& conf_file) const;
    //reads the configuration file to build the dungeon structure.
    //get
    //a path to the configuration file

    ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

    std::shared_ptr<Room> Get_first_room() const {return First_room;}; //return the pointer to the first room of the game

    ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    static bool fight(Player& player, Monster& monster);
    //conduct a fight between the player and a monster.
    //gets
    //reference to the player entity.
    //reference to the monster entity.
    // return true if the player wins the fight. false if the player loses.

    ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////


    static bool monster_attack(Player& player, Monster& monster, const std::string& name);
    // simulates a monster attack on the player.
    // gets
    //reference to the player entity being attacked.
    //reference to the attacking monster entity.
    //name of the monster performing the attack.
    // returns
    // true if the player survives the attack, false otherwise.

    static bool player_attack(Player& player, Monster& monster, const std::string& name);
    // simulates a player attack on the monster.
    // gets
    //reference to the monster entity being attacked.
    //reference to the attacking player entity.
    //name of the player performing the attack.
    // returns
    // true if the player won the attack, false otherwise.
};
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////



#endif //GAME_H
