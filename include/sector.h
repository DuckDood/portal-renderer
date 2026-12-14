#pragma once
#include <vector.h>
#include <wall.h>

typedef struct {
	int start; // index in walls array
	int size;

	float height;
	float floor_height;
} sector;

int inside_sector(vec2 position, int this_sector, sector *sectors, wall *walls);
int find_sector(vec2 position, sector *sectors, int sector_count, wall *walls);
