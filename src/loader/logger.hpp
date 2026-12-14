#ifndef __LOADER_LOGGER_HPP__
#define __LOADER_LOGGER_HPP__

#include <cstdarg>
#include "htmodloader/htconfig.h"
#include "utils/types.hpp"

#ifdef HTML_ENABLE_LOGGER

#  define LOG(format, ...)    HTiLogA(format, ##__VA_ARGS__)
#  define LOGI(format, ...)   HTiLogA("[INFO] " format, ##__VA_ARGS__)
#  define LOGW(format, ...)   HTiLogA("[WARN] " format, ##__VA_ARGS__)
#  define LOGE(format, ...)   HTiLogA("[ERR ] " format, ##__VA_ARGS__)
#  define LOGEF(format, ...)  HTiLogA("[ERR ][FATAL] " format, ##__VA_ARGS__)

#  define WLOG(format, ...)   HTiLogW(format, ##__VA_ARGS__)
#  define WLOGI(format, ...)  HTiLogW(L"[INFO] " format, ##__VA_ARGS__)
#  define WLOGW(format, ...)  HTiLogW(L"[WARN] " format, ##__VA_ARGS__)
#  define WLOGE(format, ...)  HTiLogW(L"[ERR ] " format, ##__VA_ARGS__)
#  define WLOGEF(format, ...) HTiLogW(L"[ERR ][FATAL] " format, ##__VA_ARGS__)

#else

#  define LOG(format, ...)    (void)(format, ##__VA_ARGS__)
#  define LOGI(format, ...)   (void)(format, ##__VA_ARGS__)
#  define LOGW(format, ...)   (void)(format, ##__VA_ARGS__)
#  define LOGE(format, ...)   (void)(format, ##__VA_ARGS__)
#  define LOGEF(format, ...)  (void)(format, ##__VA_ARGS__)

#  define WLOG(format, ...)   (void)(format, ##__VA_ARGS__)
#  define WLOGI(format, ...)  (void)(format, ##__VA_ARGS__)
#  define WLOGW(format, ...)  (void)(format, ##__VA_ARGS__)
#  define WLOGE(format, ...)  (void)(format, ##__VA_ARGS__)
#  define WLOGEF(format, ...) (void)(format, ##__VA_ARGS__)

#endif

// Initialize the logger.
// 
// Must be called EXACTLY ONCE when the dll is attached.
void HTiInitLogger(cwstring fileName);

void HTiLogA(cstring format, ...);
void HTiLogW(cwstring format, ...);

void HTiLogvA(cstring format, va_list va);
void HTiLogvW(cwstring format, va_list va);

#endif
