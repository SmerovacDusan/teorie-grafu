#include "Router.h"
#include <iostream>

Router::Router(int id) {
    this -> id = id;
}

int Router::getId() {
    return id;
}

void Router::clearTable() {
    routingTable.clear();
}

void Router::addRoute(RoutingEntry entry) {
    routingTable.push_back(entry);
}

void Router::printRoutingTable() {
    std::cout << "\nRouter R" << id << "\n";
    std::cout << "Destination\tNext Hop\tCost\n";

    for (auto route : routingTable) {
        std::cout
            << "R" << route.destination
            << "\t\tR" << route.nextHop
            << "\t\t"
            << route.cost
            << std::endl;
    }
}