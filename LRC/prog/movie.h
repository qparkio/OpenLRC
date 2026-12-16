// ============================================================================
// LRC Engine - Fullscreen Video & Cutscene Player Subsystem
// Original File: LRC\prog\movie.h
// Virtual Address Range: 0x00438DA1 - 0x0043948D
// ============================================================================

#pragma once

#ifndef NOMINMAX
#define NOMINMAX
#endif

#include <windows.h>
#include <cstdint>
#include <string>

// ----------------------------------------------------------------------------
// Cutscene & Video Playback API
// ----------------------------------------------------------------------------

// Plays full-screen video with synchronized audio (VA: 0x00438DA4)
bool playMovie(const char* movieName, bool canSkip = true);

bool movie_init();
void movie_close();
bool movie_is_playing();
void movie_stop();
