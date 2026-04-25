//
// Created by Naama Nigri on 19/01/2025.
//

#ifndef ENTITY_H
#define ENTITY_H
#include <ostream>


//this class represents the characters in the game (player / monster)
//each entity has a name, max life, damage amount and current life

class Entity {

    protected:
    std::string Name;       //the name of the entity
    int Max_life;           // the max life points of the entity
    int Current_life;       // the current life the entity has
    int Damage_amount;      //the damage amount the entity can make

    public:


    Entity(const std::string& name, int max_life = 0, int damage_amount = 0);
    //constructor (init an entity)
    //gets
    //entity name
    //max life (default = 0)
    //damage amount (default = 0)
    //current life (default = max life)


    Entity(const Entity &other);
    //copy constructor (create a copy of another entity)

    static std::string get_type() {return "entity";}

    std::string get_name() const;       // Gets the name of the entity
    int get_max_life() const;           // Gets the maximum life of the entity
    int get_current_life() const;       // Gets the current life of the entity
    virtual int get_damage_amount() const;      // Gets the damage amount of the entity


    Entity& operator+=(int number);
    // += adds a number to the entity current life.
    //does not pass Max_life number.
    //get
    //number to add.
    //returns: reference to the updated entity.

    virtual Entity& operator-=(int number);
    //-= decreases the entity damage amount by a number.
    //if the result is less than 0, Damage_amount is set to 0.
    //get
    //number to subtract.
    //returns: reference to the updated entity.

    virtual Entity& operator-=(const Entity& other);
    //-= decreases the entity's current life based on another entity's damage.
    //get
    //another entity inflicting damage.
    //if Current_life goes below 0, it is set to 0.
    //returns: reference to the updated entity.


    bool operator==(const Entity& other) const;     // equality operator
    bool operator>(const Entity& other) const;      // greater-than operator
    bool operator<(const Entity& other) const;      // less-than operator

    friend std::ostream& operator<<(std::ostream& os, const Entity& other);
    // prints the entity in the format
    // <name> (<current life>/<max life>) - <damage>

};



#endif //ENTITY_H
