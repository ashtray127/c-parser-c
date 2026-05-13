#pragma once

#include <cstddef>
#include <cstdlib>

#include <optional>

#define DYNARENA_LEN_PER_SECTOR 100

/* A generic arena, used for things like token storage. 
    Will store on heap, and use a linked list to reduce memory fragmentation.  */
template <typename T>
struct DynamicArena {
    std::size_t len;
    std::optional<DynamicArena*> next;
    T *data;
};



template <typename T>
DynamicArena<T> *new_arena() {
    void *new_block = malloc(sizeof(DynamicArena<T>) + (DYNARENA_LEN_PER_SECTOR * sizeof(T)));

    DynamicArena<T> *arena = (DynamicArena<T>*)new_block;
    arena->data = (T*)(arena + 1);

    arena->len = 0;
    arena->next = nullptr;
    return arena;
}

template <typename T>
std::size_t arena_len(DynamicArena<T> *arena) {
    if (arena->len == DYNARENA_LEN_PER_SECTOR && arena->next.has_value())
        return arena->len + arena_len(arena->next.value());
    return arena->len;
}

template <typename T>
void arena_push(DynamicArena<T> *arena, T value) {
    if (arena->len == DYNARENA_LEN_PER_SECTOR) {
        DynamicArena<T> *next_sector = new_arena<T>();
        arena->next = next_sector;
        arena = next_sector;
    }

    arena->data[arena->len] = value;
    arena->len++;
}

template <typename T>
std::optional<T> arena_get(DynamicArena<T> *arena, std::size_t i) {
    if (i > arena->len) {
        if (arena->len != DYNARENA_LEN_PER_SECTOR)
            return {};
        if (!arena->next.has_value())
            return {};

        return arena_get(arena->next.value(), i - DYNARENA_LEN_PER_SECTOR);
    }

    return arena->data[i];
}