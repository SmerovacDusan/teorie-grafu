#pragma once

class Link {
    public:
        int router1;
        int router2;
        int cost;
        bool isActive;

        Link(int r1, int r2, int cost);
};