#pragma once

#include <vector>
#include <string>
#include "RoutingEntry.h"

class Router {
    private:
        int id;
    
    public:
        std::vector<RoutingEntry> routingTable;
        Router(int routerId);
        int getId();
        void clearTable();
        void addRoute(RoutingEntry entry);
        void printRoutingTable();
};