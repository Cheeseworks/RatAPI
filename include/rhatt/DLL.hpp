#pragma once

#include <Geode/platform/platform.hpp>

#ifdef GEODE_IS_WINDOWS
#ifdef RatLib_EXPORTS
#define CW_API_DLL __declspec(dllexport)
#else
#define CW_API_DLL __declspec(dllimport)
#endif
#else
#ifdef RatLib_EXPORTS
#define CW_API_DLL __attribute__((visibility("default")))
#else
#define CW_API_DLL
#endif
#endif