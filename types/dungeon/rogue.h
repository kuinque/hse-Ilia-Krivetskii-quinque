#pragma once

#include "dungeon.h"

#include <cstddef>
#include <iostream>
#include <list>
#include <map>
#include <stdexcept>
#include <vector>

static std::vector<std::string> keys;
static std::list<Door*> unopened_doors;
static std::map<Room*, bool> in_path;

Room* Dfs(Room* room) {
    if (in_path[room]) {
        return nullptr;
    }
    if (room->IsFinal()) {
        return room;
    }
    in_path[room] = true;
    for (size_t i = 0; i < room->NumKeys(); ++i) {
        std::string key = room->GetKey(i);
        bool all_closed = false;
        while (!all_closed) {
            all_closed = true;
            for (auto it = unopened_doors.begin(); it != unopened_doors.end();) {
                if ((*it)->TryOpen(key)) {
                    auto tmp = (*it)->GoThrough();
                    it = unopened_doors.erase(it);
                    tmp = Dfs(tmp);
                    if (tmp) {
                        return tmp;
                    }
                    all_closed = false;
                    break;
                }
                ++it;
            }
        }
        keys.push_back(std::move(key));
    }

    for (size_t i = 0; i < room->NumDoors(); ++i) {
        Door* door = room->GetDoor(i);
        if (door->IsOpen()) {
            auto tmp = Dfs(door->GoThrough());
            if (tmp) {
                return tmp;
            }
            continue;
        }

        for (std::string& key : keys) {
            if (door->TryOpen(key)) {
                auto tmp = Dfs(door->GoThrough());
                if (tmp) {
                    return tmp;
                }
                continue;
            }
            unopened_doors.push_back(door);
        }
    }
    return nullptr;
}

Room* FindFinalRoom(Room* starting_room) {
    Room* ex = Dfs(starting_room);
    keys.clear();
    unopened_doors.clear();
    in_path.clear();
    return ex;
}
