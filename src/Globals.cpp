#include "Globals.hpp"

#include "Runtime.hpp"
#include "Sequencer.hpp"

double g_timer = 0.0;
bool g_redrawRequested = false;

Scene* g_scene = nullptr;
IPlatform* g_platform = nullptr;