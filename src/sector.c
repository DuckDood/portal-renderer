#include <sector.h>
#include <wall.h>
#include <stdbool.h>

int inside_sector(vec2 position, int this_sector, sector *sectors, wall *walls) {
	// assume consistent winding order
	sector current_sector = sectors[this_sector];

	int side = 0;

	for(int i = 0; i < current_sector.size; ++i) {
		wall current_wall = walls[current_sector.start + i];
		vec2 current_wall_perpendicular = current_wall.begin - current_wall.end;
		float temp = current_wall_perpendicular[0];
		current_wall_perpendicular[0] = current_wall_perpendicular[1];
		current_wall_perpendicular[1] = -temp;

		int this_side = (DOT(current_wall_perpendicular, position - current_wall.end) > 0) * 2 - 1;
		if(side == 0) {
			side = this_side;
			continue;
		} else if(side != this_side) {
			return false;
		}
	}

	return true;
}

int find_sector(vec2 position, sector *sectors, int sector_count, wall *walls) {
	// naive check
	for(int i = 0; i < sector_count; ++i) {
		if(inside_sector(position, i, sectors, walls)) {
			return i;
		}
	}
	return -1;
}
