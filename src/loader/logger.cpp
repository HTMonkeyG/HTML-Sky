#include <windows.h>
#include <stdio.h>
#include <stdarg.h>
#include "utils/types.hpp"
#include "loader/logger.hpp"

static FILE *g_LogFile = nullptr;

void HTiInitLogger(
  cwstring fileName
) {
  if (!fileName)
    return;

  g_LogFile = _wfreopen(fileName, L"w+t", stdout);
  setvbuf(stdout, nullptr, _IONBF, 2);
}

void HTiLogA(cstring format, ...) {
#ifdef HTML_ENABLE_LOGGER
  SYSTEMTIME time = {0};
  va_list arg;

  va_start(arg, format);
  GetLocalTime(&time);
  printf(
    "[%04d-%02d-%02d %02d:%02d:%02d.%03d]",
    time.wYear,
    time.wMonth,
    time.wDay,
    time.wHour,
    time.wMinute,
    time.wSecond,
    time.wMilliseconds
  );
  vprintf(format, arg);
  va_end(arg);
#else
  (void)format;
#endif
}

void HTiLogW(cwstring format, ...) {
#ifdef HTML_ENABLE_LOGGER
  SYSTEMTIME time = {0};
  va_list arg;

  va_start(arg, format);
  GetLocalTime(&time);
  wprintf(
    L"[%04d-%02d-%02d %02d:%02d:%02d.%03d]",
    time.wYear,
    time.wMonth,
    time.wDay,
    time.wHour,
    time.wMinute,
    time.wSecond,
    time.wMilliseconds
  );
  vwprintf(format, arg);
  va_end(arg);
#else
  (void)format;
#endif
}
