#pragma once

#include "Network.h"

class Dijkstra
{
public:
    static void calculate(Network& network, int startRouter);
    static void calculateAll(Network& network);
    static void shortestPath(Network& network, int start, int end);
};