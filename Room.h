//
// Created by Naama Nigri on 20/01/2025.
//

#ifndef ROOM_H
#define ROOM_H
#include <string>
#include <memory>
#include "Monster.h"
#include <vector>


class Room {

    private:
    std::string Room_id;
    int Fire;
    std::shared_ptr<Monster> Monster_ptr;
    std::vector< std::shared_ptr<Room> > connected_rooms;  //array of pointers to connected rooms

    public:
    Room(const std::string& room_id, int fire, std::shared_ptr<Monster> monster);
    //constructor (init a room)
        //gets
        //room name (string)
        //fire in the room (0 if no fire)
        //ptr to monster in the room
        //ptr to a connected rooms array

    ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////


    ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    void add_room_to_connected_rooms(std::shared_ptr<Room> room);
    //adds a connected room to the current room
        //gets
        //a pointer to the room to connect

    ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    std::string get_id() const;                 //gets room number
    int get_fire() const;                       //gets fire healing points
    int get_monster_life() const;               //gets monster life points
    int get_monster_damage() const;             //gets monster damage points
    int get_connected_rooms_array_size() const; //gets number of connected rooms
    std::shared_ptr<Monster> get_Monster();

    ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    std::shared_ptr<Room> operator[](int index) const; //(read-only version)
    //[] accesses a connected room by index
    //gets
        //index: index of the connected room.
        //returns: pointer to the room at the specified index
        //(nullptr if index is invalid)

    ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

};



#endif //ROOM_H
