//
// Created by Naama Nigri on 20/01/2025.
//

#ifndef MONSTER_H
#define MONSTER_H
#include "Entity.h"
#include "Fighter.h"
#include "Player.h"
#include "Sorcerer.h"

// base class for all monster types.

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
class Monster : public Entity {

    public:
    // constructor initializes the monster name, max life, and damage.
    Monster(const std::string& name, const int max_life, const int damage_amount): Entity(name, max_life, damage_amount){};

    static std::string get_type() {return "monster"
                                         "";}
    //function to reduce monster life by player attack. implemented by derived classes.
    Monster& operator-=(Sorcerer& player);
    Monster& operator-=(Player& player);
    // pure virtual function to calculate how much damage the player deals. implemented by derived classes.
    virtual int calculateDamageTo(Player& player) const = 0;
};

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// represents a Dragon, a specific type of monster.
// Dragon has special interactions with different player types.

class Dragon : public Monster {

    public:

    // constructor initializes the dragon name, max life, and damage.
    Dragon(const std::string& name, const int max_life, const int damage_amount): Monster(name, max_life, damage_amount){};

    static std::string get_type() {return "dragon";}

    //function to calculate how much damage the dragon deals.
    int calculateDamageTo(Player& player) const ;

};

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// represents a goblin, a specific type of monster.
// goblin has special interactions with different player types.

class  Goblin : public Monster {

    public:

    // constructor initializes the goblin name, max life, and damage.
    Goblin(const std::string& name, const int max_life, const int damage_amount): Monster(name, max_life, damage_amount){};

    static std::string get_type() {return "goblin";}

    //function to calculate how much damage the goblin deals.
    int calculateDamageTo(Player& player) const;



};

#endif //MONSTER_H
