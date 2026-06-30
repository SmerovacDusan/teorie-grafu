#include "Link.h"

Link::Link(int r1, int r2, int c) {
    router1 = r1;
    router2 = r2;
    cost = c;
    isActive = true;
}