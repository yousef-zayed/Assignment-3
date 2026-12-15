#pragma once

#include "gamesession.h"
#include <memory>

// gameIndex: 0..11 in the order of gameCombo. modeIndex: 0 = HvH, 1 = HvRandom, 2 = HvAI.
std::unique_ptr<GameSession> createGame(int gameIndex, int modeIndex);