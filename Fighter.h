//
// Created by Naama Nigri on 19/01/2025.
//

#ifndef FIGHTER_H
#define FIGHTER_H
#include <ostream>
#include "Player.h"


//represents a Fighter, a specific type of player.

class Fighter : public Player {

    public:
    // constructor initializes the fighter name, max life, and damage. special ability starts as active.
    Fighter(const std::string& name, const int max_life, const int damage_amount): Player(name, max_life, damage_amount) {};

    //reduces the fighter life based on the monster damage.
    Fighter& operator-=(Monster& monster) ;

    static std::string get_type() {return "fighter";}

    //updates the fighter counter, and control the special ability
    void operator++() ;

    //calculates how much damage the fighter deals.

    int calculateDamageFrom(const Dragon& dragon) const;
    int calculateDamageFrom(const Goblin& goblin) const;

    int attack();
};



#endif //FIGHTER_H
