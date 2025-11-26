#pragma once
#include "Mesh.h"
#include <vector>

class CircleMesh : public Mesh {
public:
    // crea triángulos en forma de fan (centro + perímetro)
    void create(float radius, int segments = 64);
};
