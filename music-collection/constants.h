// src/constants.h
#pragma once
#include <QtGlobal>
namespace Const {
    constexpr int    AUTOSAVE_INTERVAL_MS = 60'000;   // 60 сек
    constexpr quint16 UDP_PORT = 45454;
    constexpr int    MAX_TITLE_LEN = 200;
    constexpr int    YEAR_MIN = 1900;
    constexpr int    YEAR_MAX = 2100;
    constexpr int    RATING_MIN = 0;
    constexpr int    RATING_MAX = 5;
    constexpr int    STATUS_TIMEOUT_MS = 5000;
    constexpr int    IMPORT_SLEEP_MS = 20;
    constexpr int    WINDOW_MIN_W = 1000;
    constexpr int    WINDOW_MIN_H = 650;
    constexpr int    STATS_MIN_SIZE = 200;
}