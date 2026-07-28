#pragma once

// The screens the game can be in. Kept as a simple enum switched on
// inside Game rather than a full State-pattern class hierarchy.
enum class GameState
{
    Menu,
    Settings,
    Playing,
    GameOver
};
