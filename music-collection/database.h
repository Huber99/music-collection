// database.h
#pragma once
#include <QString>

class Database {
public:
    static bool init();
    static QString dbPath();
    static void close();
};