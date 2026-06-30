#include "Dijkstra.h"
#include <vector>
#include <limits>
#include <queue>
#include <algorithm>
#include <stack>
#include <iostream>

using namespace std;

const int INF = numeric_limits<int>::max();

struct Edge
{
    int to;
    int cost;
};

static vector<vector<Edge>> buildGraph(Network& network)
{
    vector<vector<Edge>> graph(6); 

    for (auto& link : network.getLinks())
    {
        if (!link.isActive) continue;

        graph[link.router1].push_back({link.router2, link.cost});
        graph[link.router2].push_back({link.router1, link.cost});
    }

    return graph;
}

void Dijkstra::calculate(Network& network, int start)
{
    auto& routers = network.getRouters();
    auto graph = buildGraph(network);

    int n = routers.size();

    vector<int> dist(n + 1, INF);
    vector<int> prev(n + 1, -1);
    vector<bool> visited(n + 1, false);

    dist[start] = 0;

    for (int i = 1; i <= n; i++)
    {
        int u = -1;
        int best = INF;

        for (int j = 1; j <= n; j++)
        {
            if (!visited[j] && dist[j] < best)
            {
                best = dist[j];
                u = j;
            }
        }

        if (u == -1) break;

        visited[u] = true;

        for (auto& e : graph[u])
        {
            if (dist[u] + e.cost < dist[e.to])
            {
                dist[e.to] = dist[u] + e.cost;
                prev[e.to] = u;
            }
        }
    }

    Router& r = routers[start - 1];
    r.clearTable();

    for (int dest = 1; dest <= n; dest++)
    {
        if (dest == start) continue;

        if (dist[dest] == INF)
        {
            r.addRoute({dest, -1, -1});
            continue;
        }

        int step = dest;

        while (prev[step] != start && prev[step] != -1)
        {
            step = prev[step];
        }

        int nextHop = (prev[step] == -1) ? step : step;

        r.addRoute({dest, nextHop, dist[dest]});
    }
}

void Dijkstra::calculateAll(Network& network)
{
    for (int i = 1; i <= 5; i++)
    {
        calculate(network, i);
    }
}

void Dijkstra::shortestPath(Network& network, int start, int end)
{
    auto& routers = network.getRouters();
    auto graph = buildGraph(network);

    int n = routers.size();

    vector<int> dist(n + 1, INF);
    vector<int> prev(n + 1, -1);
    vector<bool> visited(n + 1, false);

    dist[start] = 0;

    for (int i = 1; i <= n; i++)
    {
        int u = -1;
        int best = INF;

        for (int j = 1; j <= n; j++)
        {
            if (!visited[j] && dist[j] < best)
            {
                best = dist[j];
                u = j;
            }
        }

        if (u == -1) break;

        visited[u] = true;

        for (auto& e : graph[u])
        {
            if (dist[u] + e.cost < dist[e.to])
            {
                dist[e.to] = dist[u] + e.cost;
                prev[e.to] = u;
            }
        }
    }

    if (dist[end] == INF)
    {
        cout << "\nCesta neexistuje.\n";
        return;
    }

    cout << "\n========================\n";
    cout << "NEJKRATŠÍ CESTA\n";
    cout << "========================\n";

    cout << "Cena: " << dist[end] << "\n";
    cout << "Trasa: ";

    stack<int> path;
    int current = end;

    while (current != -1)
    {
        path.push(current);
        current = prev[current];
    }

    while (!path.empty())
    {
        cout << "R" << path.top();
        path.pop();

        if (!path.empty()) cout << " -> ";
    }

    cout << "\n";
}