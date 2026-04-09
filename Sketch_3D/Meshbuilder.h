#pragma once
#include "DataClass.h"



void buildCuboid(DataClass& mesh, float w, float h);

// Square → Cube
// side = pixel size of one side; all three extents are equal
void buildCube(DataClass& mesh, float side);

// Circle → Sphere
// radius = pixel radius of the 2D circle; segments controls smoothness
void buildSphere(DataClass& mesh, float radius, int segments = 32);