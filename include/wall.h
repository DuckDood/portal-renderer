#pragma once
#include <vector.h>

typedef struct {
	vec2 begin;
	vec2 end;
	int connection; // -1 for none (regular wall)
} wall;

vec2 wall_intersection(vec2 pos, vec2 view, wall line);
