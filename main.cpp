#include <iostream>
#include "Network.h"
#include "Dijkstra.h"

using namespace std;

int main() {
    Network network;
    network.randomizeCosts();
    
    Dijkstra::calculateAll(network);
    
    int choice;

    do {
        cout << "\n=====================\n";
        cout << " IS-IS SIMULÁTOR\n";
        cout << "=====================\n";

        cout << "1 - Zobraz topologii\n";
        cout << "2 - Zobraz routing tabulku routerů\n";
        cout << "3 - Přerušit spojení\n";
        cout << "4 - Obnovit spojení\n";
        cout << "5 - Nové náhodné ceny\n";
        cout << "6 - Nejkratší cesta mezi routery\n";
        cout << "0 - Konec\n";
        cout << "Volba: ";

        cin >> choice;

        switch (choice)
        {
        case 1:
            network.printTopology();
            break;
        }

        switch (choice)
        {
        case 2:
        {
            int r;
            cout << "Zadej router (1-5): ";
            cin >> r;

            if (r >= 1 && r <= 5)
                network.getRouters()[r - 1].printRoutingTable();
            else
                cout << "Neplatný router!\n";

            break;
        }

        case 3:
        {
            int a, b;
            cout << "Zadej 2 routery (např. 1 3): ";
            cin >> a >> b;

            network.disconnectLink(a, b);

            Dijkstra::calculateAll(network);

            break;
        }

        case 4:
        {
            int a, b;
            cout << "Zadej 2 routery (např. 1 3): ";
            cin >> a >> b;

            network.reconnectLink(a, b);

            Dijkstra::calculateAll(network);

            break;
        }

        case 5:
            network.randomizeCosts();
            Dijkstra::calculateAll(network);
            break;
        
        case 6:
        {
            int a, b;

            cout << "Start router: ";
            cin >> a;

            cout << "Cíl router: ";
            cin >> b;

            Dijkstra::shortestPath(network, a, b);

            break;
        }

        case 0:
            cout << "Konec programu.\n";
            break;

        default:
            cout << "Neplatná volba!\n";
        }

    } while (choice != 0);

    return 0;
}