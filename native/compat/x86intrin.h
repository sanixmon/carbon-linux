#pragma once
#if defined(__x86_64__) || defined(__i386__) || defined(_M_X64) || defined(_M_IX86)
#include_next <x86intrin.h>
#endif
// Android on ARM: the SDK's runtime/cpu/dispatch.cpp includes this on every host that is not Windows; it uses none
// of it there (the game's timer runs on std::chrono)
