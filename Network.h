#pragma once

#include <vector>
#include "Router.h"
#include "Link.h"

class Network {
    private:
        std::vector<Router> routers;
        std::vector<Link> links;
    
    public:
        Network();
        void createTopology();
        void randomizeCosts();
        void disconnectLink(int r1, int r2);
        void reconnectLink(int r1, int r2);
        void printTopology();
        std::vector<Router>& getRouters();
        std::vector<Link>& getLinks();
};