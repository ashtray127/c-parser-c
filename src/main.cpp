
#include "lib/types/dynarena.hpp"

#include <iostream>

int main() {

    DynamicArena<int> *arena = new_arena<int>();

    arena_push(arena, 5);
    arena_push(arena, 10);
    arena_push(arena, 15);

    std::cout << *arena_get(arena, 0) << "\n";
    std::cout << *arena_get(arena, 1) << "\n";
    std::cout << *arena_get(arena, 2) << "\n";
    std::cout << arena_len(arena) << "\n";

}