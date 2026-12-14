#include <SDL3/SDL_scancode.h>
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define SDL_MAIN_USE_CALLBACKS
#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include <SDL3/SDL_events.h>
#include <SDL3/SDL_surface.h>


#include <vector.h>
#include <wall.h>

struct prog_state {
	SDL_Window *window;

	vec2 position;
	float height;
	float y_vel;
	float orientation;
	float pitch;

	float deltatime;

	int current_sector;
};

SDL_AppResult SDL_AppInit(void **appstate, int argc, char **argv) {
	*appstate = calloc(1, sizeof(struct prog_state));
	struct prog_state *state = *appstate;
	if(state == NULL) {
		fprintf(stderr, "Error allocating memory for program state\n");
		goto EXIT;
	}

	state->window = SDL_CreateWindow("renderer", 800, 600, 0);
	if(state->window == NULL) {
		goto EXIT;
	}

	state->position = VEC2ZERO;
	state->height = 0;
	state->orientation = 0;
	state->deltatime = 0;
	state->pitch = 0;

	state->current_sector = 0;


	return SDL_APP_CONTINUE;

EXIT:
	return SDL_APP_FAILURE;
}

void SDL_AppQuit(void *appstate, SDL_AppResult result) {
	struct prog_state *state = appstate;
	if(state == NULL) {
		return;
	}

	SDL_DestroyWindow(state->window);

	free(appstate);
}

SDL_AppResult SDL_AppEvent(void *appstate, SDL_Event *event) {
	struct prog_state *state = appstate;
	switch(event->type) {
		case SDL_EVENT_QUIT:
			return SDL_APP_SUCCESS;
			break;
		case SDL_EVENT_KEY_DOWN:
			switch(event->key.key) {
				case SDLK_N:
					state->current_sector++;
					break;
			}
			break;
		case SDL_EVENT_MOUSE_MOTION:
			state->orientation += event->motion.xrel / 600;
			state->pitch += event->motion.yrel / 600;
			if(state->pitch < -3.1415/2/2) state->pitch = -3.1415/2/2;
			if(state->pitch > 3.1415/2/2) state->pitch = 3.1415/2/2;
			break;
		case SDL_EVENT_MOUSE_BUTTON_DOWN:
			SDL_SetWindowRelativeMouseMode(state->window, !SDL_GetWindowRelativeMouseMode(state->window));
			break;
	}

	return SDL_APP_CONTINUE;
}


typedef struct {
	int start; // index in walls array
	int size;

	float height;
	float floor_height;
} sector;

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


int inside_sector(vec2 position, int this_sector) {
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

int find_sector(vec2 position) {
	// naive check
	for(int i = 0; i < sizeof(sectors)/sizeof(sectors[0]); ++i) {
		if(inside_sector(position, i)) {
			return i;
		}
	}
	return -1;
}



SDL_AppResult SDL_AppIterate(void *appstate) {
	uint64_t framestart_ns = SDL_GetTicksNS();
	struct prog_state *state = appstate;

	const _Bool *kbd_state = SDL_GetKeyboardState(NULL);

	if(kbd_state[SDL_SCANCODE_LEFT]) {
		state->orientation -= 5 * state->deltatime;
	}
	if(kbd_state[SDL_SCANCODE_RIGHT]) {
		state->orientation += 5 * state->deltatime;
	}

	
	if(kbd_state[SDL_SCANCODE_UP]) {
		state->position += VEC2(cos(state->orientation), sin(state->orientation)) * state->deltatime * 5;
	}
	if(kbd_state[SDL_SCANCODE_DOWN]) {
		state->position -= VEC2(cos(state->orientation), sin(state->orientation)) * state->deltatime * 5;
	} 

	if(kbd_state[SDL_SCANCODE_APOSTROPHE]) {
		state->pitch-=0.01 + state->deltatime;
		if(state->pitch < -3.1415/2/2) state->pitch = -3.1415/2/2;
	}
	if(kbd_state[SDL_SCANCODE_SLASH]) {
		state->pitch+=0.01 + state->deltatime;
		if(state->pitch > 3.1415/2/2) state->pitch = 3.1415/2/2;
	} 
	
	SDL_Surface *window_surface = SDL_GetWindowSurface(state->window);
	SDL_ClearSurface(window_surface, 0, 0, 0, 255);

	const int pitch = window_surface->pitch;
	const int pitch32 = window_surface->pitch / sizeof(uint32_t);

	state->current_sector = find_sector(state->position);
	if(state->current_sector == -1) state->current_sector = 0;

	state->height += state->y_vel * state->deltatime;
	if(state->height < sectors[state->current_sector].floor_height) {
		state->height -= ((state->height > sectors[state->current_sector].floor_height) * 2 - 1) * state->deltatime * 3;
		if(state->height > sectors[state->current_sector].floor_height) {
			state->height = sectors[state->current_sector].floor_height;
		}
		state->y_vel = 0;
	} else {
		state->y_vel -= 10 * state->deltatime;
	}
	//sectors[0].height = sin(SDL_GetTicks() / 1000.) + 1.5;

	
	for(int x = 0; x < window_surface->w; ++x) {
		int center_pixel = (int)(window_surface->h / 2 * pitch32) + window_surface->w / 2;

		//float pixel_orientation = (float)x / window_surface->w;
		float slice_orientation = atan2(((float)x / window_surface->w * 2 - 1) * window_surface->w / window_surface->h, 1);
		float pixel_orientation = slice_orientation + state->orientation;
		vec2 pixel_direction = VEC2(cos(pixel_orientation), sin(pixel_orientation));

		//((uint32_t*)window_surface->pixels)[center_pixel + (int)(pixel_direction[1] * 200) * pitch32 + (int)(pixel_direction[0] * 200)] = SDL_MapSurfaceRGB(window_surface, 255, 0, 255);

		vec2 tu;
		_Bool hit = false;
		_Bool check_another = true;

		wall this_wall;
		int sector_queue[8];
		float t_queue[8];
		int sector_top = 0;
		int prev_sector = state->current_sector;
		sector_queue[sector_top++] = state->current_sector;
		while(check_another) {
			check_another = false;
			for(int i = 0; i < sectors[sector_queue[sector_top-1]].size; ++i) {
				this_wall = walls[sectors[sector_queue[sector_top-1]].start + i];
				if(this_wall.connection == prev_sector) continue; // dont follow if its just the portal back into the current sector
				tu = wall_intersection(state->position, pixel_direction, this_wall);

				if(tu[1] < 0 || tu[1] > 1) continue;
				if(tu[0] < 0) continue;

				if(this_wall.connection == -1) {
					hit = true;
					t_queue[sector_top-1] = tu[0];
				} else {
					check_another = true;
					prev_sector = sector_queue[sector_top-1];
					t_queue[sector_top-1] = tu[0];
					sector_queue[sector_top++] = this_wall.connection;
				}
				break;
			}
		}
		//vec2 tu = wall_intersection(state->position, pixel_direction, (wall){VEC2(-2, 2), VEC2(2, 2)});
		
		vec2 bounds = {0, window_surface->h-1};
		sector_top = fmin(3, sector_top);
		float yshear_offset = tan(state->pitch) * window_surface->h /2;
		if(hit) {
			for(int i = 0; i < sector_top; ++i) {
				if(i == sector_top - 1) {
					sector current_sector = sectors[sector_queue[i]];
					float t = t_queue[i];

					int bounds_size = bounds[1] - bounds[0];

					float base_height = window_surface->h / t / cos(slice_orientation);
					float extra_height = (current_sector.height - 1) * window_surface->h / t / cos(slice_orientation);
					float floor_height = (current_sector.floor_height - state->height) * window_surface->h / t / cos(slice_orientation);


					int screen_bottom = floor_height - base_height/2 + window_surface->h/2. + yshear_offset;
					int screen_top = base_height + extra_height + floor_height - base_height/2 + window_surface->h/2. + yshear_offset;
					if(screen_bottom < bounds[0]) screen_bottom = bounds[0];
					if(screen_top > bounds[1]) screen_top = bounds[1];


					for(int ceil_y = fmax(fmax(screen_top,bounds[0]), 0); ceil_y < bounds[1]-1; ++ceil_y) {
						// https://lodev.org/cgtutor/raycasting2.html
						float ct = fabs(current_sector.floor_height + current_sector.height - 0.5 - state->height) * window_surface->h;
						float y = fabs(ceil_y - yshear_offset - window_surface->h/2.);
						ct = ct/y;
						((uint32_t*)window_surface->pixels)[x + ((window_surface->h-(int)ceil_y-1) * pitch32)] = SDL_MapSurfaceRGB(window_surface, 0, 255 / (1+ct), 255 / (1 + ct));
					}

					for(int floor_y = bounds[0]+1; floor_y <= fmin(fmin(screen_bottom, bounds[1]), window_surface->h-1); ++floor_y) {
						float ct = fabs(current_sector.floor_height - 0.5 - state->height) * window_surface->h;
						float y = fabs(floor_y - yshear_offset - window_surface->h/2.);
						ct = ct/y;
						((uint32_t*)window_surface->pixels)[x + ((window_surface->h-(int)floor_y-1) * pitch32)] = SDL_MapSurfaceRGB(window_surface, 0, 255 / (1+ct), 255 / (1 + ct));
					}
					//((uint32_t*)window_surface->pixels)[x + ((window_surface->h-(int)fmax(screen_top,0)-1) * pitch32)] = SDL_MapSurfaceRGB(window_surface, 255, 0, 255);
					//((uint32_t*)window_surface->pixels)[x + ((window_surface->h-(int)bounds[1]-1) * pitch32)] = SDL_MapSurfaceRGB(window_surface, 255, 255, 0);

					bounds[0] = screen_bottom;
					bounds[1] = screen_top;

					for(int y = screen_bottom; y < screen_top; ++y) {
						//if(y < 0) continue;
						//if(y > window_surface->h-1) continue;
						((uint32_t*)window_surface->pixels)[x + ((window_surface->h-y-1) * pitch32)] = SDL_MapSurfaceRGB(window_surface, 0, 255 / (t+1), 0);
					}
				} else {
					sector current_sector = sectors[sector_queue[i]];
					sector next_sector = sectors[sector_queue[i+1]];
					float t = t_queue[i];

					int bounds_size = bounds[1] - bounds[0];

					float base_height = window_surface->h / t / cos(slice_orientation);
					float floor_height = (current_sector.floor_height - state->height) * window_surface->h / t / cos(slice_orientation);
					float next_floor_height = (fmin(next_sector.floor_height, current_sector.floor_height + current_sector.height) - state->height) * window_surface->h / t / cos(slice_orientation);


					float floor_screen_bottom = floor_height - base_height/2 + window_surface->h/2. + yshear_offset;
					float floor_screen_top = next_floor_height - base_height/2 + window_surface->h/2. + yshear_offset;
					if(floor_screen_bottom < bounds[0]) floor_screen_bottom = bounds[0];
					if(floor_screen_top > bounds[1]) floor_screen_top = bounds[1];

					for(int y = floor_screen_bottom; y <= floor_screen_top; ++y) {
						//if(y < 0) continue;
						//if(y > window_surface->h-1) continue;
						//float v = (float)(y - floor_screen_bottom)/(floor_screen_top - floor_screen_bottom);
						//float v = 0.5;
						((uint32_t*)window_surface->pixels)[x + ((window_surface->h-y-1) * pitch32)] = SDL_MapSurfaceRGB(window_surface, 255 / (t+1), 0, 0);
						//((uint32_t*)window_surface->pixels)[x + ((window_surface->h-y-1) * pitch32)] = SDL_MapSurfaceRGB(window_surface, v * 255, 0, 255);
					}
					float ceil_height = (current_sector.floor_height + current_sector.height - state->height) * window_surface->h / t / cos(slice_orientation);
					float next_ceil_height = (fmax(next_sector.floor_height + next_sector.height, current_sector.floor_height) - state->height) * window_surface->h / t / cos(slice_orientation);

					float ceil_screen_bottom = next_ceil_height - base_height/2 + window_surface->h/2. + yshear_offset;
					float ceil_screen_top = ceil_height - base_height/2 + window_surface->h/2. + yshear_offset;
					if(ceil_screen_bottom < bounds[0]) ceil_screen_bottom = bounds[0];
					if(ceil_screen_top > bounds[1]) ceil_screen_top = bounds[1];
					
					for(int y = ceil_screen_bottom; y <= ceil_screen_top; ++y) {
						if(y < 0) continue;
						if(y > window_surface->h-1) continue;
						((uint32_t*)window_surface->pixels)[x + ((window_surface->h-y-1) * pitch32)] = SDL_MapSurfaceRGB(window_surface, 0, 0, 255 / (t+1));
					}

					//((uint32_t*)window_surface->pixels)[x + ((window_surface->h-(int)fmax(fmax(ceil_screen_top,bounds[1]),0)-1) * pitch32)] = SDL_MapSurfaceRGB(window_surface, 255, 0, 255);
					//((uint32_t*)window_surface->pixels)[x + ((window_surface->h-(int)bounds[1]-1) * pitch32)] = SDL_MapSurfaceRGB(window_surface, 255, 255, 0);

					for(int ceil_y = fmax(fmax(ceil_screen_top, bounds[0]), 0); ceil_y < bounds[1]-1; ++ceil_y) {
						// https://lodev.org/cgtutor/raycasting2.html
						float ct = fabs(current_sector.floor_height + current_sector.height - 0.5 - state->height) * window_surface->h;
						float y = fabs(ceil_y - yshear_offset - window_surface->h/2.);
						ct = ct/y;
						((uint32_t*)window_surface->pixels)[x + ((window_surface->h-(int)ceil_y-1) * pitch32)] = SDL_MapSurfaceRGB(window_surface, 0, 255 / (1+ct), 255 / (1 + ct));
					}

					for(int floor_y = bounds[0]+1; floor_y < fmin(fmin(floor_screen_bottom, bounds[1]), window_surface->h-1); ++floor_y) {
						// https://lodev.org/cgtutor/raycasting2.html
						float ct = fabs(current_sector.floor_height - 0.5 - state->height) * window_surface->h;
						float y = fabs(floor_y - yshear_offset - window_surface->h/2.);
						ct = ct/y;
						((uint32_t*)window_surface->pixels)[x + ((window_surface->h-(int)floor_y-1) * pitch32)] = SDL_MapSurfaceRGB(window_surface, 0, 255 / (1+ct), 255 / (1 + ct));
					}

					bounds[1] = fmax(fmin(fmin(ceil_screen_bottom, bounds[1]), ceil_screen_top), 0);
					bounds[0] = fmin(fmax(fmax(floor_screen_top, bounds[0]), floor_screen_bottom), window_surface->h-1);


				}
			}
		}
	}

	SDL_UpdateWindowSurface(state->window);
	state->deltatime = (SDL_GetTicksNS() - framestart_ns) * (double)1e-9;
	printf("\rframe budget left: %f", 16 - state->deltatime * 1000);
	return SDL_APP_CONTINUE;
}
