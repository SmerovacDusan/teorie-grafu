#include "Network.h"
#include <iostream>
#include <cstdlib>
#include <ctime>

using namespace std;

Network::Network() {
    srand((unsigned)time(0));
    createTopology();
}

void Network::createTopology() {
    routers.clear();
    links.clear();

    for (int i = 1; i <= 5; i++) {
        routers.push_back(Router(i));
    }

    // Topologie
    //
    // R1 ----- R2
    // |        |
    // |        |
    // R3 ----- R4
    //  \      /
    //   \    /
    //     R5
    //

    links.push_back(Link(1, 2, 1));
    links.push_back(Link(1, 3, 1));
    links.push_back(Link(2, 4, 1));
    links.push_back(Link(3, 4, 1));
    links.push_back(Link(3, 5, 1));
    links.push_back(Link(4, 5, 1));
}

void Network::randomizeCosts() {
    cout << "\n===Nové ceny cest===\n";

    for (auto& link :links) {
        link.cost = rand() % 20 + 1;
        
        cout
            << "R" << link.router1
            << " <-> "
            << "R" << link.router2
            << "="
            << link.cost
            << std::endl;
    }
}

void Network::disconnectLink(int r1, int r2)
{
    for (auto& link : links)
    {
        if ((link.router1 == r1 && link.router2 == r2) ||
            (link.router1 == r2 && link.router2 == r1))
        {
            link.isActive = false;

            cout << "\nCesta R"
                 << r1
                 << " <-> R"
                 << r2
                 << " byla odpojena.\n";

            return;
        }
    }

    cout << "\nCesta neexistuje.\n";
}

void Network::reconnectLink(int r1, int r2)
{
    for (auto& link : links)
    {
        if ((link.router1 == r1 && link.router2 == r2) ||
            (link.router1 == r2 && link.router2 == r1))
        {
            link.isActive = true;

            cout << "\nCesta R"
                 << r1
                 << " <-> R"
                 << r2
                 << " byla obnovena.\n";

            return;
        }
    }

    cout << "\nCesta neexistuje.\n";
}

void Network::printTopology()
{
    cout << "\n============================\n";
    cout << "      TOPOLOGIE SÍTĚ\n";
    cout << "============================\n";

    for (int i = 1; i <= routers.size(); i++)
    {
        cout << "\nRouter R" << i << endl;

        for (const auto& link : links)
        {
            if (link.router1 == i)
            {
                cout << " -> R" << link.router2
                     << "  cost: ";

                if (link.isActive)
                    cout << link.cost;
                else
                    cout << "X";

                cout << endl;
            }

            if (link.router2 == i)
            {
                cout << " -> R" << link.router1
                     << "  cost: ";

                if (link.isActive)
                    cout << link.cost;
                else
                    cout << "X";

                cout << endl;
            }
        }
    }

    std::cout << std::endl;
}

vector<Router>& Network::getRouters()
{
    return routers;
}

vector<Link>& Network::getLinks()
{
    return links;
}