#include <sector.h>

wall walls[] = {
	// sector 1
	(wall){
		.begin = {-1, 1},
		.end = {1, 1},
		.connection = 1
	},
	(wall){
		.begin = {1, 1},
		.end = {1, -1},
		.connection = -1
	},
	(wall){
		.begin = {1, -1},
		.end = {-1, -1},
		.connection = -1
	},
	(wall){
		.begin = {-1, -1},
		.end = {-1, 1},
		.connection = -1
	},
	

	// sector 2
	(wall){
		.begin = {-1, 3},
		.end = {1, 3},
		.connection = -1
	},
	(wall){
		.begin = {1, 3},
		.end = {1, 1},
		.connection = 2
	},
	(wall){
		.begin = {1, 1},
		.end = {-1, 1},
		.connection = 0
	},
	(wall){
		.begin = {-1, 1},
		.end = {-1, 3},
		.connection = -1
	},

	// sector 3
	(wall){
		.begin = {1, 3},
		.end = {3, 3},
		.connection = -1
	},
	(wall){
		.begin = {3, 3},
		.end = {3, 1},
		.connection = -1
	},
	(wall){
		.begin = {3, 1},
		.end = {1, 1},
		.connection = 3
	},
	(wall){
		.begin = {1, 1},
		.end = {1, 3},
		.connection = 1
	},

	// sector 4
	(wall){
		.begin = {1, 1},
		.end = {3, 1},
		.connection = 2
	},
	(wall){
		.begin = {3, 1},
		.end = {3, -1},
		.connection = -1
	},
	(wall){
		.begin = {3, -1},
		.end = {1, -1},
		.connection = -1
	},
	(wall){
		.begin = {1, -1},
		.end = {1, 1},
		.connection = -1
	},
};

sector sectors[] = {
	(sector){
		.floor_height = 0,
		.height = 1,
		.start = 0,
		.size = 4
	},
	(sector){
		.floor_height = 0.2,
		.height = 1.2,
		.start = 4,
		.size = 4
	},
	(sector){
		.floor_height = 0.6,
		.height = 1,
		.start = 8,
		.size = 4
	},
	(sector){
		.floor_height = 0,
		.height = 1.3,
		.start = 12,
		.size = 4
	}
};


